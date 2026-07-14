#include "HealthComponent.hpp"

namespace sw::game
{
	uint32_t HealthComponent::applyDamage(const uint32_t damage)
	{
		const uint32_t before = _hp;
		_hp = damage < _hp ? _hp - damage : 0;
		return before - _hp;
	}
}
