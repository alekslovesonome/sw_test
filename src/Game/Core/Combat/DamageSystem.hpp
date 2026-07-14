#pragma once

#include "../Utils/NonOwningPtr.hpp"
#include "DamageRequest.hpp"

#include <cstdint>
#include <vector>

namespace sw
{
	class EventSystem;
}

namespace sw::game
{
	class IDamageDelegate;
	class Map;
	class Unit;

	struct DamageResult
	{
		uint32_t damageDealt{0};
		bool killed{false};
	};

	// All damage goes through here. Handles modifiers and death in one place: on a
	// kill it removes the target from the map and emits UnitDied.
	class DamageSystem
	{
	public:
		DamageSystem(Map& map, EventSystem& events) :
				_map(map),
				_events(events)
		{}

		// Registers a delegate (not owned). False if already registered.
		bool addDelegate(non_owning_ptr<IDamageDelegate> delegate);

		// Applies the request (after delegates adjust it) to the target. An amount of
		// 0 does nothing — no damage, no death, no event. A target with no health is
		// invulnerable.
		DamageResult apply(Unit& target, const DamageRequest& request, uint32_t tick);

	private:
		Map& _map;
		EventSystem& _events;
		std::vector<non_owning_ptr<IDamageDelegate>> _delegates;
	};
}
