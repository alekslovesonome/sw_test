#pragma once

#include "../Utils/Position.hpp"

#include <map>
#include <optional>
#include <tuple>
#include <vector>

namespace sw::game
{
	class Map
	{
	public:
		Map(uint32_t width, uint32_t height);
		~Map() = default;

		[[nodiscard]]
		bool isValid() const
		{
			return _width > 0 && _height > 0;
		}

		[[nodiscard]]
		bool isPositionFree(Position position) const;

		// One step toward the target, or nullopt if that cell is taken.
		[[nodiscard]]
		std::optional<Position> nextStepToward(Position currentPosition, Position targetPosition) const;

		// Place (or move) a unit. shapeOffsets = extra cells beyond the anchor
		// (nullopt = single cell). A non-blocking unit is tracked but doesn't make
		// its cells un-free (a wall, a flying raven).
		void move(
				uint32_t unitId,
				Position position,
				const std::optional<std::vector<Position>>& shapeOffsets = std::nullopt,
				bool blocking = true);
		void remove(uint32_t unitId);

	private:
		uint32_t _width{0};
		uint32_t _height{0};

		// Cells each unit covers, and whether they block.
		std::map<uint32_t, std::tuple<std::vector<Position>, bool>> _cellsByUnitId;
	};
}
