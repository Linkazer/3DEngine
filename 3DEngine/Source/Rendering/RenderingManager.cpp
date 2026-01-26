#include "RenderingManager.h"

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include <iostream>

#include "Rendering\RE_OpenGL.h"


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