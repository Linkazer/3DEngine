#pragma once
#include "Engine\InputSystem\InputKey.h"

struct KeyInput
{
public:
	InputKey key = InputKey::Unknown;
	InputModifier modifier = InputModifier::None;

	bool operator==(const KeyInput& ka2) const
	{
		return key == ka2.key && modifier == ka2.modifier;
	}

	auto operator<=>(const KeyInput& ka2) const
	{
		return key <=> ka2.key;
	}
};