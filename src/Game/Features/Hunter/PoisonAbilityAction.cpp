#include "PoisonAbilityAction.hpp"

#include "Game/Core/Combat/Ability.hpp"
#include "Game/Core/Combat/AbilitySystem.hpp"
#include "Game/Core/Utils/MathUtils.hpp"
#include "Game/Core/Utils/TargetPredicates.hpp"
#include "Game/Core/World/Unit.hpp"
#include "Game/Core/World/World.hpp"
#include "Game/Features/Components/RangedAttackComponent.hpp"
#include "PoisonComponent.hpp"

#include <optional>
#include <vector>

namespace sw::game
{
	bool PoisonAbilityAction::execute(Unit& unit, World& world)
	{
		const non_owning_ptr<PoisonComponent> poison = unit.getComponent<PoisonComponent>();
		const non_owning_ptr<RangedAttackComponent> ranged = unit.getComponent<RangedAttackComponent>();
		if (poison == nullptr || ranged == nullptr)
		{
			return false;  // unit cannot apply poisoned arrows
		}

		const std::optional<Position> origin = unit.getCurrentPosition();
		if (!origin.has_value())
		{
			return false;  // not on the map — nothing to shoot from
		}

		const std::vector<non_owning_ptr<Unit>> targets
				= world.findOtherUnits(unit.getId(), withinRange(*origin, ranged->minRange(), ranged->maxRange()));
		if (targets.empty())
		{
			return false;  // no target in ranged distance
		}

		// Spread the total poison over its duration so the amounts sum to exactly
		// `poison`.
		std::vector<uint32_t> damagePerTurn = distributeEvenly(poison->poison(), PoisonComponent::Duration);

		const non_owning_ptr<Unit> target = targets.front();
		world.abilitySystem().apply(*target, unit, Ability{"poison", std::move(damagePerTurn)});
		return true;
	}
}
