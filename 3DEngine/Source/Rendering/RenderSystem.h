#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H

#include "Singleton.h"

#include <memory>

#pragma once
class RenderAPI;
class GLFWwindow;
class SceneViewport;
class SOC_Renderer;
class MeshModel;

class RenderSystem : public Singleton<RenderSystem>
{
public :
	RenderSystem();
	~RenderSystem();

	bool Initialize();
	void Clean();

	void Render(GLFWwindow& window, SceneViewport& viewportToRender);

	std::shared_ptr<SOC_Renderer> CreateRenderer();
	std::shared_ptr<MeshModel> CreateMeshModel();

	void AddRendererToRender(const SOC_Renderer& rendererToAdd);
	void RemoveRendererToRender(const SOC_Renderer& rendererToRemove);

private :
	std::unique_ptr<RenderAPI> renderAPI;
};

#endif // !RENDERSYSTEM_H
