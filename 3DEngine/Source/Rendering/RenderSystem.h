#pragma once

#include <memory>

#include "Rendering\IRenderProvider.h"

class WindowProvider;
class SceneViewport;
class MeshRenderer;
class MeshModel;
class Transform;

/// <summary>
/// Manage the Render part of the Engine.
/// </summary>
class RenderSystem
{
public :
	RenderSystem();
	~RenderSystem() = default;

	// Delete Copy operations, as only one RenderSystem must exist.
	RenderSystem(const RenderSystem&) = delete;
	RenderSystem& operator=(const RenderSystem&) = delete;

	bool Initialize();
	void Clean();

	void Render(WindowProvider& window, SceneViewport& viewportToRender);

	std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform);
	std::shared_ptr<MeshModel> CreateMeshModel(); //CODE REVIEW : A revoir quand on aura les Managers/Loader de mesh.

	inline IRenderProvider& GetAPI() { return *renderAPI; }

private :
	std::unique_ptr<IRenderProvider> renderAPI;
};

/// <summary>
/// Get the active RenderSystem.
/// </summary>
RenderSystem& GetRenderSystem();