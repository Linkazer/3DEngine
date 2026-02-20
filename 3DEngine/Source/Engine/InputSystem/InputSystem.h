#pragma once
#include "Singleton.h"

#include <map>
#include <vector>
#include <functional>
#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"

#include "Engine\InputSystem\InputKey.h"
#include "Engine\InputSystem\KeyInput.h"

class GLFWwindow; //CODE REVIEW : Voir pour éviter d'avoir une GLFW window. Il faudrait sûrement passer par une classe intermédiaire comme pour le système d'input.
class IInputProvider;


struct KeyInputEvents
{
	Delegate<void> startedDelegate;
	Delegate<void> performedDelegate;
	Delegate<void> canceledDelegate;
};

class InputSystem : public Singleton<InputSystem>
{
public :
	InputSystem();
	~InputSystem() = default;

	bool Initialize(GLFWwindow* window);
	void Clean();

	void InputEvents();

	static DelegateHandle AddKeyInputCallback(const KeyInput& input, InputEvent event, std::function<void()> callback);
	static void RemoveKeyInputCallback(const KeyInput& input, InputEvent event, const DelegateHandle& handle);

	static const glm::vec2& GetMousePosition();
	static void ShowMouse(bool show);

private :
	std::map<KeyInput, KeyInputEvents> keyInputEvents;
	std::vector<KeyInput> pressedKeys;

	std::unique_ptr<IInputProvider> inputProvider;

	void OnStartInput(const KeyInput& input);
	void OnReleaseInput(const KeyInput& input);
};

