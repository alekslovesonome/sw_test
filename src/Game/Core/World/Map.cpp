#include "Map.hpp"

#include "../Utils/MathUtils.hpp"

#include <algorithm>
#include <ranges>

namespace sw::game
{
	Map::Map(const uint32_t width, const uint32_t height) :
			_width(width),
			_height(height)
	{}

	bool Map::isPositionFree(const Position position) const
	{
		if (position.x >= _width || position.y >= _height)
		{
			return false;
		}
		return !std::ranges::any_of(
				_cellsByUnitId,
				[&position](const auto& entry)
				{
					const auto& [cells, blocking] = entry.second;
					// A non-blocking unit occupies its cells but never blocks them —
					// skip it without even looking at its cells.
					if (!blocking)
					{
						return false;
					}
					return std::ranges::find(cells, position) != cells.end();
				});
	}

	std::optional<Position> Map::nextStepToward(const Position currentPosition, const Position targetPosition) const
	{
		Position nextPosition = currentPosition;
		if (targetPosition.x < currentPosition.x)
		{
			nextPosition.x -= 1;
		}
		else if (targetPosition.x > currentPosition.x)
		{
			nextPosition.x += 1;
		}
		if (targetPosition.y < currentPosition.y)
		{
			nextPosition.y -= 1;
		}
		else if (targetPosition.y > currentPosition.y)
		{
			nextPosition.y += 1;
		}
		if (isPositionFree(nextPosition))
		{
			return nextPosition;
		}
		return std::nullopt;
	}

	void Map::move(
			const uint32_t unitId,
			const Position position,
			const std::optional<std::vector<Position>>& shapeOffsets,
			const bool blocking)
	{
		// All cells the unit covers, always recorded (blocking or not) so the map
		// always knows where the unit is.
		_cellsByUnitId[unitId] = std::make_tuple(expandShape(position, shapeOffsets), blocking);
	}

	void Map::remove(const uint32_t unitId)
	{
		_cellsByUnitId.erase(unitId);
	}
}
