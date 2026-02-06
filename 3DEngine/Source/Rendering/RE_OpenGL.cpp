#include "RE_OpenGL.h"

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include <iostream>
#include <cassert>

#include "Rendering\OpenGL\SOC\SOC_Renderer_OpenGL.h"
#include "Rendering\Shaders\Shader.h"


RE_OpenGL::RE_OpenGL()
{
}

RE_OpenGL::~RE_OpenGL()
{
}

bool RE_OpenGL::Initialize()
{
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	testShader = std::make_unique<Shader>("Source/Rendering/Shaders/BasicShader.vs", "Source/Rendering/Shaders/BasicShader.fs");

	return true;
}

void RE_OpenGL::Clean()
{
}

void RE_OpenGL::Render(GLFWwindow& window)
{
	glClearColor(0.95f, 0.05f, 0.05f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	testShader->Use();
	testShader->SetVec3("color", glm::vec3(1.0f, 1.0f, 1.0f));

	for (unsigned int i = 0; i < renderersToRender.size(); i++)
	{
		glBindVertexArray(renderersToRender[i]->GetRenderBuffer());
		glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(renderersToRender[i]->GetIndices().size()), GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
	}

	glfwSwapBuffers(&window);
}

std::unique_ptr<SOC_Renderer> RE_OpenGL::CreateRenderer()
{
	return std::unique_ptr<SOC_Renderer_OpenGL>();
}

SOC_Renderer* RE_OpenGL::CreateRendererStatic()
{
	return new SOC_Renderer_OpenGL();
}

void RE_OpenGL::AddRendererToRender(SOC_Renderer* rendererToAdd)
{
	SOC_Renderer_OpenGL* glRenderer = dynamic_cast<SOC_Renderer_OpenGL*>(rendererToAdd);
	assert(glRenderer && "Renderer of wrong type sent to the OpenGL Render Engine.");

	if (glRenderer && std::find(begin(renderersToRender), end(renderersToRender), glRenderer) == end(renderersToRender))
	{
		renderersToRender.push_back(glRenderer);
	}
}

void RE_OpenGL::RemoveRendererToRender(SOC_Renderer* rendererToRemove)
{
	renderersToRender.erase(std::remove_if(renderersToRender.begin(), renderersToRender.end(),
		[rendererToRemove](const SOC_Renderer_OpenGL* rnd)
		{
			return rnd == rendererToRemove;
		}), renderersToRender.end());
}
