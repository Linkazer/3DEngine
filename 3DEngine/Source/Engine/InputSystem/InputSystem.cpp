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
	inputProvider->Initialize(window
		, [this](const KeyInput& input) { OnPressInput(input); }
		, [this](const KeyInput& input) { OnReleaseInput(input); }
		, [this](int mouseButton) { OnPressMouseButton(mouseButton); }
		, [this](int mouseButton) { OnReleaseMouseButton(mouseButton); });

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

bool InputSystem::GetMouseButtonPressed(int button)
{
	return std::find(pressedMouseButtons.begin(), pressedMouseButtons.end(), button) != pressedMouseButtons.end();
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
		keyInputEvents[input].performedDelegate.RemoveCallback(handle);
		break;
	case InputEvent::Canceled:
		keyInputEvents[input].canceledDelegate.RemoveCallback(handle);
		break;
	}
}

DelegateHandle InputSystem::AddMouseButtonCallback(int button, InputEvent event, std::function<void()> callback)
{
	switch (event)
	{
	case InputEvent::Started:
		return mouseButtonEvents[button].startedDelegate.AddCallback(callback);
	case InputEvent::Performed:
		return mouseButtonEvents[button].performedDelegate.AddCallback(callback);
	case InputEvent::Canceled:
		return mouseButtonEvents[button].canceledDelegate.AddCallback(callback);
	}
	return DelegateHandle();
}

void InputSystem::RemoveMouseButtonCallback(int button, InputEvent event, const DelegateHandle& handle)
{
	switch (event)
	{
	case InputEvent::Started:
		mouseButtonEvents[button].startedDelegate.RemoveCallback(handle);
		break;
	case InputEvent::Performed:
		mouseButtonEvents[button].performedDelegate.RemoveCallback(handle);
		break;
	case InputEvent::Canceled:
		mouseButtonEvents[button].canceledDelegate.RemoveCallback(handle);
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

void InputSystem::OnPressInput(const KeyInput& input)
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

void InputSystem::OnPressMouseButton(int mouseButton)
{
	if (std::find(pressedMouseButtons.begin(), pressedMouseButtons.end(), mouseButton) == pressedMouseButtons.end())
	{
		pressedMouseButtons.push_back(mouseButton);

		if (mouseButtonEvents.contains(mouseButton))
		{
			mouseButtonEvents[mouseButton].startedDelegate.Invoke();
		}
	}
}

void InputSystem::OnReleaseMouseButton(int mouseButton)
{
	auto it = std::find(pressedMouseButtons.begin(), pressedMouseButtons.end(), mouseButton);
	if (it != pressedMouseButtons.end())
	{
		pressedMouseButtons.erase(it);

		if (mouseButtonEvents.contains(mouseButton))
		{
			mouseButtonEvents[mouseButton].canceledDelegate.Invoke();
		}
	}
}
