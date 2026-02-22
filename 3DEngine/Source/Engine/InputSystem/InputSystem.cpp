#include "InputSystem.h"

#include "Engine\InputSystem\IInputProvider.h"
#include "Engine\InputSystem\Providers\GLFW\GLFWInputProvider.h"

//TEST
#include <iostream>

static InputSystem* inputSystem;

InputSystem& GetInputSystem()
{
	assert(inputSystem && "Input System not initialized!");
	return *inputSystem;
}

InputSystem::InputSystem()
	: inputProvider(std::make_unique<GLFWInputProvider>())
{
	inputSystem = this;
}


bool InputSystem::Initialize(Window& window)
{
	inputProvider->Initialize(window, [this](const KeyInput& input) { OnStartInput(input); }, [this](const KeyInput& input) { OnReleaseInput(input); });

	return true;
}

void InputSystem::Clean()
{
	inputProvider->Clean();
}

void InputSystem::ProcessInputs()
{
	inputProvider->ProcessInputs();

	for (const KeyInput& key : pressedKeys)
	{
		if (keyInputEvents.contains(key))
		{
			keyInputEvents[key].performedDelegate.Invoke();
		}
	}
}

bool InputSystem::GetKeyPressed(const KeyInput& key)
{
	return std::find(pressedKeys.begin(), pressedKeys.end(), key) != pressedKeys.end();
}

DelegateHandle InputSystem::AddKeyInputCallback(const KeyInput& input, InputEvent event, std::function<void()> callback)
{
	switch (event)
	{
	case InputEvent::Started:
		return keyInputEvents[input].startedDelegate.AddCallback(callback);
	case InputEvent::Performed:
		return keyInputEvents[input].performedDelegate.AddCallback(callback);
	case InputEvent::Canceled:
		return keyInputEvents[input].canceledDelegate.AddCallback(callback);
	}
	return DelegateHandle();
}

void InputSystem::RemoveKeyInputCallback(const KeyInput& input, InputEvent event, const DelegateHandle& handle)
{
	switch (event)
	{
	case InputEvent::Started:
		keyInputEvents[input].startedDelegate.RemoveCallback(handle);
		break;
	case InputEvent::Performed:
		break;
		keyInputEvents[input].performedDelegate.RemoveCallback(handle);
	case InputEvent::Canceled:
		keyInputEvents[input].canceledDelegate.RemoveCallback(handle);
		break;
	}
}

const glm::vec2& InputSystem::GetMousePosition()
{
	return inputProvider->GetMousePosition();
}

void InputSystem::ShowMouse(bool show)
{
	inputProvider->ShowMouse(show);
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
