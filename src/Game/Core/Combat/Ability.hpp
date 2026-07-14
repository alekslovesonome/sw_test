#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sw::game
{
	// An ability applied to a unit through the AbilitySystem: a named ability that
	// deals one entry of `damagePerTurn` each turn, attributed to the unit that
	// applied it.

	struct Ability
	{
		std::string name;
		std::vector<uint32_t> damagePerTurn;
	};
}
