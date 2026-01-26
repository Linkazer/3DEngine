#ifndef RENDERENGINE_H
#define RENDERENGINE_H

#pragma once
class GLFWwindow;

class RenderEngine
{
public :
	RenderEngine();
	virtual ~RenderEngine();

	virtual bool Initialize() = 0;
	virtual void Clean() = 0;

	virtual void Render(GLFWwindow& window) = 0;
};

#endif // !RENDERENGINE_H
