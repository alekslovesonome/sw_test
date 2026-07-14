#pragma once

#include "IAction.hpp"

namespace sw::game
{
	// Generic movement: step one cell toward the unit's march target. Shared by
	// every unit that can move
	class MoveAction final : public IAction
	{
	public:
		bool execute(Unit& unit, World& world) override;
	};
}
