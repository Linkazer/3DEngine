#ifndef RENDERAPI_H
#define RENDERAPI_H


#pragma once
class GLFWwindow;

class RenderAPI
{
public :
	RenderAPI();
	virtual ~RenderAPI();

	virtual bool Initialize() = 0;
	virtual void Clean() = 0;

	virtual void Render(GLFWwindow& window) = 0;
};

#endif // !RENDERAPI_H
