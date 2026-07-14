#pragma once

#include "Game/Core/Actions/AttackAction.hpp"
#include "Game/Core/Actions/IBehaviour.hpp"
#include "Game/Core/Actions/MoveAction.hpp"
#include "Game/Features/Components/MeleeAttackComponent.hpp"
#include "RendingAbilityAction.hpp"

namespace sw::game
{
	class IAction;

	class SwordsmanBehaviour final : public IBehaviour
	{
	public:
		non_owning_ptr<IAction> choose(Unit& unit, World& world) override;

	private:
		RendingAbilityAction _rending;
		AttackAction<MeleeAttackComponent> _melee;
		MoveAction _move;
	};
}
