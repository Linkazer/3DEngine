#include "RenderAPI_OpenGL.h"

#include <glad\glad.h>

#include <iostream>
#include <cassert>

#include "Rendering\API\OpenGL\OpenGL_MeshModel.h"
#include "Rendering\API\OpenGL\Mesh\OpenGLMeshRenderer.h"
#include "Rendering\Shaders\Shader.h"
#include "Engine\Window\Window.h"

#include "Engine\SceneViewport.h"
#include "Engine\SceneObjects\Components\SOC_Camera.h"
#include "Engine\SceneObjects\SceneObject.h"
#include "Engine\SceneObjects\Transform.h"

bool RenderAPI_OpenGL::Initialize()
{
	if (!gladLoadGLLoader((GLADloadproc)Window::GetProcAdress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	testShader = std::make_unique<Shader>("Source/Rendering/Shaders/BasicShader.vs", "Source/Rendering/Shaders/BasicShader.fs");

	return true;
}

void RenderAPI_OpenGL::Clean()
{
}

void RenderAPI_OpenGL::Render(Window& window, SceneViewport& viewportToRender)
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

		glBindVertexArray(renderersToRender[i]->GetVAO());
		glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(renderersToRender[i]->GetIndices().size()), GL_UNSIGNED_INT, 0);
	}
	glBindVertexArray(0);

	window.SwapBuffers();
}

std::unique_ptr<MeshRenderer> RenderAPI_OpenGL::CreateRenderer(Transform& linkedTransform)
{
	return std::make_unique<OpenGLMeshRenderer>(linkedTransform);
}

std::shared_ptr<MeshModel> RenderAPI_OpenGL::CreateMeshModel()
{
	return std::make_shared<OpenGL_MeshModel>();
}

void RenderAPI_OpenGL::AddApiRendererToRender(OpenGLMeshRenderer& rendererToAdd)
{
	if (std::find(begin(renderersToRender), end(renderersToRender), &rendererToAdd) == end(renderersToRender))
	{
		renderersToRender.push_back(&rendererToAdd);
	}
}

void RenderAPI_OpenGL::RemoveApiRendererToRender(OpenGLMeshRenderer& rendererToRemove)
{
	renderersToRender.erase(
		std::remove(renderersToRender.begin(), renderersToRender.end(), &rendererToRemove),
		renderersToRender.end()
	);
}
