#pragma once

#include <memory>

class GLFWwindow;
class SceneViewport;
class SOC_Renderer;
class MeshModel;

class RenderAPI
{
public :
	RenderAPI();
	virtual ~RenderAPI() = default;

	virtual bool Initialize() = 0;
	virtual void Clean() = 0;

	virtual void Render(GLFWwindow& window, SceneViewport& viewportToRender) = 0;

	virtual std::unique_ptr<SOC_Renderer> CreateRenderer() = 0;
	virtual std::shared_ptr<MeshModel> CreateMeshModel() = 0;

	virtual void AddRendererToRender(SOC_Renderer& rendererToAdd) = 0;
	virtual void RemoveRendererToRender(SOC_Renderer& rendererToRemove) = 0;
};
