#ifndef RENDERINGMANAGER_H
#define RENDERINGMANAGER_H

#include <memory>
#include <vector>

#include "Singleton.h"

#pragma once
class GLFWwindow;
class RenderEngine;
class SOC_Renderer;

/// <summary>
/// Handle the common rendering part of the engine. It contains every data about what needs to be rendered, and send it to the RenderEngine.
/// </summary>
class RenderingManager : public Singleton<RenderingManager>
{
public :
	RenderingManager();
	virtual ~RenderingManager();

	/// <summary>
	/// Initialize the Rendering manager.
	/// </summary>
	/// <returns>If the Rendering manager has not been correctly initialized, return FALSE.</returns>
	bool Initialize();
	/// <summary>
	/// Clean what needs to be clean in the Rendering manager before exiting the engine.
	/// </summary>
	void Clean();

	/// <summary>
	/// Handle the render loop of the engine.
	/// </summary>
	/// <param name="window">The window used to render.</param>
	void Render(GLFWwindow& window);

	/// <summary>
	/// Add a Renderer to be rendered in the render loop.
	/// </summary>
	/// <param name="rendererToAdd">The Renderer to add.</param>
	void AddRendererToRender(SOC_Renderer* rendererToAdd);
	/// <summary>
	/// Remove a Renderer from being rendered in the render loop.
	/// </summary>
	/// <param name="rendererToRemove">The Renderer to remove.</param>
	void RemoveRendererToRender(SOC_Renderer* rendererToRemove);

private :
	/// <summary>
	/// The Render engine currently used.
	/// </summary>
	std::unique_ptr<RenderEngine> renderEngine;

	/// <summary>
	/// A vector of all Renderers to render in a loop.
	/// </summary>
	std::vector<SOC_Renderer*> renderersToRender;
};

#endif // !RENDERINGMANAGER_H
