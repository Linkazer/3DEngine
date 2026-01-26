#ifndef RE_OPENGL_H
#define RE_OPENGL_H

#include "Rendering\RenderEngine.h"

#pragma once
class RE_OpenGL : public RenderEngine
{
public :
	RE_OpenGL();
	virtual ~RE_OpenGL();

	bool Initialize() override;
	void Clean() override;

	void Render(GLFWwindow& window) override;
};

#endif // !RE_OPENGL_H
