#pragma once

#include "Game/Core/World/Unit.hpp"
#include "IO/Commands/SpawnHunter.hpp"

namespace sw::game
{
	class World;

	Unit makeHunter(const io::SpawnHunter& command);

	// Registers the hunter's cross-ability rules with the world's ability system.
	void installHunterAbilities(World& world);
}
