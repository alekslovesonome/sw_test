#pragma once

#include "../Components/IComponent.hpp"
#include "../Utils/NonOwningPtr.hpp"
#include "../Utils/Position.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace sw::game
{
	class IBehaviour;

	// One entity type for every unit — no Swordsman/Mage subclass. What a unit is,
	// and what it can do, comes from the components it holds. The behaviour is its
	// controller (an algorithm, shared and not owned); a unit without one never acts.
	class Unit
	{
	public:
		explicit Unit(const uint32_t id, const non_owning_ptr<IBehaviour> behaviour = nullptr) :
				_id(id),
				_behaviour(behaviour)
		{}

		// Move-only: owns its components via unique_ptr.
		Unit(const Unit&) = delete;
		Unit& operator=(const Unit&) = delete;
		Unit(Unit&&) = default;
		Unit& operator=(Unit&&) = default;

		template <typename T, typename... Args>
		T& addComponent(Args&&... args)
		{
			auto component = std::make_unique<T>(std::forward<Args>(args)...);
			T& ref = *component;
			_components.push_back(std::move(component));
			return ref;
		}

		// The component of type T, or nullptr if the unit has none.
		template <typename T>
		[[nodiscard]]
		non_owning_ptr<T> getComponent() const
		{
			for (const std::unique_ptr<IComponent>& component : _components)
			{
				if (auto* typed = dynamic_cast<T*>(component.get()))
				{
					return non_owning_ptr<T>(typed);
				}
			}
			return nullptr;
		}

		template <typename T>
		[[nodiscard]]
		bool hasComponent() const
		{
			return getComponent<T>() != nullptr;
		}

		[[nodiscard]]
		uint32_t getId() const
		{
			return _id;
		}

		void setBehaviour(const non_owning_ptr<IBehaviour> behaviour)
		{
			_behaviour = behaviour;
		}

		[[nodiscard]]
		non_owning_ptr<IBehaviour> behaviour() const
		{
			return _behaviour;
		}

		void setIdle(const bool value)
		{
			_idle = value;
		}

		[[nodiscard]]
		bool isIdle() const
		{
			return _idle;
		}

		// Position lives in the PlacementComponent; these delegate to it. No
		// placement means no position (getter nullopt, setter false).
		[[nodiscard]]
		std::optional<Position> getCurrentPosition() const;
		bool setCurrentPosition(Position currentPosition);

		// Three-state: nullopt = can't die (no health), true = alive, false = dead.
		[[nodiscard]]
		std::optional<bool> isAlive() const;

		// Can die and has been killed. A unit that can't die is never dead.
		[[nodiscard]]
		bool isDead() const;

		// Still has something to do: alive, with an unfinished march.
		[[nodiscard]]
		bool isActive() const;

	private:
		uint32_t _id{0};
		bool _idle{true};
		non_owning_ptr<IBehaviour> _behaviour;
		std::vector<std::unique_ptr<IComponent>> _components;
	};

	// A test over a unit, for filtering when querying the world.
	using UnitPredicate = std::function<bool(const Unit&)>;
}
