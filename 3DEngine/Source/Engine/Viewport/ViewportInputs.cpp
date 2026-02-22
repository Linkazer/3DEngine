#include "ViewportInputs.h"

#include "Engine\InputSystem\InputSystem.h"
#include "Engine\InputSystem\InputKey.h"
#include "Engine\Delegate.h"
#include "Engine\Engine.h"
#include <iostream>

ViewportInputs::ViewportInputs(Transform& nTransform)
	: transform(nTransform)
	, moveForwardCallback()
	, moveBackwardCallback()
	, moveRightCallback()
	, moveLeftCallback()
	, lastMousePos(glm::vec2(0.0f, 0.0f))
	, currentMousePos(glm::vec2(0.0f, 0.0f))
{
}

void ViewportInputs::Initialize()
{
	moveForwardCallback = GetInputSystem().AddKeyInputCallback({ InputKey::W, InputModifier::None }, InputEvent::Performed, [this]() {MoveForward(1.0f); });
	moveBackwardCallback = GetInputSystem().AddKeyInputCallback({ InputKey::S, InputModifier::None }, InputEvent::Performed, [this]() {MoveForward(-1.0f); });
	moveRightCallback = GetInputSystem().AddKeyInputCallback({ InputKey::D, InputModifier::None }, InputEvent::Performed, [this]() {MoveSideway(1.0f); });
	moveLeftCallback = GetInputSystem().AddKeyInputCallback({ InputKey::A, InputModifier::None }, InputEvent::Performed, [this]() {MoveSideway(-1.0f); });

	//GetInputSystem().ShowMouse(false);
}

void ViewportInputs::Clean()
{
	GetInputSystem().RemoveKeyInputCallback({ InputKey::W, InputModifier::None }, InputEvent::Performed, moveForwardCallback);
	GetInputSystem().RemoveKeyInputCallback({ InputKey::S, InputModifier::None }, InputEvent::Performed, moveBackwardCallback);
	GetInputSystem().RemoveKeyInputCallback({ InputKey::D, InputModifier::None }, InputEvent::Performed, moveRightCallback);
	GetInputSystem().RemoveKeyInputCallback({ InputKey::A, InputModifier::None }, InputEvent::Performed, moveLeftCallback);
}

void ViewportInputs::Update()
{
	currentMousePos = GetInputSystem().GetMousePosition();

	if (GetInputSystem().GetMouseButtonPressed(1))
	{
		displayMouse = false;
		GetInputSystem().ShowMouse(displayMouse);

		if (currentMousePos != lastMousePos)
		{
			glm::vec2 mouseDirection = currentMousePos - lastMousePos;
			mouseDirection = glm::normalize(mouseDirection) * cameraRotationSpeed * Engine::DeltaTime();

			std::cout << mouseDirection.x << std::endl;

			pitch -= mouseDirection.y;
			yaw -= mouseDirection.x;

			transform.Rotate(pitch, yaw, 0.0f);

			//pitch = std::clamp(pitch, -89.0f, 89.0f); //Lock l'angle de caméra pour éviter de la retourner
		}
	}
	else if (!displayMouse)
	{
		displayMouse = true;
		GetInputSystem().ShowMouse(displayMouse);
	}

	lastMousePos = currentMousePos;
}

void ViewportInputs::MoveForward(float value)
{
	transform.SetPosition(transform.GetPosition() + transform.GetForwardVector() * value * cameraSpeed * Engine::DeltaTime());
}

void ViewportInputs::MoveSideway(float value)
{
	transform.SetPosition(transform.GetPosition() + transform.GetRightVector() * value * cameraSpeed * Engine::DeltaTime());
}