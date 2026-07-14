#include "RendingAbilityAction.hpp"

#include "Game/Core/Combat/Ability.hpp"
#include "Game/Core/Combat/AbilitySystem.hpp"
#include "Game/Core/Utils/TargetPredicates.hpp"
#include "Game/Core/World/Unit.hpp"
#include "Game/Core/World/World.hpp"
#include "RendingComponent.hpp"

#include <optional>
#include <vector>

namespace sw::game
{
	bool RendingAbilityAction::execute(Unit& unit, World& world)
	{
		const non_owning_ptr<RendingComponent> rending = unit.getComponent<RendingComponent>();
		if (rending == nullptr)
		{
			return false;  // unit cannot rend
		}

		const std::optional<Position> origin = unit.getCurrentPosition();
		if (!origin.has_value())
		{
			return false;  // not on the map — nothing to rend from
		}

		const std::vector<non_owning_ptr<Unit>> targets = world.findOtherUnits(unit.getId(), withinRadius(*origin, 1));
		if (targets.empty())
		{
			return false;  // no target in range
		}

		const non_owning_ptr<Unit> target = targets.front();
		// Rending is an ability with a one-turn lifetime: a single damage entry,
		// applied through the AbilitySystem (which also lets poison react to it).
		world.abilitySystem().apply(*target, unit, Ability{"rending", {rending->rending()}});
		return true;
	}
}
