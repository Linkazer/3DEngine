#include "InputSystem.h"

#include <GLFW\glfw3.h>

#include "Engine\InputSystem\IInputProvider.h"
#include "Engine\InputSystem\Providers\GLFW\GLFWInputProvider.h"

//TEST
#include <iostream>

InputSystem::InputSystem()
	:Singleton<InputSystem>()
{
	inputProvider = std::make_unique<GLFWInputProvider>();
}


bool InputSystem::Initialize(GLFWwindow* window)
{
	inputProvider->Initialize(window, [this](const KeyInput& input) { OnStartInput(input); }, [this](const KeyInput& input) { OnReleaseInput(input); });

	return true;
}

void InputSystem::Clean()
{
	inputProvider->Clean();
}

void InputSystem::InputEvents()
{
	inputProvider->InputEvents();

	for (const KeyInput& key : pressedKeys)
	{
		if (keyInputEvents.contains(key))
		{
			keyInputEvents[key].performedDelegate.Invoke();
		}
	}
}

DelegateHandle InputSystem::AddKeyInputCallback(const KeyInput& input, InputEvent event, std::function<void()> callback)
{
	switch (event)
	{
	case InputEvent::Started:
		return instance->keyInputEvents[input].startedDelegate += callback;
	case InputEvent::Performed:
		return instance->keyInputEvents[input].performedDelegate += callback;
	case InputEvent::Canceled:
		return instance->keyInputEvents[input].canceledDelegate += callback;
	}
	return DelegateHandle();
}

void InputSystem::RemoveKeyInputCallback(const KeyInput& input, InputEvent event, const DelegateHandle& handle)
{
	switch (event)
	{
	case InputEvent::Started:
		instance->keyInputEvents[input].startedDelegate -= handle;
		break;
	case InputEvent::Performed:
		break;
		instance->keyInputEvents[input].performedDelegate -= handle;
	case InputEvent::Canceled:
		instance->keyInputEvents[input].canceledDelegate -= handle;
		break;
	}
}

const glm::vec2& InputSystem::GetMousePosition()
{
	return instance->inputProvider->GetMousePosition();
}

void InputSystem::ShowMouse(bool show)
{
	instance->inputProvider->ShowMouse(show);
}

void InputSystem::OnStartInput(const KeyInput& input)
{
	if (std::find(pressedKeys.begin(), pressedKeys.end(), input) == pressedKeys.end())
	{
		pressedKeys.push_back(input);

		if (keyInputEvents.contains(input))
		{
			keyInputEvents[input].startedDelegate.Invoke();
		}
	}
}

void InputSystem::OnReleaseInput(const KeyInput& input)
{
	auto it = std::find(pressedKeys.begin(), pressedKeys.end(), input);
	if (it != pressedKeys.end())
	{
		pressedKeys.erase(it);

		if (keyInputEvents.contains(input))
		{
			keyInputEvents[input].canceledDelegate.Invoke();
		}
	}
}
