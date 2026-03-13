#pragma once

#include <memory>

#include <glm\glm.hpp>

#include "Engine\Delegate.h"
#include "Engine\SceneObjects\Transform.h"
#include "Engine\Camera\Camera.h"
#include "Engine\Viewport\ViewportInputs.h"

class WindowProvider;

/// <summary>
/// Viewport used to render the loaded scene in the user interface.
/// </summary>
class SceneViewport
{
public :
	SceneViewport();
	~SceneViewport() = default;

	void Initialize(WindowProvider& nWindow);
	void Clean();

	void Update();

	void ChangeSize(glm::ivec2 nResolution);

	const Camera& GetCamera() { return viewportCamera; }

private :
	glm::ivec2 resolution{ 720, 1280 };

	WindowProvider* windowUsed = nullptr;
	Camera viewportCamera;
	Transform viewportTransform;
	ViewportInputs inputHandler;

	DelegateHandle changeWindowSizeCallback;
};
