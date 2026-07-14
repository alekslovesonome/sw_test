#pragma once

#include "Game/Core/Components/IComponent.hpp"

#include <cstdint>

namespace sw::game
{
	class RendingComponent final : public IComponent
	{
	public:
		RendingComponent(const uint32_t chance, const uint32_t rending) :
				_chance(chance),
				_rending(rending)
		{}

		[[nodiscard]]
		uint32_t chance() const
		{
			return _chance;
		}

		[[nodiscard]]
		uint32_t rending() const
		{
			return _rending;
		}

	private:
		uint32_t _chance{0};
		uint32_t _rending{0};
	};
}
