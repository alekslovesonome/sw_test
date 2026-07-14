#pragma once

#include "../Utils/NonOwningPtr.hpp"

namespace sw::game
{
	class Unit;
	class IAction;
	class World;

	// Behaviour chooses which action the unit performs this turn
	// All selection logic lives here
	// A unit's kind is defined by its behaviour

	// The behaviour owns the actions it can pick from
	class IBehaviour
	{
	public:
		virtual ~IBehaviour() = default;

		[[nodiscard]]
		virtual non_owning_ptr<IAction> choose(Unit& unit, World& world)
				= 0;
	};
}
