#include "Hunter.hpp"

#include "Game/Core/Actions/IBehaviour.hpp"
#include "Game/Core/Combat/AbilitySystem.hpp"
#include "Game/Core/Components/HealthComponent.hpp"
#include "Game/Core/Components/MarchTargetComponent.hpp"
#include "Game/Core/Components/MovementComponent.hpp"
#include "Game/Core/Components/PlacementComponent.hpp"
#include "Game/Core/Utils/NonOwningPtr.hpp"
#include "Game/Core/World/World.hpp"
#include "Game/Features/Components/MeleeAttackComponent.hpp"
#include "Game/Features/Components/RangedAttackComponent.hpp"
#include "HunterBehaviour.hpp"
#include "PoisonBoostAbilityDelegate.hpp"
#include "PoisonComponent.hpp"

namespace sw::game
{
	void installHunterAbilities(World& world)
	{
		static PoisonBoostAbilityDelegate poisonBoostDelegate(world.events());
		world.abilitySystem().addDelegate(non_owning_ptr<IAbilityDelegate>(&poisonBoostDelegate));
	}

	Unit makeHunter(const io::SpawnHunter& command)
	{
		static HunterBehaviour behaviour;

		Unit unit(command.unitId, non_owning_ptr<IBehaviour>(&behaviour));
		unit.addComponent<PlacementComponent>(Position{command.x, command.y});
		unit.addComponent<HealthComponent>(command.hp);
		unit.addComponent<MovementComponent>();	 // 1 step per turn
		unit.addComponent<MarchTargetComponent>();
		unit.addComponent<MeleeAttackComponent>(command.strength);
		unit.addComponent<RangedAttackComponent>(command.agility, command.range, true);	 // shot 2..range, no adjacent
		unit.addComponent<PoisonComponent>(command.chance, command.poison);
		return unit;
	}
}
