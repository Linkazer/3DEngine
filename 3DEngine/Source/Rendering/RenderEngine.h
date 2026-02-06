#ifndef RENDERENGINE_H
#define RENDERENGINE_H

#include <memory>

#pragma once
class GLFWwindow;
class SOC_Renderer;

/// <summary>
/// Base class for the rendering logic of specific API.
/// </summary>
class RenderEngine
{
public :
	RenderEngine();
	virtual ~RenderEngine();

	/// <summary>
	/// Initialize the RenderEngine.
	/// </summary>
	/// <returns>If the RenderEngine has not been correctly initialized, return FALSE.</returns>
	virtual bool Initialize() = 0;
	/// <summary>
	/// Clean what needs to be clean in the RenderEngine before exiting the engine.
	/// </summary>
	virtual void Clean() = 0;

	/// <summary>
	/// Handle the render loop of the engine.
	/// </summary>
	/// <param name="window">The window used to render.</param>
	virtual void Render(GLFWwindow& window) = 0;

	//Methods to get classes based on the API.
	virtual std::unique_ptr<SOC_Renderer> CreateRenderer() = 0;

	/// <summary>
	/// Add a Renderer to be rendered in the render loop.
	/// </summary>
	/// <param name="rendererToAdd">The Renderer to add.</param>
	virtual void AddRendererToRender(SOC_Renderer* rendererToAdd) = 0;
	/// <summary>
	/// Remove a Renderer from being rendered in the render loop.
	/// </summary>
	/// <param name="rendererToRemove">The Renderer to remove.</param>
	virtual void RemoveRendererToRender(SOC_Renderer* rendererToRemove) = 0;
};

#endif // !RENDERENGINE_H
