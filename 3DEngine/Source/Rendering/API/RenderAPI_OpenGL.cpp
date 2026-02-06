#include "RenderAPI_OpenGL.h"

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include <iostream>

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

	return true;
}

void RenderAPI_OpenGL::Clean()
{
}

void RenderAPI_OpenGL::Render(GLFWwindow& window)
{
	glClearColor(0.95f, 0.05f, 0.05f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glfwSwapBuffers(&window);
}
