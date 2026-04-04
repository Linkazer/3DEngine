#include "ViewportInputs.h"

#include <Engine\Delegate.h>
#include <Engine\Engine.h>

#include <InputSystem\Common\InputSystem.h>
#include <InputSystem\Common\Data\Key.h>

#include <iostream>

using namespace Inputs;

ViewportInputs::ViewportInputs(Transform& nTransform)
	: transform(nTransform)
	, moveForwardCallback()
	, moveBackwardCallback()
	, moveRightCallback()
	, moveLeftCallback()
	, lastMousePos(glm::vec2(0.0f, 0.0f))
	, currentMousePos(glm::vec2(0.0f, 0.0f))
	, movementDirection(glm::vec2(0.0f, 0.0f))
	, displayMouse(true)
{
}

void ViewportInputs::Initialize()
{
	moveForwardCallback = InputSystem::GetInstance().AddKeyInputCallback({ Key::W, Modifier::None }, InputEvent::Performed, [this]() {MoveForward(1.0f); });
	moveBackwardCallback = InputSystem::GetInstance().AddKeyInputCallback({ Key::S, Modifier::None }, InputEvent::Performed, [this]() {MoveForward(-1.0f); });
	moveRightCallback = InputSystem::GetInstance().AddKeyInputCallback({ Key::D, Modifier::None }, InputEvent::Performed, [this]() {MoveSideway(1.0f); });
	moveLeftCallback = InputSystem::GetInstance().AddKeyInputCallback({ Key::A, Modifier::None }, InputEvent::Performed, [this]() {MoveSideway(-1.0f); });
}

void ViewportInputs::Clean()
{
	InputSystem::GetInstance().RemoveKeyInputCallback({ Key::W, Modifier::None }, InputEvent::Performed, moveForwardCallback);
	InputSystem::GetInstance().RemoveKeyInputCallback({ Key::S, Modifier::None }, InputEvent::Performed, moveBackwardCallback);
	InputSystem::GetInstance().RemoveKeyInputCallback({ Key::D, Modifier::None }, InputEvent::Performed, moveRightCallback);
	InputSystem::GetInstance().RemoveKeyInputCallback({ Key::A, Modifier::None }, InputEvent::Performed, moveLeftCallback);
}

void ViewportInputs::Update()
{
	currentMousePos = InputSystem::GetInstance().GetMousePosition();

	if (InputSystem::GetInstance().GetMouseButtonPressed(1))
	{
		displayMouse = false;
		InputSystem::GetInstance().ShowMouse(displayMouse);

		if (currentMousePos != lastMousePos)
		{
			//CODE REVIEW : Revoir quand on aura revu le Transform pour les multiples modes
			//				Voir pour passer par des Quaternions quand on fait des calculs par scripts comme ici ?
			glm::vec2 mouseDirection = (currentMousePos - lastMousePos) * cameraRotationSpeed;

			pitch -= mouseDirection.y;
			yaw -= mouseDirection.x;

			transform.Rotate(-mouseDirection.y, -mouseDirection.x, 0.0f);

			//pitch = std::clamp(pitch, -89.0f, 89.0f); //Lock l'angle de caméra pour éviter de la retourner
		}
	}
	else if (!displayMouse)
	{
		displayMouse = true;
		InputSystem::GetInstance().ShowMouse(displayMouse);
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