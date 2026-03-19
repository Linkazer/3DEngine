#include "OpenGLRenderProvider.h"

#include <glad\glad.h>

#include <iostream>
#include <cassert>
#include <string>

#include <Rendering\OpenGL\Data\OpenGLMeshModel.h>
#include <Rendering\OpenGL\Data\OpenGLMeshData.h>
#include <Rendering\OpenGL\Renderer\OpenGLMeshRenderer.h>

#include <Rendering\Common\Shaders\Shader.h>

#include <Engine\Window\Common\WindowProvider.h>

#include <UserInterface\Viewport\SceneViewport.h>

#include <Engine\Scene\SceneObjects\Transform.h>

bool OpenGLRenderProvider::Initialize()
{
	if (!gladLoadGLLoader((GLADloadproc)WindowProvider::GetProcAdress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	testShader = std::make_unique<Shader>("Ressources/Shaders/BasicShader.vs", "Ressources/Shaders/BasicShader.fs");

	return true;
}

void OpenGLRenderProvider::Clean()
{
}

void OpenGLRenderProvider::Render(const WindowProvider& window, const SceneViewport& viewportToRender)
{
	glEnable(GL_DEPTH_TEST);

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

		//Mesh render
		for (OpenGLMeshData meshData : renderersToRender[i]->GetMeshes())
		{
			OpenGLMaterial& material = *renderersToRender[i]->GetMaterials()[meshData.materialId];

			//Material setup
			glActiveTexture(GL_TEXTURE0);
			testShader->SetInt("material.diffuse[0]", 0);

			glBindTexture(GL_TEXTURE_2D, material.GetTexture().glId);

			glBindVertexArray(meshData.VAO);
			glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(meshData.indices.size()), GL_UNSIGNED_INT, 0);

			glBindVertexArray(0);
			glActiveTexture(GL_TEXTURE0);
		}
	}

	window.SwapBuffers();
}

std::unique_ptr<MeshRenderer> OpenGLRenderProvider::CreateRenderer(Transform& linkedTransform)
{
	return std::make_unique<OpenGLMeshRenderer>(linkedTransform);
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
