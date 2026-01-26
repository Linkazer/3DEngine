#ifndef RENDERINGMANAGER_H
#define RENDERINGMANAGER_H

#include <memory>

#include "Singleton.h"

#pragma once
class GLFWwindow;
class RenderEngine;

class RenderingManager : public Singleton<RenderingManager>
{
public :
	RenderingManager();
	virtual ~RenderingManager();

	bool Initialize();
	void Clean();

	void Render(GLFWwindow& window);

private :
	std::unique_ptr<RenderEngine> renderEngine;
};

#endif // !RENDERINGMANAGER_H
