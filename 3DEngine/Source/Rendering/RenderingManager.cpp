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
	for (SOC_Renderer* rnd : renderersToRender)
	{
		rnd->GetRenderData();
	}
	renderEngine->Render(window);
}

void RenderingManager::AddRendererToRender(SOC_Renderer* rendererToAdd)
{
	if (std::find(begin(GetInstance()->renderersToRender), end(GetInstance()->renderersToRender), rendererToAdd) == end(GetInstance()->renderersToRender))
	{
		renderersToRender.push_back(rendererToAdd);
	}
}

void RenderingManager::RemoveRendererToRender(SOC_Renderer* rendererToRemove)
{
	renderersToRender.erase(std::remove_if(renderersToRender.begin(), renderersToRender.end(),
		[rendererToRemove](const SOC_Renderer* rnd)
		{
			return rnd == rendererToRemove;
		}), renderersToRender.end());
}
