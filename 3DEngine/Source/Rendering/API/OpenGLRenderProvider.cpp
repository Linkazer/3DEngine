#include "OpenGLRenderProvider.h"

#include <glad\glad.h>

#include <iostream>
#include <cassert>

#include "Rendering\API\OpenGL\OpenGLMeshModel.h"
#include "Rendering\API\OpenGL\Mesh\OpenGLMeshRenderer.h"
#include <Rendering\API\OpenGL\Mesh\OpenGLMeshData.h>
#include "Rendering\Shaders\Shader.h"
#include "Engine\Window\WindowProvider.h"

#include "Engine\SceneViewport.h"
#include "Engine\SceneObjects\Transform.h"

OpenGLRenderProvider::OpenGLRenderProvider()
	: assetManager(OpenGLAssetManager())
{
}

bool OpenGLRenderProvider::Initialize()
{
	if (!gladLoadGLLoader((GLADloadproc)WindowProvider::GetProcAdress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	testShader = std::make_unique<Shader>("Source/Rendering/Shaders/BasicShader.vs", "Source/Rendering/Shaders/BasicShader.fs");

	return true;
}

void OpenGLRenderProvider::Clean()
{
}

void OpenGLRenderProvider::Render(WindowProvider& window, SceneViewport& viewportToRender)
{
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	testShader->Use();
	testShader->SetVec3("color", glm::vec3(1.0f, 1.0f, 1.0f));

	//View matrix (Camera)
	glm::mat4 viewMatrix = viewportToRender.GetCamera().GetViewMatrix();
	testShader->SetMat4("view", viewMatrix);

	//Projection matrix (Camera)
	glm::mat4 projectionMatrix = viewportToRender.GetCamera().GetProjectionMatrix();
	testShader->SetMat4("projection", projectionMatrix);

	for (int i = 0; i < renderersToRender.size(); i++)
	{
		//Model Matrix (Transform)
		glm::mat4 modelMatrix = renderersToRender[i]->GetTransform().GetModelMatrix();
		testShader->SetMat4("model", modelMatrix);

		for (OpenGLMeshData meshData : renderersToRender[i]->GetMeshes())
		{
			glBindVertexArray(meshData.VAO);
			glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(meshData.indices.size()), GL_UNSIGNED_INT, 0);
		}
	}
	glBindVertexArray(0);

	window.SwapBuffers();
}

std::unique_ptr<MeshRenderer> OpenGLRenderProvider::CreateRenderer(Transform& linkedTransform)
{
	return std::make_unique<OpenGLMeshRenderer>(linkedTransform);
}

MeshModel* OpenGLRenderProvider::CreateMeshModel()
{
	return assetManager.GetOrLoad("Ressources/Assets/backpack.obj");
}

void OpenGLRenderProvider::AddApiRendererToRender(OpenGLMeshRenderer& rendererToAdd)
{
	if (std::find(begin(renderersToRender), end(renderersToRender), &rendererToAdd) == end(renderersToRender))
	{
		renderersToRender.push_back(&rendererToAdd);
	}
}

void OpenGLRenderProvider::RemoveApiRendererToRender(OpenGLMeshRenderer& rendererToRemove)
{
	renderersToRender.erase(
		std::remove(renderersToRender.begin(), renderersToRender.end(), &rendererToRemove),
		renderersToRender.end()
	);
}
