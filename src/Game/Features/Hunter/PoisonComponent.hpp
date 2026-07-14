#pragma once

#include "Game/Core/Components/IComponent.hpp"

#include <cstdint>

namespace sw::game
{
	class PoisonComponent final : public IComponent
	{
	public:
		static constexpr uint32_t Duration = 5;

		PoisonComponent(const uint32_t chance, const uint32_t poison) :
				_chance(chance),
				_poison(poison)
		{}

		[[nodiscard]]
		uint32_t chance() const
		{
			return _chance;
		}

		[[nodiscard]]
		uint32_t poison() const
		{
			return _poison;
		}

	private:
		uint32_t _chance{0};
		uint32_t _poison{0};
	};
}
