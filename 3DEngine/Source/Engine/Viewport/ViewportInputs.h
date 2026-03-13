#pragma once
#include <glm\glm.hpp>

#include "Engine\Delegate.h"

class Transform;

/// <summary>
/// Manage a Viewport's inputs to move its Camera.
/// </summary>
class ViewportInputs
{
public :
	ViewportInputs(Transform& nTransform);
	~ViewportInputs() = default;

	void Initialize();
	void Clean();

	void Update();

private :
	void MoveForward(float value);
	void MoveSideway(float value);

	Transform& transform;

	float cameraSpeed = 2.5f;
	glm::vec2 movementDirection;

	float cameraRotationSpeed = 1080.0f;
	glm::vec2 lastMousePos;
	glm::vec2 currentMousePos;
	float pitch = 0.0f; //Rotation x
	float yaw = 0.0f; //Rotation y

	DelegateHandle moveForwardCallback;
	DelegateHandle moveBackwardCallback;
	DelegateHandle moveRightCallback;
	DelegateHandle moveLeftCallback;

	bool displayMouse;
};

