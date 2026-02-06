#include "RenderSystem.h"

#include <memory>

#include "Rendering\RenderAPI.h"
#include "Rendering\API\RenderAPI_OpenGL.h"

RenderSystem::RenderSystem()
{
}

RenderSystem::~RenderSystem()
{
}

bool RenderSystem::Initialize()
{
	//CODE REVIEW : Mettre le choix de l'API, sauvegardé dans un fichier ou quoi
	renderAPI = std::make_unique<RenderAPI_OpenGL>();

	return renderAPI->Initialize();
}

void RenderSystem::Clean()
{
	if (renderAPI != nullptr)
	{
		renderAPI->Clean();
	}
}

void RenderSystem::Render(GLFWwindow& window)
{
	renderAPI->Render(window);
}