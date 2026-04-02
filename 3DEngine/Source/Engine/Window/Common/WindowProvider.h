#pragma once
#include <glm\glm.hpp>

#include <Engine\Delegate.h>

/// <summary>
/// Manage the main window used by the engine to render the user interface and the loaded scene.
/// </summary>
class WindowProvider
{
public :
	WindowProvider();
	virtual ~WindowProvider() = default;

	static WindowProvider& GetInstance();
	WindowProvider(const WindowProvider&) = delete;
	WindowProvider& operator=(const WindowProvider&) = delete;

	virtual bool Initialize() = 0;
	virtual void Close() = 0;

	virtual bool ShouldWindowClose() = 0;

	/// <summary>
	/// Get the Proc Adress for API method like glad loader.
	/// </summary>
	static void* GetProcAdress(const char* name);
	virtual void SwapBuffers() const = 0;

	virtual void SetResolution(const glm::ivec2& nResolution) = 0;

	virtual glm::ivec2 GetResolution() = 0;

	inline Delegate<glm::ivec2>& OnChangeWindowSize() { return onChangeWindowSize; }
protected :
	Delegate<glm::ivec2> onChangeWindowSize;
};
