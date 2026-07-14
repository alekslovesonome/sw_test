#pragma once

#include "Game/Core/Actions/IAction.hpp"

namespace sw::game
{
	class PoisonAbilityAction final : public IAction
	{
	public:
		bool execute(Unit& unit, World& world) override;
	};
}
