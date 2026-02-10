#include "Singleton.h"

#include <map>
#include <vector>
#include <functional>
#include <memory>

#pragma once
class KeyAction;
class GLFWwindow;
template<typename ReturnType, typename... Args>
class Delegate;
class Handle;

class InputSystem : public Singleton<InputSystem>
{
public :
	InputSystem();
	~InputSystem() = default;

	bool Initialize(GLFWwindow* window);
	void Clean();

	void InputEvents();

	bool GetKey(int keyID);

	static void AddKeyActionCallback(int keyID, int modID, int actionID, std::function<void()> callback);
	static void RemoveKeyActionCallback(int keyID, int modID, int actionID, const Handle& callbackHandle);

private :
	std::map<KeyAction, std::unique_ptr<Delegate<void>>> keyActionEvents;

	static void ProcessKeyInput(GLFWwindow* window, int key, int scancode, int action, int mods);
};

