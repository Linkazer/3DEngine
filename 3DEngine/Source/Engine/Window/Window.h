#pragma once
#include <glm\glm.hpp>

#include "Engine\Delegate.h"

class Window
{
public :
	Window();
	virtual ~Window() = default;

	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	virtual bool Initialize() = 0;
	virtual void Close() = 0;

	static void* GetProcAdress(const char* name);
	virtual void SwapBuffers() = 0;

	virtual void SetResolution(const glm::ivec2& nResolution) = 0;

	virtual glm::ivec2 GetResolution() = 0;

	inline Delegate<void, glm::ivec2>& OnChangeWindowSize() { return onChangeWindowSize; }
protected :
	Delegate<void, glm::ivec2> onChangeWindowSize;
};

Window& GetWindowInstance();
