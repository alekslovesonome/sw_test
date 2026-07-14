#pragma once

#include "Game/Core/Components/AttackComponent.hpp"

#include <cstdint>

namespace sw::game
{
	// Ranged: an AttackComponent with range 2..maxRange (can't hit an adjacent
	// enemy). Sibling of MeleeAttackComponent so a unit can carry both.
	class RangedAttackComponent final : public AttackComponent
	{
	public:
		RangedAttackComponent(
				const uint32_t damage, const uint32_t maxRange, const bool canAttackOnlyIfThereAreNoAdjacentTargets) :
				AttackComponent(damage, 2, maxRange, canAttackOnlyIfThereAreNoAdjacentTargets)
		{}
	};
}
