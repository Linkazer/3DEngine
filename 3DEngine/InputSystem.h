#include "Singleton.h"

#pragma once
class InputSystem : public Singleton<InputSystem>
{
public :
	InputSystem();
	~InputSystem() = default;

	bool Initialize();
	void Clean();

	void InputEvents();

};

