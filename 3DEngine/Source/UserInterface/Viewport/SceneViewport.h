#pragma once

#include <memory>

#include <glm\glm.hpp>

#include <Engine\Scene\SceneObjects\Transform.h>
#include <Rendering\Common\Camera\Camera.h>
#include <UserInterface\Viewport\ViewportInputs.h>

#include <Engine\Delegate.h>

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

	inline const Transform& GetTransform() const { return transform; }

private :
	glm::ivec2 resolution{ 1280, 720 };

	WindowProvider* windowUsed = nullptr;
	Camera camera;
	Transform transform;
	ViewportInputs inputHandler;

	DelegateHandle changeWindowSizeCallback;
};
