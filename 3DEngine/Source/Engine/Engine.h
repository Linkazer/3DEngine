#ifndef ENGINE_H
#define ENGINE_H

#include <memory>

#include "Singleton.h"

#pragma once
class GLFWwindow;
class RenderingManager;
class EngineScene;

class Engine : public Singleton<Engine>
{
public :
	Engine();
	virtual ~Engine();

	bool Initialize();
	void Clean();
	void Quit();

	void InputEvents();

	void Update(float deltaTime);
	void LateUpdate(float deltaTime);

	void Render();

	bool IsRunning();

private :
	GLFWwindow* window;
	std::unique_ptr<RenderingManager> renderingManager;

	std::unique_ptr<EngineScene> currentScene;
};

#endif // !ENGINE_H