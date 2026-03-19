#pragma once

#include <memory>

#include <Rendering\Common\RenderSystem.h>
#include <InputSystem\Common\InputSystem.h>
#include <Engine\AssetManagement\AssetLoader\Common\AssetLoaderSystem.h>

#include <Engine\Scene\SceneHolder.h>
#include <UserInterface\Viewport\SceneViewport.h>

#include <Engine\Window\Common\WindowProvider.h>

//Tests
class SceneObject;
class SOC_Renderer;
class SOC_LightEmitter;
class MeshRenderer;
class MeshModel;

using namespace Inputs;

/// <summary>
/// Contains all the main logic of the Engine, like initialisation, update loop, ...
/// </summary>
class Engine
{
public :
	Engine();
	~Engine() = default;

	Engine(const Engine&) = delete;
	Engine& operator=(const Engine&) = delete;

	/// <summary>
	/// Initialize the Engine.
	/// </summary>
	/// <returns>If the Engine has not been correctly initialized, return FALSE.</returns>
	bool Initialize();
	/// <summary>
	/// Clean what needs to be clean in the Engine before exiting the engine.
	/// </summary>
	void Clean(); //CODE REVIEW : Mettre dans le Quit/Shutdown ?
	/// <summary>
	/// Quit the Engine.
	/// </summary>
	void Quit();

	/// <summary>
	/// Handle the Input Events loop.
	/// </summary>
	void ProcessInputs();

	/// <summary>
	/// Handle the Update loop.
	/// </summary>
	/// <param name="deltaTime">The time between the current Update and the last one.</param>
	void Update(float dt);
	/// <summary>
	/// Called once the Update loop is finished.
	/// </summary>
	/// <param name="deltaTime">The time between the current Update and the last one.</param>
	void LateUpdate(float dt);

	/// <summary>
	/// Handle the Render loop.
	/// </summary>
	void Render();

	static float DeltaTime(); //CODE REVIEW : Mettre dans une classe Time

	/// <summary>
	/// Check if the Engine is running.
	/// </summary>
	/// <returns>TRUE if the Engine is running. Otherwise, FALSE.</returns>
	bool IsRunning() const;

private :
	bool isRunning = true;
	std::unique_ptr<WindowProvider> window;

	float deltaTime = 0.0f; //CODE REVIEW : Mettre dans une classe Time

	RenderSystem renderSystem;
	InputSystem inputSystem;
	AssetLoaderSystem assetLoaderSystem;

	SceneHolder currentScene;

	SceneViewport currentViewport; //CODE REVIEW : Voir où on pourrait gérer les fenêtres du moteur, et récupérer les viewports de là.

	//CODE REVIEW : Tests
	SceneObject* sceneObjectTest;
	SceneObject* sceneObjectLightTest;
	SOC_Renderer* renderer;
	SOC_LightEmitter* lightEmitter;
	MeshRenderer* meshRenderer;
};

const Engine& GetEngine();