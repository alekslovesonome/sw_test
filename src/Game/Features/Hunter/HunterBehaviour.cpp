#include "HunterBehaviour.hpp"

#include "Game/Core/Actions/IAction.hpp"
#include "Game/Core/Utils/Random.hpp"
#include "Game/Core/Utils/TargetPredicates.hpp"
#include "Game/Core/World/Unit.hpp"
#include "Game/Core/World/World.hpp"
#include "Game/Features/Components/RangedAttackComponent.hpp"
#include "PoisonComponent.hpp"

#include <optional>

namespace sw::game
{
	non_owning_ptr<IAction> HunterBehaviour::choose(Unit& unit, World& world)
	{
		const std::optional<Position> position = unit.getCurrentPosition();
		if (position.has_value())
		{
			const bool hasAdjacentEnemy = !world.findOtherUnits(unit.getId(), withinRadius(*position, 1)).empty();

			// Shoot first if the shot is usable and has a target. The shot's own flag
			// says whether an adjacent enemy blocks it — the behaviour just asks.
			const non_owning_ptr<RangedAttackComponent> ranged = unit.getComponent<RangedAttackComponent>();
			const bool shotBlocked
					= ranged != nullptr && ranged->canAttackOnlyIfThereAreNoAdjacentTargets() && hasAdjacentEnemy;
			if (ranged != nullptr && !shotBlocked
				&& !world.findOtherUnits(unit.getId(), withinRange(*position, ranged->minRange(), ranged->maxRange()))
							.empty())
			{
				// roll for poisoned arrows, otherwise a normal shot
				const non_owning_ptr<PoisonComponent> poison = unit.getComponent<PoisonComponent>();
				if (poison != nullptr && rollChance(poison->chance()))
				{
					return non_owning_ptr<IAction>(&_poison);
				}
				return non_owning_ptr<IAction>(&_shot);
			}

			// else melee an adjacent enemy
			if (hasAdjacentEnemy)
			{
				return non_owning_ptr<IAction>(&_melee);
			}
		}

		// nothing to do, move
		return non_owning_ptr<IAction>(&_move);
	}
}
