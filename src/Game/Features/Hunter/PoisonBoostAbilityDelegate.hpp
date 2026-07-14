#pragma once

#include "Game/Core/Combat/IAbilityDelegate.hpp"

#include <cstdint>
#include <span>

namespace sw
{
	class EventSystem;
}

namespace sw::game
{
	// Doubles a poison tick when the target also carries rending that turn. The one
	// place that knows poison and rending interact.
	class PoisonBoostAbilityDelegate final : public IAbilityDelegate
	{
	public:
		explicit PoisonBoostAbilityDelegate(EventSystem& events) :
				_events(events)
		{}

		[[nodiscard]]
		uint32_t modifyDamage(
				const ActiveAbility& ability,
				uint32_t turnIndex,
				uint32_t totalTurns,
				uint32_t damage,
				std::span<const ActiveAbility* const> abilitiesOnTarget,
				uint32_t worldTick) override;

	private:
		EventSystem& _events;
	};
}
