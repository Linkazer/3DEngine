#pragma once

#include <glm\glm.hpp>

#include "Engine\InputSystem\IInputProvider.h"
#include "Engine\InputSystem\InputKey.h"
#include "Engine\InputSystem\KeyInput.h"
#include "Engine\Delegate.h"

class Window;
class WindowGlfw;
class GLFWwindow;

class GLFWInputProvider : public IInputProvider
{
public :
	GLFWInputProvider() = default;
	virtual ~GLFWInputProvider() override = default;

	bool Initialize(Window& nWindow
		, std::function<void(const KeyInput&)> callbackPressInput
		, std::function<void(const KeyInput&)> callbackReleaseInput
		, std::function<void(int)> callbackPressMouseButton
		, std::function<void(int)> callbackReleaseMouseButton) override;
	void Clean() override;

	void ProcessInputs() override;

	const glm::vec2& GetMousePosition() const override;
	void ShowMouse(bool show) override;

private :
	Delegate<const KeyInput&> pressInputDelegate;
	Delegate<const KeyInput&> releaseInputDelegate;
	DelegateHandle pressInputDelegateHandle;
	DelegateHandle releaseInputDelegateHandle;

	Delegate<int> pressMouseButtonDelegate;
	Delegate<int> releaseMouseButtonDelegate;
	DelegateHandle pressMouseButtonDelegateHandle;
	DelegateHandle releaseMouseButtonDelegateHandle;


	void ProcessKeyInput(int key, int scancode, int action, int mods);
	void ProcessMouseButton(int button, int action, int mods);
	void UpdateMousePosition(double newMousePosX, double newMousePosY);

	KeyInput GetKeyInput(int key, int mods);

	InputKey GlfwKeyToInputKey(int glfwKey);
	InputModifier GlfwModsToInputModifier(int mods);

	glm::vec2 mousePosition{ 0.0f, 0.0f };

	WindowGlfw* window; //CODE REVIEW : A revoir (Pointeur direct vers Window)
	static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	static void CursorPosCallback(GLFWwindow* window, double newMousePosX, double newMousePosY);
};

