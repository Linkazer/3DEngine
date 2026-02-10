#ifndef SCENEVIEWPORT_H
#define SCENEVIEWPORT_H

#include <memory>

#pragma once
class SOC_Camera;
class Transform;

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
	void MoveToward(float x, float z);
	void MoveForward();
	void MoveBackward();
	void MoveRight();
	void MoveLeft();

private :
	int viewportHeight;
	int viewportWidth;

	std::unique_ptr<SOC_Camera> viewportCamera;
	std::unique_ptr<Transform> viewportTransform;

	//Voir comment on gère les inputs (si on fait une classe commune d'input et qu'il faut sélectionner le viewport, ou si on active les inputs de la fenetre quand on la sélectionne)
};

#endif // !SCENEVIEWPORT_H
