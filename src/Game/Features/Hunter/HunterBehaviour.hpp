#pragma once

#include "Game/Core/Actions/AttackAction.hpp"
#include "Game/Core/Actions/IBehaviour.hpp"
#include "Game/Core/Actions/MoveAction.hpp"
#include "Game/Features/Components/MeleeAttackComponent.hpp"
#include "Game/Features/Components/RangedAttackComponent.hpp"
#include "PoisonAbilityAction.hpp"

namespace sw::game
{
	class IAction;

	class HunterBehaviour final : public IBehaviour
	{
	public:
		non_owning_ptr<IAction> choose(Unit& unit, World& world) override;

	private:
		AttackAction<MeleeAttackComponent> _melee;
		AttackAction<RangedAttackComponent> _shot;
		PoisonAbilityAction _poison;
		MoveAction _move;
	};
}
