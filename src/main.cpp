#include "Game/Core/World/UnitFactoryRegistry.hpp"
#include "Game/Core/World/World.hpp"
#include "Game/Features/RegisterUnits.hpp"
#include "IO/Commands/CreateMap.hpp"
#include "IO/Commands/March.hpp"
#include "IO/System/CommandParser.hpp"

#include <fstream>

int main(int argc, char** argv)
{
	using namespace sw;

	if (argc != 2)
	{
		throw std::runtime_error("Error: No file specified in command line argument");
	}

	std::ifstream file(argv[1]);
	if (!file)
	{
		throw std::runtime_error("Error: File not found - " + std::string(argv[1]));
	}

	game::World world;

	// Units register themselves; main names none of them.
	game::UnitFactoryRegistry unitFactories;
	game::registerUnits(unitFactories, world);

	io::CommandParser parser;
	parser.add<io::CreateMap>([&world](auto command) { world.createMap(command.width, command.height); });
	parser.add<io::March>([&world](auto command) { world.march(command.unitId, {command.targetX, command.targetY}); });
	unitFactories.installInto(parser, world);

	parser.parse(file);

	while (!world.isGameOver())
	{
		world.step();
	}

	return 0;
}
