#ifndef RE_OPENGL_H
#define RE_OPENGL_H

#include <vector>

#include "Rendering\RenderEngine.h"

#pragma once
class SOC_Renderer_OpenGL;
class Shader;

/// <summary>
/// RenderEngine using the OpenGL API.
/// </summary>
class RE_OpenGL : public RenderEngine
{
public :
	RE_OpenGL();
	virtual ~RE_OpenGL();

	bool Initialize() override;
	void Clean() override;

	void Render(GLFWwindow& window) override;

	std::unique_ptr<SOC_Renderer> CreateRenderer() override;

	static SOC_Renderer* CreateRendererStatic();

	void AddRendererToRender(SOC_Renderer* rendererToAdd) override;
	void RemoveRendererToRender(SOC_Renderer* rendererToRemove) override;

private :
	/// <summary>
	/// A vector of all Renderers to render in a loop.
	/// </summary>
	std::vector<SOC_Renderer_OpenGL*> renderersToRender;

	//CODE REVIEW : Tests Shaders
	std::unique_ptr<Shader> testShader;
};

#endif // !RE_OPENGL_H
