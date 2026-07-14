#pragma once

#include <cstdint>

namespace sw::io
{
	// Emitted when a poison ability's damage is doubled for a turn because the
	// poisoned unit also carries rending that turn. Reports the target, the poison's
	// normal damage this turn, and the boosted (doubled) amount actually dealt.
	struct PoisonBoosted
	{
		constexpr static const char* Name = "POISON_BOOSTED";

		uint32_t targetUnitId{};
		uint32_t originalDamage{};
		uint32_t boostedDamage{};

		template <typename Visitor>
		void visit(Visitor& visitor)
		{
			visitor.visit("targetUnitId", targetUnitId);
			visitor.visit("originalDamage", originalDamage);
			visitor.visit("boostedDamage", boostedDamage);
		}
	};
}
