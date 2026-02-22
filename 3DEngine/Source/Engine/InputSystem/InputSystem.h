#pragma once

#include <map>
#include <vector>
#include <functional>
#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"

#include "Engine\InputSystem\InputKey.h"
#include "Engine\InputSystem\KeyInput.h"
#include "Engine\InputSystem\IInputProvider.h"

class Window;

struct KeyInputEvents
{
	Delegate<void> startedDelegate;
	Delegate<void> performedDelegate;
	Delegate<void> canceledDelegate;
};

class InputSystem
{
public :
	InputSystem();
	~InputSystem() = default;

	InputSystem(const InputSystem&) = delete;
	InputSystem& operator=(const InputSystem&) = delete;

	bool Initialize(Window& window);
	void Clean();

	void ProcessInputs();

	bool GetKeyPressed(const KeyInput& key);

	DelegateHandle AddKeyInputCallback(const KeyInput& input, InputEvent event, std::function<void()> callback);
	void RemoveKeyInputCallback(const KeyInput& input, InputEvent event, const DelegateHandle& handle);

	const glm::vec2& GetMousePosition();
	void ShowMouse(bool show);

private :
	std::map<KeyInput, KeyInputEvents> keyInputEvents;
	std::vector<KeyInput> pressedKeys;

	std::unique_ptr<IInputProvider> inputProvider;

	void OnStartInput(const KeyInput& input);
	void OnReleaseInput(const KeyInput& input);
};

InputSystem& GetInputSystem();
