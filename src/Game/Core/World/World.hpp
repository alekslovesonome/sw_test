#pragma once

#include "../Combat/AbilitySystem.hpp"
#include "../Combat/DamageSystem.hpp"
#include "IO/System/EventSystem.hpp"
#include "Map.hpp"
#include "Unit.hpp"

#include <functional>
#include <string>
#include <vector>

namespace sw::io
{
	struct March;
	struct CreateMap;
	struct SpawnSwordsman;
}

namespace sw::game
{
	class World
	{
	public:
		World();
		~World() = default;

		void createMap(uint32_t width, uint32_t height);
		void spawnUnit(Unit unit, const std::string& unitType);

		// Orders a unit to march to a target. Returns false (doing nothing) if there
		// is no such unit, it cannot march, or it is not on the map.
		bool march(uint32_t unitId, Position targetPosition);

		[[nodiscard]]
		bool isGameOver() const;
		void step();

		// Returns all units other than `selfId` that pass the predicate. By default
		// only live units are considered; pass aliveOnly = false to include dead
		// ones too.
		[[nodiscard]]
		std::vector<non_owning_ptr<Unit>> findOtherUnits(
				uint32_t selfId, const UnitPredicate& predicate, bool aliveOnly = true) const;

		// Accessors the actions use while executing a unit's turn.
		[[nodiscard]]
		Map& map()
		{
			return _map;
		}

		[[nodiscard]]
		EventSystem& events()
		{
			return _events;
		}

		[[nodiscard]]
		DamageSystem& damageSystem()
		{
			return _damageSystem;
		}

		[[nodiscard]]
		AbilitySystem& abilitySystem()
		{
			return _abilitySystem;
		}

		[[nodiscard]]
		uint32_t tick() const
		{
			return _tick;
		}

	private:
		[[nodiscard]]
		non_owning_ptr<Unit> findUnit(uint32_t unitId);

		// Resolves an ability's target (a unit or an area of cells) to the units it
		// currently hits — the AbilitySystem's UnitLookup.
		[[nodiscard]]
		std::vector<non_owning_ptr<Unit>> resolveAbilityTargets(const AbilityTarget& target);

		Map _map;
		EventSystem _events;
		DamageSystem _damageSystem;
		AbilitySystem _abilitySystem;
		std::vector<Unit> _units;
		uint32_t _tick;
	};
}
