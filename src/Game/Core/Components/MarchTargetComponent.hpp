#pragma once

#include "../Utils/Position.hpp"
#include "IComponent.hpp"

#include <optional>

namespace sw::game
{
	// The unit's current march target, if any (set by MARCH, cleared on arrival).
	// Separate from MovementComponent, which is the ability to move.
	class MarchTargetComponent final : public IComponent
	{
	public:
		[[nodiscard]]
		std::optional<Position> target() const
		{
			return _target;
		}

		void setTarget(const Position target)
		{
			_target = target;
		}

		void clearTarget()
		{
			_target.reset();
		}

	private:
		std::optional<Position> _target;
	};
}
