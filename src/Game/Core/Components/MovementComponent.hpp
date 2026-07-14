#pragma once

#include "IComponent.hpp"

#include <cstdint>

namespace sw::game
{
	// The capability to move, and how far per turn (stepsPerMove). A unit with
	// this component can move; one without it cannot (e.g. a tower). Where it is
	// heading is a separate concern — see MarchTargetComponent.
	class MovementComponent final : public IComponent
	{
	public:
		explicit MovementComponent(const uint32_t stepsPerMove = 1) :
				_stepsPerMove(stepsPerMove)
		{}

		[[nodiscard]]
		uint32_t stepsPerMove() const
		{
			return _stepsPerMove;
		}

	private:
		uint32_t _stepsPerMove{1};
	};
}
