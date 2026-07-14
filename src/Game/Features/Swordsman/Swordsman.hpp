#pragma once

#include "Game/Core/World/Unit.hpp"
#include "IO/Commands/SpawnSwordsman.hpp"

namespace sw::game
{
	Unit makeSwordsman(const io::SpawnSwordsman& command);
}
