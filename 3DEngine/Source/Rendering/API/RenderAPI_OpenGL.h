#ifndef RENDERAPI_OPENGL_H
#define RENDERAPI_OPENGL_H

#include "Rendering\RenderAPI.h"

#include <vector>
#include <memory>

#pragma once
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

	std::shared_ptr<SOC_Renderer> CreateRenderer() override;
	std::shared_ptr<MeshModel> CreateMeshModel() override;

	void AddRendererToRender(const SOC_Renderer& rendererToAdd) override;
	void RemoveRendererToRender(const SOC_Renderer& rendererToRemove) override;

private :
	std::vector<const OpenGL_SOC_Renderer*> renderersToRender;

	//Test
	std::unique_ptr<Shader> testShader;
};

#endif // !RENDERAPI_OPENGL_H
