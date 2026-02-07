#include "RenderAPI_OpenGL.h"

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include <iostream>
#include <cassert>

#include "Rendering\API\OpenGL\OpenGL_SOC_Renderer.h"
#include "Rendering\API\OpenGL\OpenGL_MeshModel.h"
#include "Rendering\Shaders\Shader.h"

#include "Engine\SceneViewport.h"
#include "Engine\SceneObjects\Components\SOC_Camera.h"
#include "Engine\SceneObjects\SceneObject.h"
#include "Engine\SceneObjects\Transform.h"

RenderAPI_OpenGL::RenderAPI_OpenGL()
{
}

RenderAPI_OpenGL::~RenderAPI_OpenGL()
{
}

bool RenderAPI_OpenGL::Initialize()
{
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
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

void RenderAPI_OpenGL::Render(GLFWwindow& window, SceneViewport& viewportToRender)
{
	//------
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
		glm::mat4 modelMatrix = renderersToRender[i]->GetParentObject()->GetTransform().GetModelMatrix();
		testShader->SetMat4("model", modelMatrix);

		glBindVertexArray(renderersToRender[i]->GetVAO());
		glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(renderersToRender[i]->GetIndices().size()), GL_UNSIGNED_INT, 0);
	}
	glBindVertexArray(0);

	glfwSwapBuffers(&window);
}

void RenderAPI_OpenGL::AddRendererToRender(const SOC_Renderer& rendererToAdd)
{
	//CODE REVIEW : Voir si on a moyen d'améliorer sans passer par un cast ou quoi.
	const OpenGL_SOC_Renderer* glRenderer = dynamic_cast<const OpenGL_SOC_Renderer*>(&rendererToAdd);
	assert(glRenderer && "Renderer of wrong type sent to the OpenGL Render Engine.");

	if (std::find(begin(renderersToRender), end(renderersToRender), glRenderer) == end(renderersToRender))
	{
		renderersToRender.push_back(glRenderer);
	}
}

void RenderAPI_OpenGL::RemoveRendererToRender(const SOC_Renderer& rendererToRemove)
{
	//CODE REVIEW : Voir si on a moyen d'améliorer sans passer par un cast ou quoi.
	const OpenGL_SOC_Renderer* glRenderer = dynamic_cast<const OpenGL_SOC_Renderer*>(&rendererToRemove);
	assert(glRenderer && "Renderer of wrong type sent to the OpenGL Render Engine.");

	renderersToRender.erase(
		std::remove(renderersToRender.begin(), renderersToRender.end(), glRenderer),
		renderersToRender.end()
	);
}

std::shared_ptr<MeshModel> RenderAPI_OpenGL::CreateMeshModel()
{
	return std::make_shared<OpenGL_MeshModel>();
}

std::shared_ptr<SOC_Renderer> RenderAPI_OpenGL::CreateRenderer()
{
	return std::make_shared<OpenGL_SOC_Renderer>();
}
