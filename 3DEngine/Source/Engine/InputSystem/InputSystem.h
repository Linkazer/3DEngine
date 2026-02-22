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

struct InputEvents
{
	Delegate<> startedDelegate;
	Delegate<> performedDelegate;
	Delegate<> canceledDelegate;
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
	bool GetMouseButtonPressed(int button);

	DelegateHandle AddKeyInputCallback(const KeyInput& input, InputEvent event, std::function<void()> callback);
	void RemoveKeyInputCallback(const KeyInput& input, InputEvent event, const DelegateHandle& handle);

	DelegateHandle AddMouseButtonCallback(int button, InputEvent event, std::function<void()> callback);
	void RemoveMouseButtonCallback(int button, InputEvent event, const DelegateHandle& handle);

	const glm::vec2& GetMousePosition();
	void ShowMouse(bool show);

private :
	std::map<KeyInput, InputEvents> keyInputEvents;
	std::vector<KeyInput> pressedKeys;

	std::map<int, InputEvents> mouseButtonEvents;
	std::vector<int> pressedMouseButtons;

	std::unique_ptr<IInputProvider> inputProvider;

	void OnPressInput(const KeyInput& input);
	void OnReleaseInput(const KeyInput& input);

	void OnPressMouseButton(int mouseButton);
	void OnReleaseMouseButton(int mouseButton);
};

InputSystem& GetInputSystem();
