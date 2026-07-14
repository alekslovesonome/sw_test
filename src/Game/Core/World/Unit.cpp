#include "Unit.hpp"

#include "../Components/HealthComponent.hpp"
#include "../Components/MarchTargetComponent.hpp"
#include "../Components/PlacementComponent.hpp"

namespace sw::game
{
	std::optional<Position> Unit::getCurrentPosition() const
	{
		const non_owning_ptr<PlacementComponent> placement = getComponent<PlacementComponent>();
		return placement != nullptr ? std::optional<Position>{placement->position()} : std::nullopt;
	}

	bool Unit::setCurrentPosition(const Position currentPosition)
	{
		const non_owning_ptr<PlacementComponent> placement = getComponent<PlacementComponent>();
		if (placement == nullptr)
		{
			return false;
		}
		placement->setPosition(currentPosition);
		return true;
	}

	std::optional<bool> Unit::isAlive() const
	{
		// No health = can't die (nullopt); otherwise alive while HP > 0.
		const non_owning_ptr<HealthComponent> health = getComponent<HealthComponent>();
		if (health == nullptr)
		{
			return std::nullopt;
		}
		return health->isAlive();
	}

	bool Unit::isDead() const
	{
		const std::optional<bool> alive = isAlive();
		return alive.has_value() && !alive.value();
	}

	bool Unit::isActive() const
	{
		if (isDead())
		{
			return false;
		}
		// Active while it has a march target it hasn't reached.
		if (const non_owning_ptr<MarchTargetComponent> march = getComponent<MarchTargetComponent>())
		{
			if (const std::optional<Position> target = march->target();
				target.has_value() && getCurrentPosition() != target.value())
			{
				return true;
			}
		}
		return !_idle;
	}
}
