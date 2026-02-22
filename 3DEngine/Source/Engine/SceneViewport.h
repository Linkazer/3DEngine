#pragma once

#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"
#include "Engine\SceneObjects\Transform.h"
#include "Engine\Camera\Camera.h"
#include "Engine\Viewport\ViewportInputs.h"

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

private :
	glm::ivec2 resolution{ 720, 1280 };

	Window* windowUsed = nullptr;
	Camera viewportCamera;
	Transform viewportTransform;
	ViewportInputs inputHandler;

	DelegateHandle changeWindowSizeCallback;
};
