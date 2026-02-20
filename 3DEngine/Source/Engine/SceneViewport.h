#ifndef SCENEVIEWPORT_H
#define SCENEVIEWPORT_H

#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"

#pragma once
class SOC_Camera;
class Transform;
class Handle;

class SceneViewport
{
public :
	SceneViewport();
	virtual ~SceneViewport();

	void Initialize(int width, int height);
	void Clean();

	void Update();

	void Render();

	void ChangeSize(int nWidth, int nHeight);

	SOC_Camera& GetCamera() { return *viewportCamera; }

	//TEST
	void MoveForward(float value);
	void MoveSideway(float value);

private :
	int viewportHeight = 720;
	int viewportWidth = 1280;

	std::unique_ptr<SOC_Camera> viewportCamera;
	std::unique_ptr<Transform> viewportTransform;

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

	//Voir comment on gère les inputs (si on fait une classe commune d'input et qu'il faut sélectionner le viewport, ou si on active les inputs de la fenetre quand on la sélectionne)
};

#endif // !SCENEVIEWPORT_H
