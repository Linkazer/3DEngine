#ifndef RENDERAPI_OPENGL_H
#define RENDERAPI_OPENGL_H

#include "Rendering\RenderAPI.h"

#include <vector>

#pragma once
class GLFWwindow;
class SOC_Renderer;
class MeshModel;
class OpenGL_SOC_Renderer;

class RenderAPI_OpenGL : public RenderAPI
{
public :
	RenderAPI_OpenGL();
	~RenderAPI_OpenGL() override;

	bool Initialize() override;
	void Clean() override;

	void Render(GLFWwindow& window) override;

	std::shared_ptr<SOC_Renderer> CreateRenderer() override;
	std::shared_ptr<MeshModel> CreateMeshModel() override;

	void AddRendererToRender(const SOC_Renderer& rendererToAdd) override;
	void RemoveRendererToRender(const SOC_Renderer& rendererToRemove) override;

private :
	std::vector<const OpenGL_SOC_Renderer*> renderersToRender;
};

#endif // !RENDERAPI_OPENGL_H
