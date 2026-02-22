#pragma once

#include <GLFW\glfw3.h>

#include "Engine\Window\Window.h"

class WindowGlfw : public Window
{
public :
	WindowGlfw();
	~WindowGlfw() override = default;

	bool Initialize() override;

	void Close() override;

	void SwapBuffers() override;

	void SetResolution(const glm::ivec2& nResolution) override;
	glm::ivec2 GetResolution() override;

	GLFWwindow* GetWindow() const { return window; }

private :
	GLFWwindow* window;

	glm::ivec2 resolution{ 0, 0 };

	static void UpdateWindowSize(GLFWwindow* nWindow, int nWidth, int nHeight);
};

