#include "DamageSystem.hpp"

#include "../Components/HealthComponent.hpp"
#include "../World/Map.hpp"
#include "../World/Unit.hpp"
#include "IDamageDelegate.hpp"
#include "IO/Events/UnitAbilityUsed.hpp"
#include "IO/Events/UnitAttacked.hpp"
#include "IO/Events/UnitDied.hpp"
#include "IO/System/EventSystem.hpp"

#include <algorithm>

namespace sw::game
{
	bool DamageSystem::addDelegate(non_owning_ptr<IDamageDelegate> delegate)
	{
		const bool alreadyRegistered = std::ranges::any_of(
				_delegates, [&](const non_owning_ptr<IDamageDelegate> d) { return d.get() == delegate.get(); });
		if (alreadyRegistered)
		{
			return false;
		}
		_delegates.push_back(delegate);
		return true;
	}

	DamageResult DamageSystem::apply(Unit& target, const DamageRequest& request, const uint32_t tick)
	{
		const uint32_t targetId = target.getId();

		uint32_t amount = request.amount;
		for (const non_owning_ptr<IDamageDelegate>& delegate : _delegates)
		{
			amount = delegate->modifyDamage(target, request, amount);
		}

		// A zero hit (cancelled, or zero to begin with) does nothing.
		if (amount == 0)
		{
			return DamageResult{0, false};
		}

		// No health component = invulnerable, nothing removed.
		const non_owning_ptr<HealthComponent> health = target.getComponent<HealthComponent>();
		const uint32_t dealt = health != nullptr ? health->applyDamage(amount) : 0;
		const uint32_t remainingHp = health != nullptr ? health->hp() : 0;
		const bool killed = target.isDead();

		// Ability damage reports as UNIT_ABILITY_USED, a plain hit as UNIT_ATTACKED.
		if (request.report == DamageReport::Ability)
		{
			_events.event(tick, io::UnitAbilityUsed{request.sourceUnitId, request.abilityName});
		}
		else
		{
			_events.event(tick, io::UnitAttacked{request.sourceUnitId, targetId, dealt, remainingHp});
		}

		if (killed)
		{
			_map.remove(targetId);
			_events.event(tick, io::UnitDied{targetId});
		}

		return DamageResult{dealt, killed};
	}
}
