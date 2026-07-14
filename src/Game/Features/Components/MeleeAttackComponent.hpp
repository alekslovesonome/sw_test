#pragma once

#include "Game/Core/Components/AttackComponent.hpp"

#include <cstdint>

namespace sw::game
{
	// Melee: an AttackComponent fixed to range 1..1. A distinct type so a unit can
	// carry both a melee and a ranged attack and tell them apart by getComponent<>.
	class MeleeAttackComponent final : public AttackComponent
	{
	public:
		explicit MeleeAttackComponent(const uint32_t damage) :
				AttackComponent(damage, 1, 1)
		{}
	};
}
