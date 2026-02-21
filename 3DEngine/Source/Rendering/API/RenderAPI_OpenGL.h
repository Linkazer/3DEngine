#pragma once

#include "Rendering\RenderAPI.h"

#include <vector>
#include <memory>

class GLFWwindow;
class SceneViewport;
class SOC_Renderer;
class MeshModel;
class OpenGL_SOC_Renderer;
class Shader;

class RenderAPI_OpenGL : public RenderAPI
{
public :
	RenderAPI_OpenGL();
	~RenderAPI_OpenGL() override;

	bool Initialize() override;
	void Clean() override;

	void Render(GLFWwindow& window, SceneViewport& viewportToRender) override;

	std::unique_ptr<SOC_Renderer> CreateRenderer() override;
	std::shared_ptr<MeshModel> CreateMeshModel() override;

	void AddRendererToRender(SOC_Renderer& rendererToAdd) override;
	void RemoveRendererToRender(SOC_Renderer& rendererToRemove) override;

private :
	std::vector<OpenGL_SOC_Renderer*> renderersToRender;

	//Test
	std::unique_ptr<Shader> testShader;
};
