#ifndef RENDERINGMANAGER_H
#define RENDERINGMANAGER_H

#include <memory>
#include <vector>

#include "Singleton.h"

#pragma once
class GLFWwindow;
class RenderEngine;
class SOC_Renderer;

class RenderingManager : public Singleton<RenderingManager>
{
public :
	RenderingManager();
	virtual ~RenderingManager();

	bool Initialize();
	void Clean();

	void Render(GLFWwindow& window);

	void AddRendererToRender(SOC_Renderer* rendererToAdd);
	void RemoveRendererToRender(SOC_Renderer* rendererToRemove);

private :
	std::unique_ptr<RenderEngine> renderEngine;

	std::vector<SOC_Renderer*> renderersToRender;
};

#endif // !RENDERINGMANAGER_H
