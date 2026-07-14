#include "RegisterUnits.hpp"

#include "Game/Core/World/UnitFactoryRegistry.hpp"
#include "Hunter/Hunter.hpp"
#include "Swordsman/Swordsman.hpp"

namespace sw::game
{
	void registerUnits(UnitFactoryRegistry& registry, World& world)
	{
		registry.registerUnit<io::SpawnSwordsman>("swordsman", makeSwordsman);
		registry.registerUnit<io::SpawnHunter>("hunter", makeHunter);

		installHunterAbilities(world);
	}
}
