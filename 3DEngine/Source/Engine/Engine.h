#pragma once

#include <memory>

#include "Rendering\RenderSystem.h"
#include "Engine\InputSystem\InputSystem.h"
#include <Engine\AssetLoader\AssetLoaderSystem.h>

#include "Engine\SceneHolder.h"
#include "Engine\SceneViewport.h"

#include "Engine\Window\WindowProvider.h"

//Tests
class SceneObject;
class SOC_Renderer;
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
	[[nodiscard]] bool Initialize();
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
	/// <summary>
	/// The current Window used by the engine.
	/// </summary>
	std::unique_ptr<WindowProvider> window;
	std::unique_ptr<WindowProvider> windowTest;

	float deltaTime = 0.0f; //CODE REVIEW : Mettre dans une classe Time

	/// <summary>
	/// Pointer to the Rendering Manager.
	/// </summary>
	std::unique_ptr<RenderSystem> renderSystem;
	std::unique_ptr<InputSystem> inputSystem;
	std::unique_ptr<AssetLoaderSystem> assetLoaderSystem;

	/// <summary>
	/// Pointer to the current loaded scene.
	/// </summary>
	std::unique_ptr<SceneHolder> currentScene;

	std::unique_ptr<SceneViewport> currentViewport; //CODE REVIEW : Voir où on pourrait gérer les fenêtres du moteur, et récupérer les viewports de là.

	//CODE REVIEW : Tests
	SceneObject* sceneObjectTest;
	SOC_Renderer* renderer;
	MeshRenderer* meshRenderer;
	MeshModel* mesh;
};

const Engine& GetEngine();