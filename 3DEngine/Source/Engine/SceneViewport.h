#pragma once

#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"
#include "Engine\SceneObjects\Transform.h"
#include "Engine\Camera\Camera.h"

class Window;

class SceneViewport
{
public :
	SceneViewport();
	~SceneViewport() = default;

	void Initialize(Window& nWindow);
	void Clean();

	void Update();

	void ChangeSize(glm::ivec2 nResolution);

	const Camera& GetCamera() { return viewportCamera; }

	//TEST
	void MoveForward(float value);
	void MoveSideway(float value);

private :
	glm::ivec2 resolution{ 720, 1280 };

	Window* windowUsed = nullptr;
	Camera viewportCamera;
	Transform viewportTransform;

	DelegateHandle moveForwardCallback;
	DelegateHandle moveBackwardCallback;
	DelegateHandle moveRightCallback;
	DelegateHandle moveLeftCallback;

	DelegateHandle changeWindowSizeCallback;

	//CODE REVIEW : Voir pour ajouter une classe pour gérer les inputs.
	float cameraSpeed = 1.0f;
	float cameraRotationSpeed = 360.0f;
	glm::vec2 lastMousePos;
	glm::vec2 currentMousePos;
	float pitch = 0.0f; //Rotation x
	float yaw = 0.0f; //Rotation y
};
