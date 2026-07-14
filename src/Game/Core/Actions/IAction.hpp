#pragma once

namespace sw::game
{
	class Unit;
	class World;

	// One thing a unit can do. A pure executor — it doesn't decide whether to run;
	// the behaviour picks it. Returns true if it actually did something.
	class IAction
	{
	public:
		virtual ~IAction() = default;

		virtual bool execute(Unit& unit, World& world) = 0;
	};
}
