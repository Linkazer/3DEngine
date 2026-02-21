#include "RenderSystem.h"

#include <memory>
#include <cassert>

#include "Rendering\API\RenderAPI_OpenGL.h"
#include "Engine\SceneObjects\Components\SOC_Renderer.h"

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

void RenderSystem::Render(GLFWwindow& window, SceneViewport& viewportToRender)
{
	renderAPI->Render(window, viewportToRender);
}

std::unique_ptr<SOC_Renderer> RenderSystem::CreateRenderer()
{
	return renderAPI->CreateRenderer();
}

std::shared_ptr<MeshModel> RenderSystem::CreateMeshModel()
{
	return renderAPI->CreateMeshModel();
}

void RenderSystem::AddRendererToRender(SOC_Renderer& rendererToAdd)
{
	renderAPI->AddRendererToRender(rendererToAdd);
}

void RenderSystem::RemoveRendererToRender(SOC_Renderer& rendererToRemove)
{
	renderAPI->RemoveRendererToRender(rendererToRemove);
}
