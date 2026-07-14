#pragma once

#include <cstdint>
#include <random>

namespace sw::game
{
	// Shared random-number helpers.
	inline std::mt19937& randomEngine()
	{
		static std::mt19937 engine{std::random_device{}()};
		return engine;
	}

	// Succeeds with probability chance/1000 (the game's convention for abilities).
	[[nodiscard]]
	inline bool rollChance(const uint32_t chance)
	{
		std::uniform_int_distribution<uint32_t> dist(1, 1000);
		return dist(randomEngine()) < chance;
	}
}
