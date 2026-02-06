#ifndef RENDERAPI_OPENGL_H
#define RENDERAPI_OPENGL_H

#include "Rendering\RenderAPI.h"

#pragma once
class GLFWwindow;

class RenderAPI_OpenGL : public RenderAPI
{
public :
	RenderAPI_OpenGL();
	~RenderAPI_OpenGL() override;

	bool Initialize() override;
	void Clean() override;

	void Render(GLFWwindow& window) override;
};

#endif // !RENDERAPI_OPENGL_H
