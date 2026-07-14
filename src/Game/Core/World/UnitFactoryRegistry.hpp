#pragma once

#include "IO/System/CommandParser.hpp"
#include "Unit.hpp"
#include "World.hpp"

#include <functional>
#include <string>
#include <vector>

namespace sw::game
{
	// Maps spawn commands to their unit factories, so main names no unit type.
	class UnitFactoryRegistry
	{
	public:
		// On `Command`, build the unit with `factory` and spawn it as `unitType`.
		template <typename Command>
		void registerUnit(std::string unitType, std::function<Unit(const Command&)> factory)
		{
			_installers.push_back(
					[unitType = std::move(unitType), factory = std::move(factory)](
							io::CommandParser& parser, World& world)
					{
						parser.add<Command>([&world, unitType, factory](Command command)
											{ world.spawnUnit(factory(command), unitType); });
					});
		}

		// Wires every registered command into the parser.
		void installInto(io::CommandParser& parser, World& world) const
		{
			for (const auto& installer : _installers)
			{
				installer(parser, world);
			}
		}

	private:
		std::vector<std::function<void(io::CommandParser&, World&)>> _installers;
	};
}
