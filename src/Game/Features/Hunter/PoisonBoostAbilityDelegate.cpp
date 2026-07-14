#include "PoisonBoostAbilityDelegate.hpp"

#include "Game/Core/Combat/AbilitySystem.hpp"
#include "IO/Events/PoisonBoosted.hpp"
#include "IO/System/EventSystem.hpp"

#include <algorithm>
#include <variant>

namespace sw::game
{
	uint32_t PoisonBoostAbilityDelegate::modifyDamage(
			const ActiveAbility& ability,
			const uint32_t /*turnIndex*/,
			const uint32_t /*totalTurns*/,
			const uint32_t damage,
			const std::span<const ActiveAbility* const> abilitiesOnTarget,
			const uint32_t worldTick)
	{
		// Only poison is affected by this rule.
		if (ability.name != "poison")
		{
			return damage;
		}

		// Poison damage doubles on any turn the same target also carries rending.
		const bool rended = std::ranges::any_of(
				abilitiesOnTarget, [](const ActiveAbility* other) { return other->name == "rending"; });
		if (!rended)
		{
			return damage;
		}

		// Poison is always applied to a single unit, so its target holds a unit id.
		const uint32_t targetId = std::get<uint32_t>(ability.target);
		const uint32_t boosted = damage * 2;
		_events.event(worldTick, io::PoisonBoosted{targetId, damage, boosted});
		return boosted;
	}
}
