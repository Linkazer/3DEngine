#pragma once
#include <functional>

#include <glm\glm.hpp>

#include <InputSystem\Common\Data\KeyInput.h>
#include <Engine\Delegate.h>

class WindowProvider;

namespace Inputs
{
	/// <summary>
	/// Manage the communication between the InputSystem and an InputProvider, using a specific API.
	/// </summary>
	class IInputProvider
	{
	public:
		IInputProvider() = default;
		virtual ~IInputProvider() = default;

		virtual bool Initialize(WindowProvider& window
			, std::function<void(const KeyInput&)> callbackPressInput
			, std::function<void(const KeyInput&)> callbackReleaseInput
			, std::function<void(int)> callbackPressMouseButton
			, std::function<void(int)> callbackReleaseMouseButton) = 0;
		virtual void Clean() = 0;

		virtual void ProcessInputs() = 0;

		virtual const glm::vec2& GetMousePosition() const = 0;
		virtual void ShowMouse(bool show) = 0;

	protected:
		bool isMouseShown = true;
	};
}