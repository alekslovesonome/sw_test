#pragma once

#include "Position.hpp"

#include <cstdint>
#include <optional>
#include <vector>

namespace sw::game
{
	// Absolute difference, avoiding unsigned underflow.
	[[nodiscard]]
	inline uint32_t absDiff(const uint32_t a, const uint32_t b)
	{
		return a > b ? a - b : b - a;
	}

	// King-move distance: 1 = the 8 adjacent cells.
	[[nodiscard]]
	inline uint32_t chebyshev(const Position a, const Position b)
	{
		const uint32_t dx = absDiff(a.x, b.x);
		const uint32_t dy = absDiff(a.y, b.y);
		return dx > dy ? dx : dy;
	}

	// Splits total into steps parts that sum back to total
	// e.g. 52 over 5 -> [10,10,10,10,12]
	[[nodiscard]]
	inline std::vector<uint32_t> distributeEvenly(const uint32_t total, const uint32_t steps)
	{
		std::vector<uint32_t> parts(steps, total / steps);
		parts.back() += total % steps;
		return parts;
	}

	// Every cell a shape covers: the anchor, plus one per offset. No offsets means a
	// single-cell footprint (just the anchor).
	[[nodiscard]]
	inline std::vector<Position> expandShape(
			const Position anchor, const std::optional<std::vector<Position>>& shapeOffsets)
	{
		std::vector<Position> cells{anchor};
		if (shapeOffsets.has_value())
		{
			for (const Position offset : *shapeOffsets)
			{
				cells.push_back(anchor + offset);
			}
		}
		return cells;
	}
}
