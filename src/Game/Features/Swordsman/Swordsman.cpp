#include "Swordsman.hpp"

#include "Game/Core/Actions/IBehaviour.hpp"
#include "Game/Core/Components/HealthComponent.hpp"
#include "Game/Core/Components/MarchTargetComponent.hpp"
#include "Game/Core/Components/MovementComponent.hpp"
#include "Game/Core/Components/PlacementComponent.hpp"
#include "Game/Core/Utils/NonOwningPtr.hpp"
#include "Game/Features/Components/MeleeAttackComponent.hpp"
#include "RendingComponent.hpp"
#include "SwordsmanBehaviour.hpp"

namespace sw::game
{
	Unit makeSwordsman(const io::SpawnSwordsman& command)
	{
		static SwordsmanBehaviour behaviour;

		Unit unit(command.unitId, non_owning_ptr<IBehaviour>(&behaviour));
		unit.addComponent<PlacementComponent>(Position{command.x, command.y});
		unit.addComponent<HealthComponent>(command.hp);
		unit.addComponent<MovementComponent>();	 // 1 step per turn
		unit.addComponent<MarchTargetComponent>();
		unit.addComponent<MeleeAttackComponent>(command.strength);
		unit.addComponent<RendingComponent>(command.chance, command.rending);
		return unit;
	}
}
