#pragma once

#include "IComponent.hpp"

#include <cstdint>

namespace sw::game
{
	// Gives a unit hit points. Any unit that can take damage has one; a unit
	// without it (e.g. an invulnerable tower) simply omits the component.
	class HealthComponent final : public IComponent
	{
	public:
		explicit HealthComponent(const uint32_t hp) :
				_hp(hp)
		{}

		// Applies damage (clamped at 0) and returns the HP actually removed.
		uint32_t applyDamage(uint32_t damage);

		[[nodiscard]]
		uint32_t hp() const
		{
			return _hp;
		}

		[[nodiscard]]
		bool isAlive() const
		{
			return _hp > 0;
		}

	private:
		uint32_t _hp{0};
	};
}
