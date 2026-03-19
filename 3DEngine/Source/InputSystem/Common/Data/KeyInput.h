#pragma once

#include <InputSystem\Common\Data\Key.h>

namespace Inputs
{
	/// <summary>
	/// Contains the data of a keyboard Input.
	/// </summary>
	struct KeyInput
	{
	public:
		Key key = Key::Unknown;
		Modifier modifier = Modifier::None;

		bool operator==(const KeyInput& ka2) const
		{
			return key == ka2.key && modifier == ka2.modifier;
		}

		auto operator<=>(const KeyInput& ka2) const
		{
			return key <=> ka2.key;
		}
	};
}