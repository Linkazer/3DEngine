#pragma once

#include <memory>

#include "Rendering\RenderAPI.h"

class GLFWwindow;
class SceneViewport;
class SOC_Renderer;
class MeshModel;

class RenderSystem
{
public :
	RenderSystem();
	~RenderSystem() = default;

	RenderSystem(const RenderSystem&) = delete;
	RenderSystem& operator=(const RenderSystem&) = delete;

	bool Initialize();
	void Clean();

	void Render(GLFWwindow& window, SceneViewport& viewportToRender);

	std::unique_ptr<SOC_Renderer> CreateRenderer();
	std::shared_ptr<MeshModel> CreateMeshModel(); //CODE REVIEW : A revoir quand on aura les Managers/Loader de mesh.

	void AddRendererToRender(SOC_Renderer& rendererToAdd);
	void RemoveRendererToRender(SOC_Renderer& rendererToRemove);

private :
	std::unique_ptr<RenderAPI> renderAPI;
};

RenderSystem& GetRenderSystem();