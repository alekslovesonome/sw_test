#pragma once

#include "../Utils/MathUtils.hpp"
#include "../Utils/Position.hpp"
#include "IComponent.hpp"

#include <optional>
#include <vector>

namespace sw::game
{
	// Where a unit sits on the map: anchor position, shape (offsets from the anchor,
	// or none for a single cell), and whether it blocks those cells. A unit without
	// this component is not on the map.
	class PlacementComponent final : public IComponent
	{
	public:
		explicit PlacementComponent(
				const Position position,
				std::optional<std::vector<Position>> shapeOffsets = std::nullopt,
				const bool blocking = true) :
				_position(position),
				_shapeOffsets(std::move(shapeOffsets)),
				_blocking(blocking)
		{}

		[[nodiscard]]
		Position position() const
		{
			return _position;
		}

		void setPosition(const Position position)
		{
			_position = position;
		}

		// Cell offsets from the anchor, or no value for a single-cell
		[[nodiscard]]
		const std::optional<std::vector<Position>>& shapeOffsets() const
		{
			return _shapeOffsets;
		}

		// Every cell the unit actually covers: the anchor, plus one per shape offset.
		// A single-cell unit covers just its anchor.
		[[nodiscard]]
		std::vector<Position> occupiedCells() const
		{
			return expandShape(_position, _shapeOffsets);
		}

		// Whether the covered cells are impassable for other units.
		[[nodiscard]]
		bool isBlocking() const
		{
			return _blocking;
		}

	private:
		Position _position;
		std::optional<std::vector<Position>> _shapeOffsets;
		bool _blocking{true};
	};
}
