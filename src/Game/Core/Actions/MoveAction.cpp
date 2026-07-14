#include "MoveAction.hpp"

#include "../Components/MarchTargetComponent.hpp"
#include "../Components/MovementComponent.hpp"
#include "../Components/PlacementComponent.hpp"
#include "../World/Map.hpp"
#include "../World/Unit.hpp"
#include "../World/World.hpp"
#include "IO/Events/MarchEnded.hpp"
#include "IO/Events/UnitMoved.hpp"
#include "IO/System/EventSystem.hpp"

#include <optional>

namespace sw::game
{
	bool MoveAction::execute(Unit& unit, World& world)
	{
		const non_owning_ptr<MovementComponent> movement = unit.getComponent<MovementComponent>();
		const non_owning_ptr<MarchTargetComponent> march = unit.getComponent<MarchTargetComponent>();
		if (movement == nullptr || march == nullptr)
		{
			return false;  // unit cannot move, or has nowhere to record a march
		}

		const std::optional<Position> target = march->target();
		if (!target)
		{
			return false;  // nowhere to go — the unit has already arrived (or never marched)
		}

		const std::optional<Position> start = unit.getCurrentPosition();
		if (!start)
		{
			return false;  // not on the map — nowhere to move from
		}
		Position current = *start;

		// Up to stepsPerMove steps toward the target (1 for most, more for a raven).
		bool moved = false;
		for (uint32_t step = 0; step < movement->stepsPerMove(); ++step)
		{
			const std::optional<Position> next = world.map().nextStepToward(current, *target);
			if (!next)
			{
				break;	// blocked
			}

			current = *next;
			unit.setCurrentPosition(current);
			// Re-place on the map keeping the footprint and blocking.
			const non_owning_ptr<PlacementComponent> placement = unit.getComponent<PlacementComponent>();
			world.map().move(unit.getId(), current, placement->shapeOffsets(), placement->isBlocking());
			world.events().event(world.tick(), io::UnitMoved{unit.getId(), current.x, current.y});
			moved = true;

			if (current == *target)
			{
				march->clearTarget();
				world.events().event(world.tick(), io::MarchEnded{unit.getId(), target->x, target->y});
				break;
			}
		}

		return moved;
	}
}
