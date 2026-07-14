#include "AbilitySystem.hpp"

#include "../World/Unit.hpp"
#include "DamageRequest.hpp"
#include "DamageSystem.hpp"

#include <algorithm>
#include <span>

namespace sw::game
{
	bool AbilitySystem::addDelegate(non_owning_ptr<IAbilityDelegate> delegate)
	{
		const bool alreadyRegistered = std::ranges::any_of(
				_delegates, [&](const non_owning_ptr<IAbilityDelegate> d) { return d.get() == delegate.get(); });
		if (alreadyRegistered)
		{
			return false;
		}
		_delegates.push_back(delegate);
		return true;
	}

	void AbilitySystem::apply(Unit& target, Unit& source, const Ability& ability)
	{
		_abilities.push_back(
				ActiveAbility{AbilityTarget{target.getId()}, source.getId(), ability.damagePerTurn, 0, ability.name});
	}

	void AbilitySystem::applyToArea(std::vector<Position> cells, Unit& source, const Ability& ability)
	{
		_abilities.push_back(
				ActiveAbility{AbilityTarget{std::move(cells)}, source.getId(), ability.damagePerTurn, 0, ability.name});
	}

	void AbilitySystem::tick(const uint32_t worldTick)
	{
		// The resolver returns everyone an ability hits this turn — one unit or all
		// units on an area — so ticking is the same either way.
		for (ActiveAbility& ability : _abilities)
		{
			if (ability.expired())
			{
				continue;
			}

			const uint32_t totalTurns = static_cast<uint32_t>(ability.damagePerTurn.size());
			const std::vector<non_owning_ptr<Unit>> victims = _unitLookup(ability.target);
			for (const non_owning_ptr<Unit>& victim : victims)
			{
				if (victim == nullptr || victim->isDead())
				{
					continue;
				}
				applyTurnTo(*victim, ability, totalTurns, worldTick);
			}

			++ability.turnIndex;
		}

		// Drop finished abilities, and unit abilities whose target is gone.
		std::erase_if(
				_abilities,
				[this](const ActiveAbility& ability)
				{
					if (ability.expired())
					{
						return true;
					}
					return std::holds_alternative<uint32_t>(ability.target) && _unitLookup(ability.target).empty();
				});
	}

	void AbilitySystem::applyTurnTo(
			Unit& victim, const ActiveAbility& ability, const uint32_t totalTurns, const uint32_t worldTick)
	{
		// Abilities on this victim, so a delegate can react to combinations.
		std::vector<const ActiveAbility*> abilitiesOnVictim;
		for (const ActiveAbility& other : _abilities)
		{
			const std::vector<non_owning_ptr<Unit>> others = _unitLookup(other.target);
			if (std::ranges::any_of(others, [&](const non_owning_ptr<Unit> u) { return u.get() == &victim; }))
			{
				abilitiesOnVictim.push_back(&other);
			}
		}
		const std::span<const ActiveAbility* const> onVictim(abilitiesOnVictim);

		// This turn's amount, adjusted by the delegates.
		uint32_t amount = ability.damagePerTurn[ability.turnIndex];
		for (const non_owning_ptr<IAbilityDelegate>& delegate : _delegates)
		{
			amount = delegate->modifyDamage(ability, ability.turnIndex, totalTurns, amount, onVictim, worldTick);
		}

		const DamageRequest request{amount, ability.sourceId, DamageReport::Ability, ability.name};
		_damageSystem.apply(victim, request, worldTick);
	}
}
