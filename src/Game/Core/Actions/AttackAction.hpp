#pragma once

#include "../Combat/DamageRequest.hpp"
#include "../Combat/DamageSystem.hpp"
#include "../Components/AttackComponent.hpp"
#include "../Utils/TargetPredicates.hpp"
#include "../World/Unit.hpp"
#include "../World/World.hpp"
#include "IAction.hpp"

#include <optional>
#include <vector>

namespace sw::game
{
	// Attack an enemy within the range of the unit's AttackComponent of type T,
	// for that component's damage. T selects WHICH attack a unit uses when it has
	// more than one
	template <typename AttackComponentT = AttackComponent>
	class AttackAction final : public IAction
	{
	public:
		bool execute(Unit& unit, World& world) override
		{
			const non_owning_ptr<AttackComponentT> attack = unit.getComponent<AttackComponentT>();
			if (attack == nullptr)
			{
				return false;  // unit cannot make this kind of attack
			}

			const std::optional<Position> origin = unit.getCurrentPosition();
			if (!origin.has_value())
			{
				return false;  // not on the map — nothing to attack from
			}

			const std::vector<non_owning_ptr<Unit>> targets
					= world.findOtherUnits(unit.getId(), withinRange(*origin, attack->minRange(), attack->maxRange()));
			if (targets.empty())
			{
				return false;  // no target in range
			}

			const non_owning_ptr<Unit> target = targets.front();
			world.damageSystem().apply(*target, DamageRequest{attack->damage(), unit.getId()}, world.tick());
			return true;
		}
	};
}
