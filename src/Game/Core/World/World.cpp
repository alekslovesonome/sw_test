#include "World.hpp"

#include "../Actions/IAction.hpp"
#include "../Actions/IBehaviour.hpp"
#include "../Components/MarchTargetComponent.hpp"
#include "../Components/PlacementComponent.hpp"
#include "IO/Events/MapCreated.hpp"
#include "IO/Events/MarchStarted.hpp"
#include "IO/Events/UnitSpawned.hpp"

#include <algorithm>
#include <optional>

namespace sw::game
{
	World::World() :
			_map(0, 0),
			_damageSystem(_map, _events),
			_abilitySystem(
					_damageSystem, [this](const AbilityTarget& target) { return resolveAbilityTargets(target); }),
			_tick(0)
	{}

	std::vector<non_owning_ptr<Unit>> World::resolveAbilityTargets(const AbilityTarget& target)
	{
		// Unit target: just that unit.
		if (const uint32_t* unitId = std::get_if<uint32_t>(&target))
		{
			const non_owning_ptr<Unit> unit = findUnit(*unitId);
			if (unit == nullptr)
			{
				return {};
			}
			return {unit};
		}

		// Area target: any unit whose footprint touches one of the cells.
		const std::vector<Position>& cells = std::get<std::vector<Position>>(target);
		std::vector<non_owning_ptr<Unit>> result;
		for (Unit& unit : _units)
		{
			const non_owning_ptr<PlacementComponent> placement = unit.getComponent<PlacementComponent>();
			if (placement == nullptr)
			{
				continue;
			}
			const std::vector<Position> occupied = placement->occupiedCells();
			const bool onArea = std::ranges::any_of(
					occupied, [&](const Position cell) { return std::ranges::find(cells, cell) != cells.end(); });
			if (onArea)
			{
				result.push_back(non_owning_ptr<Unit>(&unit));
			}
		}
		return result;
	}

	void World::createMap(const uint32_t width, const uint32_t height)
	{
		_map = Map(width, height);
		_events.event(_tick, io::MapCreated{width, height});
	}

	void World::spawnUnit(Unit unit, const std::string& unitType)
	{
		const uint32_t unitId = unit.getId();
		const non_owning_ptr<PlacementComponent> placement = unit.getComponent<PlacementComponent>();
		if (placement != nullptr)
		{
			_map.move(unitId, placement->position(), placement->shapeOffsets(), placement->isBlocking());
		}
		const std::optional<Position> position = unit.getCurrentPosition();
		_units.push_back(std::move(unit));
		_events.event(
				_tick,
				io::UnitSpawned{unitId, unitType, position.value_or(Position{}).x, position.value_or(Position{}).y});
	}

	bool World::march(const uint32_t unitId, const Position targetPosition)
	{
		const non_owning_ptr<Unit> unit = findUnit(unitId);
		if (unit == nullptr)
		{
			return false;  // no such unit
		}

		const non_owning_ptr<MarchTargetComponent> march = unit->getComponent<MarchTargetComponent>();
		if (march == nullptr)
		{
			return false;  // can't march
		}

		const std::optional<Position> currentPosition = unit->getCurrentPosition();
		if (!currentPosition.has_value())
		{
			return false;  // not on the map
		}

		march->setTarget(targetPosition);
		_events.event(
				_tick,
				io::MarchStarted{unitId, currentPosition->x, currentPosition->y, targetPosition.x, targetPosition.y});
		return true;
	}

	bool World::isGameOver() const
	{
		if (!_map.isValid())
		{
			return true;
		}
		return !std::ranges::any_of(_units, [](auto& unit) { return unit.isActive(); });
	}

	void World::step()
	{
		_tick++;
		for (auto& unit : _units)
		{
			if (unit.isDead())
			{
				continue;
			}

			// Ask the behaviour what to do and do it; no behaviour means no action.
			const non_owning_ptr<IBehaviour> behaviour = unit.behaviour();
			if (behaviour == nullptr)
			{
				unit.setIdle(true);
				continue;
			}

			// Idle unless the chosen action did something — that's what lets the
			// simulation end.
			const non_owning_ptr<IAction> action = behaviour->choose(unit, *this);
			const bool acted = action != nullptr && action->execute(unit, *this);
			unit.setIdle(!acted);
		}

		// Ongoing abilities (poison, rending) tick after everyone has acted.
		_abilitySystem.tick(_tick);
	}

	non_owning_ptr<Unit> World::findUnit(const uint32_t unitId)
	{
		for (Unit& unit : _units)
		{
			if (unit.getId() == unitId)
			{
				return non_owning_ptr<Unit>(&unit);
			}
		}
		return nullptr;
	}

	std::vector<non_owning_ptr<Unit>> World::findOtherUnits(
			const uint32_t selfId, const UnitPredicate& predicate, const bool aliveOnly) const
	{
		std::vector<non_owning_ptr<Unit>> result;
		for (const Unit& unit : _units)
		{
			if (unit.getId() == selfId)
			{
				continue;
			}
			// When filtering to living targets, drop only the dead. A unit that
			// cannot die stays a valid target.
			if (aliveOnly && unit.isDead())
			{
				continue;
			}
			if (predicate(unit))
			{
				result.push_back(non_owning_ptr<Unit>(const_cast<Unit*>(&unit)));
			}
		}
		return result;
	}
}
