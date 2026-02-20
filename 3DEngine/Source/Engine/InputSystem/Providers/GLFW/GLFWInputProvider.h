#pragma once

#include <glm\glm.hpp>

#include "Engine\InputSystem\IInputProvider.h"
#include "Engine\InputSystem\InputKey.h"
#include "Engine\InputSystem\KeyInput.h"
#include "Engine\Delegate.h"

class GLFWwindow;

class GLFWInputProvider : public IInputProvider
{
public :
	GLFWInputProvider() = default;
	virtual ~GLFWInputProvider() = default;

	bool Initialize(GLFWwindow* nWindow, std::function<void(const KeyInput&)> callbackPressInput, std::function<void(const KeyInput&)> callbackReleaseInput) override;
	void Clean() override;

	void InputEvents() override;

	void OnPressInput(KeyInput inputPressed) override;
	void OnReleaseInput(KeyInput inputReleased) override;

	const glm::vec2& GetMousePosition() const override;
	void ShowMouse(bool show) override;

private :
	inline static Delegate<void, const KeyInput&> pressInputDelegate;
	inline static Delegate<void, const KeyInput&> releaseInputDelegate;

	DelegateHandle pressInputDelegateHandle;
	DelegateHandle releaseInputDelegateHandle;

	static void ProcessKeyInput(GLFWwindow* window, int key, int scancode, int action, int mods);
	static KeyInput GetKeyInput(int key, int mods);

	static InputKey GlfwKeyToInputKey(int glfwKey);
	static InputModifier GlfwModsToInputModifier(int mods);

	static void MousePositionCallback(GLFWwindow* window, double newMousePosX, double newMousePosY);
	inline static glm::vec2 mousePosition{ 0.0f, 0.0f };

	GLFWwindow* window; //CODE REVIEW : A revoir (Pointeur direct vers Window
};

