#pragma once

#include "IComponent.hpp"

#include <cstdint>

namespace sw::game
{
	// Can attack for `damage` at distance [minRange, maxRange]. Melee is 1..1,
	// ranged is 2..N; subclasses fix the range (see Melee/RangedAttackComponent).
	// canAttackOnlyIfThereAreNoAdjacentTargets: only usable with no enemy adjacent
	// (a hunter can't shoot while something is next to it).
	class AttackComponent : public IComponent
	{
	public:
		AttackComponent(
				const uint32_t damage,
				const uint32_t minRange,
				const uint32_t maxRange,
				const bool canAttackOnlyIfThereAreNoAdjacentTargets = false) :
				_damage(damage),
				_minRange(minRange),
				_maxRange(maxRange),
				_canAttackOnlyIfThereAreNoAdjacentTargets(canAttackOnlyIfThereAreNoAdjacentTargets)
		{}

		[[nodiscard]]
		uint32_t damage() const
		{
			return _damage;
		}

		[[nodiscard]]
		uint32_t minRange() const
		{
			return _minRange;
		}

		[[nodiscard]]
		uint32_t maxRange() const
		{
			return _maxRange;
		}

		[[nodiscard]]
		bool canAttackOnlyIfThereAreNoAdjacentTargets() const
		{
			return _canAttackOnlyIfThereAreNoAdjacentTargets;
		}

	private:
		uint32_t _damage{0};
		uint32_t _minRange{1};
		uint32_t _maxRange{1};
		bool _canAttackOnlyIfThereAreNoAdjacentTargets{false};
	};
}
