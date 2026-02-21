#pragma once

#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"
#include "Engine\SceneObjects\Transform.h"
#include "Engine\SceneObjects\Components\SOC_Camera.h"

class SceneViewport
{
public :
	SceneViewport();
	~SceneViewport() = default;

	void Initialize(int width, int height);
	void Clean();

	void Update();

	void ChangeSize(int nWidth, int nHeight);

	const SOC_Camera& GetCamera() { return *viewportCamera; }

	//TEST
	void MoveForward(float value);
	void MoveSideway(float value);

private :
	int viewportHeight = 720;
	int viewportWidth = 1280;

	std::unique_ptr<SOC_Camera> viewportCamera; //CODE REVIEW : Remive uniquePtr ?
	std::unique_ptr<Transform> viewportTransform; //CODE REVIEW : Remive uniquePtr ?

	DelegateHandle moveForwardCallback;
	DelegateHandle moveBackwardCallback;
	DelegateHandle moveRightCallback;
	DelegateHandle moveLeftCallback;

	//CODE REVIEW : Voir pour ajouter une classe pour gérer les inputs.
	float cameraSpeed = 1.0f;
	float cameraRotationSpeed = 360.0f;
	glm::vec2 lastMousePos;
	glm::vec2 currentMousePos;
	float pitch = 0.0f; //Rotation x
	float yaw = 0.0f; //Rotation y
};
