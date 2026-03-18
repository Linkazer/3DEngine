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

	void ChangeSize(const glm::ivec2& nResolution);

	const Camera& GetCamera() const { return camera; }

private :
	glm::ivec2 resolution{ 1280, 720 };

	WindowProvider* windowUsed = nullptr;
	Camera camera;
	Transform transform;
	ViewportInputs inputHandler;

	DelegateHandle changeWindowSizeCallback;
};
