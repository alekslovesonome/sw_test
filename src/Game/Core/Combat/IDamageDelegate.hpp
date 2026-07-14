#pragma once

#include <cstdint>

namespace sw::game
{
	class Unit;
	struct DamageRequest;

	// Adjusts an incoming hit's damage — armour, immunities. Not owned by the system.
	class IDamageDelegate
	{
	public:
		virtual ~IDamageDelegate() = default;

		// Returns modified damage. Returning 0 cancels the hit — the DamageSystem then does nothing
		[[nodiscard]]
		virtual uint32_t modifyDamage(Unit& /*target*/, const DamageRequest& /*request*/, uint32_t damage)
		{
			return damage;
		}
	};
}
