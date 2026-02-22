#include "RenderSystem.h"

#include <memory>
#include <cassert>

#include "Rendering\API\RenderAPI_OpenGL.h"
#include "Rendering\API\OpenGL\OpenGL_MeshModel.h"

static RenderSystem* renderSystem;

RenderSystem& GetRenderSystem()
{
	assert(renderSystem && "Render System not initialized!");
	return *renderSystem;
}

RenderSystem::RenderSystem()
	: renderAPI(std::make_unique<RenderAPI_OpenGL>())
{
	renderSystem = this;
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

void RenderSystem::Render(Window& window, SceneViewport& viewportToRender)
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
