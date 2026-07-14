#pragma once

#include <cstdint>
#include <string>

namespace sw::game
{
	// Which event a hit emits.
	enum class DamageReport
	{
		Attack,	  // UNIT_ATTACKED
		Ability,  // UNIT_ABILITY_USED
	};

	struct DamageRequest
	{
		uint32_t amount{0};
		uint32_t sourceUnitId{0};
		DamageReport report{DamageReport::Attack};
		std::string abilityName;  // only for Ability
	};
}
