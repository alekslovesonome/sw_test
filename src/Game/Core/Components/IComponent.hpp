#pragma once

namespace sw::game
{
	// Base for everything a unit is built from.
	// A Unit is not a class hierarchy, but a set of components.

	class IComponent
	{
	public:
		virtual ~IComponent() = default;
	};
}
