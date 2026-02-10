#include "InputSystem.h"

#include <GLFW\glfw3.h>

#include "Engine\Delegate.h"
#include "Engine\InputSystem\KeyAction.h"

InputSystem::InputSystem()
	:Singleton<InputSystem>()
{
	keyActionEvents = std::map<KeyAction, std::unique_ptr<Delegate<void>>>();
}


bool InputSystem::Initialize(GLFWwindow* window)
{
	glfwSetKeyCallback(window, ProcessKeyInput);

	return true;
}

void InputSystem::Clean()
{

}

void InputSystem::InputEvents()
{

}

bool InputSystem::GetKey(int keyID)
{
	return false;
}

void InputSystem::AddKeyActionCallback(int keyID, int modID, int actionID, std::function<void()> callback)
{
	KeyAction keyAction = KeyAction(keyID, modID, actionID);

	if (GetInstance()->keyActionEvents.find(keyAction) == GetInstance()->keyActionEvents.end())
	{
		GetInstance()->keyActionEvents.insert({ keyAction, std::make_unique<Delegate<void>>()});
	}
	
	(*GetInstance()->keyActionEvents[keyAction]) += callback;
}

void InputSystem::RemoveKeyActionCallback(int keyID, int modID, int actionID, const Handle& callbackHandle)
{
	KeyAction keyAction = KeyAction(keyID, modID, actionID);

	if (GetInstance()->keyActionEvents.find(keyAction) != GetInstance()->keyActionEvents.end())
	{
		(*GetInstance()->keyActionEvents[keyAction]) -= callbackHandle;
	}
}

void InputSystem::ProcessKeyInput(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	KeyAction keyAction = KeyAction(key, mods, action);

	std::map<KeyAction, std::unique_ptr<Delegate<void>>>& keyCallbacksMap = InputSystem::GetInstance()->keyActionEvents;

	auto it = keyCallbacksMap.find(keyAction);
	if (it != keyCallbacksMap.end())
	{
		it->second->Invoke();
	}
}