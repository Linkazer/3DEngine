#ifndef RENDERAPI_H
#define RENDERAPI_H

#include <memory>

#pragma once
class GLFWwindow;
class SceneViewport;
class SOC_Renderer;
class MeshModel;

class RenderAPI
{
public :
	RenderAPI();
	virtual ~RenderAPI();

	virtual bool Initialize() = 0;
	virtual void Clean() = 0;

	virtual void Render(GLFWwindow& window, SceneViewport& viewportToRender) = 0;

	virtual std::shared_ptr<SOC_Renderer> CreateRenderer() = 0;
	virtual std::shared_ptr<MeshModel> CreateMeshModel() = 0;

	virtual void AddRendererToRender(const SOC_Renderer& rendererToAdd) = 0;
	virtual void RemoveRendererToRender(const SOC_Renderer& rendererToRemove) = 0;
};

#endif // !RENDERAPI_H
