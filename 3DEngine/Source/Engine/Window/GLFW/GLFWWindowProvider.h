#pragma once

#include <GLFW\glfw3.h>

#include <Engine\Window\Common\WindowProvider.h>

/// <summary>
/// WindowProvider using the GLFW API. Manage all operations specifics to GLFW.
/// </summary>
class GLFWWindowProvider : public WindowProvider
{
public :
	GLFWWindowProvider();
	~GLFWWindowProvider() override = default;

	bool Initialize() override;

	void Close() override;

	bool ShouldWindowClose() override;

	void SwapBuffers() const override;

	void SetResolution(const glm::ivec2& nResolution) override;
	glm::ivec2 GetResolution() override;

	GLFWwindow* GetWindow() const { return window; }

private :
	GLFWwindow* window;

	glm::ivec2 resolution{ 0, 0 };

	static void UpdateWindowSize(GLFWwindow* nWindow, int nWidth, int nHeight);
};

