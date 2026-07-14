#pragma once

#include "../Utils/NonOwningPtr.hpp"
#include "../Utils/Position.hpp"
#include "Ability.hpp"
#include "IAbilityDelegate.hpp"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <string>
#include <variant>
#include <vector>

namespace sw::game
{
	class DamageSystem;
	class Unit;

	// What an ability hits: a single unit (by id), or an area of cells (whoever
	// stands on them each turn — a mage's firewall).
	using AbilityTarget = std::variant<uint32_t, std::vector<Position>>;

	// An ability in progress: deals one entry of damagePerTurn each turn (turnIndex
	// is the next), from sourceId, against target. The full schedule is kept so a
	// delegate can see past and future turns; name lets delegates tell abilities apart.
	struct ActiveAbility
	{
		AbilityTarget target;
		uint32_t sourceId{0};
		std::vector<uint32_t> damagePerTurn;
		uint32_t turnIndex{0};
		std::string name;

		[[nodiscard]]
		bool expired() const
		{
			return turnIndex >= damagePerTurn.size();
		}
	};

	// All abilities go through here (like DamageSystem for damage). apply() records
	// an ability; tick() deals its damage over its lifetime, letting delegates adjust
	// each amount (e.g. poison doubling on a rended turn).
	class AbilitySystem
	{
	public:
		// Resolves a target to the units it hits this turn (one unit, or everyone on
		// an area's cells). The unit-vs-area branch lives in this callback.
		using UnitLookup = std::function<std::vector<non_owning_ptr<Unit>>(const AbilityTarget& target)>;

		AbilitySystem(DamageSystem& damageSystem, UnitLookup unitLookup) :
				_damageSystem(damageSystem),
				_unitLookup(std::move(unitLookup))
		{}

		// Registers a delegate (not owned). False if already registered.
		bool addDelegate(non_owning_ptr<IAbilityDelegate> delegate);

		// Applies an ability to a single unit, or to an area of cells.
		void apply(Unit& target, Unit& source, const Ability& ability);
		void applyToArea(std::vector<Position> cells, Unit& source, const Ability& ability);

		// Advances every active ability one turn. Called once per world step.
		void tick(uint32_t worldTick);

	private:
		void applyTurnTo(Unit& victim, const ActiveAbility& ability, uint32_t totalTurns, uint32_t worldTick);

		DamageSystem& _damageSystem;
		UnitLookup _unitLookup;
		std::vector<non_owning_ptr<IAbilityDelegate>> _delegates;
		std::vector<ActiveAbility> _abilities;
	};
}
