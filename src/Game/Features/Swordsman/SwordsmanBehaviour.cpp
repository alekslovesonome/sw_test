#include "SwordsmanBehaviour.hpp"

#include "Game/Core/Actions/IAction.hpp"
#include "Game/Core/Utils/Random.hpp"
#include "Game/Core/Utils/TargetPredicates.hpp"
#include "Game/Core/World/Unit.hpp"
#include "Game/Core/World/World.hpp"
#include "RendingComponent.hpp"

#include <optional>

namespace sw::game
{
	non_owning_ptr<IAction> SwordsmanBehaviour::choose(Unit& unit, World& world)
	{
		const std::optional<Position> position = unit.getCurrentPosition();

		// enemy next to us? hit it
		if (position.has_value() && !world.findOtherUnits(unit.getId(), withinRadius(*position, 1)).empty())
		{
			// roll for a rending hit, otherwise plain melee
			const non_owning_ptr<RendingComponent> rending = unit.getComponent<RendingComponent>();
			if (rending != nullptr && rollChance(rending->chance()))
			{
				return non_owning_ptr<IAction>(&_rending);
			}
			return non_owning_ptr<IAction>(&_melee);
		}

		// nobody to hit, walk toward the march target
		return non_owning_ptr<IAction>(&_move);
	}
}
