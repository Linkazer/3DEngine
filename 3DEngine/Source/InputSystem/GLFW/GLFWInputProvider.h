#pragma once

#include <glm\glm.hpp>

#include <InputSystem\Common\IInputProvider.h>
#include <InputSystem\Common\Data\Key.h>
#include <InputSystem\Common\Data\KeyInput.h>

#include <Engine\Delegate.h>

class WindowProvider;
class GLFWWindowProvider;
class GLFWwindow;

namespace Inputs
{
	/// <summary>
	/// InputProvider using the GLFW API. Manage all operations specifics to GLFW.
	/// </summary>
	class GLFWInputProvider : public IInputProvider
	{
	public:
		GLFWInputProvider() = default;
		virtual ~GLFWInputProvider() override = default;

		bool Initialize(WindowProvider& nWindow
			, std::function<void(const KeyInput&)> callbackPressInput
			, std::function<void(const KeyInput&)> callbackReleaseInput
			, std::function<void(int)> callbackPressMouseButton
			, std::function<void(int)> callbackReleaseMouseButton) override;
		void Clean() override;

		void ProcessInputs() override;

		const glm::vec2& GetMousePosition() const override;
		void ShowMouse(bool show) override;

	private:
		Delegate<const KeyInput&> pressInputDelegate;
		Delegate<const KeyInput&> releaseInputDelegate;
		DelegateHandle pressInputDelegateHandle;
		DelegateHandle releaseInputDelegateHandle;

		Delegate<int> pressMouseButtonDelegate;
		Delegate<int> releaseMouseButtonDelegate;
		DelegateHandle pressMouseButtonDelegateHandle;
		DelegateHandle releaseMouseButtonDelegateHandle;

		glm::vec2 mousePosition{ 0.0f, 0.0f };

		GLFWWindowProvider* window; //CODE REVIEW : A revoir (Pointeur direct vers Window)

		void ProcessKeyInput(int key, int scancode, int action, int mods);
		void ProcessMouseButton(int button, int action, int mods);
		void UpdateMousePosition(double newMousePosX, double newMousePosY);

		KeyInput GetKeyInput(int key, int mods);

		Key GlfwKeyToInputKey(int glfwKey);
		Modifier GlfwModsToInputModifier(int mods);

		static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
		static void CursorPosCallback(GLFWwindow* window, double newMousePosX, double newMousePosY);
	};
}
