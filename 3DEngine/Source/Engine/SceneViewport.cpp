#include "SceneViewport.h"

#include <GLFW\glfw3.h>
#include <glm\glm.hpp>

#include "Engine\Window\Window.h"

//TEST
#include "Engine\InputSystem\InputSystem.h"
#include "Engine\InputSystem\InputKey.h"
#include "Engine\Delegate.h"
#include "Engine\Engine.h"
#include <iostream>
#include <algorithm>

SceneViewport::SceneViewport()
	: viewportTransform()
	, viewportCamera(viewportTransform)
	, moveForwardCallback()
	, moveBackwardCallback()
	, moveRightCallback()
	, moveLeftCallback()
	, lastMousePos(glm::vec2(0.0f, 0.0f))
	, currentMousePos(glm::vec2(0.0f, 0.0f))
{
}

void SceneViewport::Initialize(Window& nWindow)
{
	windowUsed = &nWindow;

	moveForwardCallback = GetInputSystem().AddKeyInputCallback({ InputKey::W, InputModifier::None }, InputEvent::Performed, [this]() {MoveForward(1.0f); });
	moveBackwardCallback = GetInputSystem().AddKeyInputCallback({ InputKey::S, InputModifier::None }, InputEvent::Performed, [this]() {MoveForward(-1.0f); });
	moveRightCallback = GetInputSystem().AddKeyInputCallback({ InputKey::D, InputModifier::None }, InputEvent::Performed, [this]() {MoveSideway(1.0f); });
	moveLeftCallback = GetInputSystem().AddKeyInputCallback({ InputKey::A, InputModifier::None }, InputEvent::Performed, [this]() {MoveSideway(-1.0f); });

	ChangeSize(windowUsed->GetResolution());

	changeWindowSizeCallback = windowUsed->OnChangeWindowSize().AddCallback([this](glm::ivec2 nRes) {ChangeSize(nRes); });

	//GetInputSystem().ShowMouse(false);
}

void SceneViewport::Clean() 
{
	GetInputSystem().RemoveKeyInputCallback({ InputKey::W, InputModifier::None }, InputEvent::Performed, moveForwardCallback);
	GetInputSystem().RemoveKeyInputCallback({ InputKey::S, InputModifier::None }, InputEvent::Performed, moveBackwardCallback);
	GetInputSystem().RemoveKeyInputCallback({ InputKey::D, InputModifier::None }, InputEvent::Performed, moveRightCallback);
	GetInputSystem().RemoveKeyInputCallback({ InputKey::A, InputModifier::None }, InputEvent::Performed, moveLeftCallback);

	windowUsed->OnChangeWindowSize().RemoveCallback(changeWindowSizeCallback);
}

void SceneViewport::Update()
{
	currentMousePos = GetInputSystem().GetMousePosition();

	//CODE REVIEW : Faire en sorte que ce ne soit vrai que quand on appuit sur une touche. (Un GetKey pour l'InputSystem serait peut-être bien)
	if (currentMousePos != lastMousePos)
	{
		glm::vec2 mouseDirection = currentMousePos - lastMousePos;
		mouseDirection = glm::normalize(mouseDirection) * cameraRotationSpeed * Engine::DeltaTime();

		pitch -= mouseDirection.y;
		yaw -= mouseDirection.x;

		viewportTransform.Rotate(pitch, yaw, 0.0f);

		//pitch = std::clamp(pitch, -89.0f, 89.0f); //Lock l'angle de caméra pour éviter de la retourner
	}

	lastMousePos = currentMousePos;
}

void SceneViewport::ChangeSize(glm::ivec2 nResolution)
{
	resolution = nResolution;
	viewportCamera.SetResolution(resolution);

	glViewport(0, 0, resolution.x, resolution.y); //CODE REVIEW : Voir pour bouger cette fonction, elle est spécifique à OpenGL
}

void SceneViewport::MoveForward(float value)
{
	viewportTransform.SetPosition(viewportTransform.GetPosition() + viewportTransform.GetForwardVector() * value * cameraSpeed * Engine::DeltaTime());
}

void SceneViewport::MoveSideway(float value)
{
	viewportTransform.SetPosition(viewportTransform.GetPosition() + viewportTransform.GetRightVector() * value * cameraSpeed * Engine::DeltaTime());
}