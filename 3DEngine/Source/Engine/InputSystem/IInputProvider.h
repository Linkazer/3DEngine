#pragma once
#include <functional>

#include <glm\glm.hpp>

#include "Engine\InputSystem\KeyInput.h"
#include "Engine\Delegate.h"

class GLFWwindow;

class IInputProvider
{
public :
	IInputProvider() = default;
	virtual ~IInputProvider() = default;

	virtual bool Initialize(GLFWwindow* window, std::function<void(const KeyInput&)> callbackPressInput, std::function<void(const KeyInput&)> callbackReleaseInput) = 0;
	virtual void Clean() = 0;

	virtual void ProcessInputs() = 0;

	virtual void OnPressInput(const KeyInput& inputPressed) = 0;
	virtual void OnReleaseInput(const KeyInput& inputReleased) = 0;

	virtual const glm::vec2& GetMousePosition() const = 0;
	virtual void ShowMouse(bool show) = 0;

protected :
	bool isMouseShown = true;
};

