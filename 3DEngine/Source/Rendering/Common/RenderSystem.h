#pragma once

#include <memory>

#include <Singleton.h>

#include <Rendering\OpenGL\Gizmo\Gizmos.h>
#include <Rendering\Common\IRenderProvider.h>

class WindowProvider;
class SceneViewport;
class MeshRenderer;
class MeshModel;
class Transform;

/// <summary>
/// Manage the Render part of the Engine.
/// </summary>
class RenderSystem : public Singleton<RenderSystem>
{
public :
	RenderSystem();
	~RenderSystem() = default;

	bool Initialize();
	void Clean();

	void Render(WindowProvider& window, SceneViewport& viewportToRender);

	std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform);

	inline IRenderProvider& GetAPI() { return *renderAPI; }

private :
	Gizmos gizmoSystem;
	std::unique_ptr<IRenderProvider> renderAPI;
};