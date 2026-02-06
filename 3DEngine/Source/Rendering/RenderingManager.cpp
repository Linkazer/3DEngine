#include "RenderingManager.h"

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include <iostream>

#include "Rendering\RE_OpenGL.h"
#include "Engine\SceneObjects\Components\SOC_Renderer.h"


RenderingManager::RenderingManager()
{
	renderEngine = std::make_unique<RE_OpenGL>();
}

RenderingManager::~RenderingManager()
{

}

bool RenderingManager::Initialize()
{
	return renderEngine->Initialize();
}

void RenderingManager::Clean()
{
	renderEngine->Clean();
}

void RenderingManager::Render(GLFWwindow& window)
{
	renderEngine->Render(window);
}

void RenderingManager::AddRendererToRender(SOC_Renderer* rendererToAdd)
{
	renderEngine->AddRendererToRender(rendererToAdd);
}

void RenderingManager::RemoveRendererToRender(SOC_Renderer* rendererToRemove)
{
	renderEngine->RemoveRendererToRender(rendererToRemove);
}
