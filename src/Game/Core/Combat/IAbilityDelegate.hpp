#pragma once

#include <cstdint>
#include <span>

namespace sw::game
{
	struct ActiveAbility;

	// Adjusts an ability's per-turn damage — where cross-ability rules live, e.g.
	// poison doubling on a rended turn. Not owned by the system.
	class IAbilityDelegate
	{
	public:
		virtual ~IAbilityDelegate() = default;

		// returns modified damage
		[[nodiscard]]
		virtual uint32_t modifyDamage(
				const ActiveAbility& /*ability*/,
				uint32_t /*turnIndex*/,
				uint32_t /*totalTurns*/,
				uint32_t damage,
				std::span<const ActiveAbility* const> /*abilitiesOnTarget*/,
				uint32_t /*worldTick*/)
		{
			return damage;
		}
	};
}
