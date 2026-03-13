#include "RenderSystem.h"

#include <memory>
#include <cassert>

#include "Rendering\API\OpenGLRenderProvider.h"

// This pointer keep the only existing RenderSystem.
static RenderSystem* renderSystem;

RenderSystem& GetRenderSystem()
{
	// We make sure only one RenderSystem exists.
	assert(renderSystem && "Render System not initialized!");
	return *renderSystem;
}

RenderSystem::RenderSystem()
	: renderAPI(std::make_unique<OpenGLRenderProvider>())
{
	renderSystem = this;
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

std::shared_ptr<MeshModel> RenderSystem::CreateMeshModel()
{
	return renderAPI->CreateMeshModel();
}
