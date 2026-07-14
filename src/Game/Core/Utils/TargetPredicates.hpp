#pragma once

#include "../World/Unit.hpp"
#include "MathUtils.hpp"
#include "Position.hpp"

#include <cstdint>
#include <functional>
#include <optional>

namespace sw::game
{
	// Target predicates for World::findOtherUnits. A unit off the map matches none.

	// Within `radius` of origin (radius 1 = adjacent).
	[[nodiscard]]
	inline UnitPredicate withinRadius(const Position origin, const uint32_t radius)
	{
		return [origin, radius](const Unit& u)
		{
			const std::optional<Position> position = u.getCurrentPosition();
			return position.has_value() && chebyshev(origin, *position) <= radius;
		};
	}

	// Distance from origin in [minDist, maxDist] (ranged: 2..N).
	[[nodiscard]]
	inline UnitPredicate withinRange(const Position origin, const uint32_t minDist, const uint32_t maxDist)
	{
		return [origin, minDist, maxDist](const Unit& u)
		{
			const std::optional<Position> position = u.getCurrentPosition();
			if (!position.has_value())
			{
				return false;
			}
			const uint32_t d = chebyshev(origin, *position);
			return d >= minDist && d <= maxDist;
		};
	}
}
