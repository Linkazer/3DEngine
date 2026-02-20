#include "SceneViewport.h"

#include <GLFW\glfw3.h>

#include "Engine\SceneObjects\Transform.h"
#include "Engine\SceneObjects\Components\SOC_Camera.h"

//TEST
#include "Engine\InputSystem\InputSystem.h"
#include "Engine\InputSystem\InputKey.h"
#include "Engine\Delegate.h"
#include "Engine\Engine.h"
#include <iostream>
#include <algorithm>

SceneViewport::SceneViewport()
{
	viewportTransform = std::make_unique<Transform>();
	viewportCamera = std::make_unique<SOC_Camera>();

	moveForwardCallback = {};
	moveBackwardCallback = {};
	moveRightCallback = {};
	moveLeftCallback = {};

	lastMousePos = glm::vec2(0.0f, 0.0f);
	currentMousePos = lastMousePos;
}

SceneViewport::~SceneViewport()
{
}

void SceneViewport::Initialize(int width, int height)
{
	ChangeSize(width, height);

	viewportCamera->Initialize();
	viewportCamera->SetTransform(viewportTransform.get());

	moveForwardCallback = InputSystem::AddKeyInputCallback({ InputKey::W, InputModifier::None }, InputEvent::Performed, [this]() {MoveForward(1.0f); });
	moveBackwardCallback = InputSystem::AddKeyInputCallback({ InputKey::S, InputModifier::None }, InputEvent::Performed, [this]() {MoveForward(-1.0f); });
	moveRightCallback = InputSystem::AddKeyInputCallback({ InputKey::D, InputModifier::None }, InputEvent::Performed, [this]() {MoveSideway(1.0f); });
	moveLeftCallback = InputSystem::AddKeyInputCallback({ InputKey::A, InputModifier::None }, InputEvent::Performed, [this]() {MoveSideway(-1.0f); });

	InputSystem::ShowMouse(false);
}

void SceneViewport::Clean() 
{
	InputSystem::RemoveKeyInputCallback({ InputKey::W, InputModifier::None }, InputEvent::Performed, moveForwardCallback);
	InputSystem::RemoveKeyInputCallback({ InputKey::S, InputModifier::None }, InputEvent::Performed, moveBackwardCallback);
	InputSystem::RemoveKeyInputCallback({ InputKey::D, InputModifier::None }, InputEvent::Performed, moveRightCallback);
	InputSystem::RemoveKeyInputCallback({ InputKey::A, InputModifier::None }, InputEvent::Performed, moveLeftCallback);

	//Clean Camera
	//Clean transform
}

void SceneViewport::Update()
{
	currentMousePos = InputSystem::GetMousePosition();

	//CODE REVIEW : Faire en sorte que ce ne soit vrai que quand on appuit sur une touche. (Un GetKey pour l'InputSystem serait peut-être bien)
	if (currentMousePos != lastMousePos)
	{
		glm::vec2 mouseDirection = currentMousePos - lastMousePos;
		mouseDirection = glm::normalize(mouseDirection) * cameraRotationSpeed * Engine::DeltaTime();

		pitch -= mouseDirection.y;
		yaw -= mouseDirection.x;

		viewportTransform->Rotate(pitch, yaw, 0.0f);

		//pitch = std::clamp(pitch, -89.0f, 89.0f); //Lock l'angle de caméra pour éviter de la retourner
	}

	lastMousePos = currentMousePos;
}

void SceneViewport::Render()
{
	//Render loop
}

void SceneViewport::ChangeSize(int nWidth, int nHeight)
{
	viewportWidth = nWidth;
	viewportHeight = nHeight;

	glViewport(0, 0, viewportWidth, viewportHeight);
}

void SceneViewport::MoveForward(float value)
{
	viewportTransform->SetPosition(viewportTransform->GetPosition() + viewportTransform->GetForwardVector() * value * cameraSpeed * Engine::DeltaTime());
}

void SceneViewport::MoveSideway(float value)
{
	viewportTransform->SetPosition(viewportTransform->GetPosition() + viewportTransform->GetRightVector() * value * cameraSpeed * Engine::DeltaTime());
}