#include "RenderSystem.h"

#include <memory>
#include <cassert>

#include <Rendering\OpenGL\OpenGLRenderProvider.h>

RenderSystem::RenderSystem()
	: renderAPI(std::make_unique<OpenGLRenderProvider>())
{
}

bool RenderSystem::Initialize()
{
	//CODE REVIEW : Mettre le choix de l'API, sauvegardé dans un fichier ou quoi
	renderAPI = std::make_unique<OpenGLRenderProvider>();

	return renderAPI->Initialize();
}

void RenderSystem::Clean()
{
	if (renderAPI != nullptr)
	{
		renderAPI->Clean();
	}
}

void RenderSystem::Render(WindowProvider& window, SceneViewport& viewportToRender)
{
	renderAPI->Render(window, viewportToRender);
}

std::unique_ptr<MeshRenderer> RenderSystem::CreateRenderer(Transform& linkedTransform)
{
	return renderAPI->CreateRenderer(linkedTransform);
}
