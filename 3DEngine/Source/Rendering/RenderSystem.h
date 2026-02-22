#pragma once

#include <memory>

#include "Rendering\RenderAPI.h"

class Window;
class SceneViewport;
class MeshRenderer;
class MeshModel;
class Transform;

class RenderSystem
{
public :
	RenderSystem();
	~RenderSystem() = default;

	RenderSystem(const RenderSystem&) = delete;
	RenderSystem& operator=(const RenderSystem&) = delete;

	bool Initialize();
	void Clean();

	void Render(Window& window, SceneViewport& viewportToRender);

	std::unique_ptr<MeshRenderer> CreateRenderer(Transform& linkedTransform);
	std::shared_ptr<MeshModel> CreateMeshModel(); //CODE REVIEW : A revoir quand on aura les Managers/Loader de mesh.

	inline IRenderAPI& GetAPI() { return *renderAPI; }

private :
	std::unique_ptr<IRenderAPI> renderAPI;
};

RenderSystem& GetRenderSystem();