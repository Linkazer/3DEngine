#include "RE_OpenGL.h"

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include <iostream>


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

	return true;
}

void RE_OpenGL::Clean()
{
}

void RE_OpenGL::Render(GLFWwindow& window)
{
	glClearColor(0.95f, 0.05f, 0.05f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glfwSwapBuffers(&window);
}
