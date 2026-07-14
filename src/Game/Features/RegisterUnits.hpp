#pragma once

namespace sw::game
{
	class UnitFactoryRegistry;
	class World;

	// The one place that lists the game's units. Add a unit type with a line here.
	void registerUnits(UnitFactoryRegistry& registry, World& world);
}
