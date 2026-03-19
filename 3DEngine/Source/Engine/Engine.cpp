#include "Engine.h"

#include <iostream>
#include <cassert>

//TESTS
#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Components\SceneObjectComponent.h>
#include <Engine\Scene\SceneObjects\Components\SOC_Renderer.h>
#include <Engine\Scene\SceneObjects\Components\SOC_LightEmitter.h>
#include <Engine\Scene\SceneObjects\Transform.h>

#include <Engine\Window\GLFW\GLFWWindowProvider.h>

using namespace Inputs;

static Engine* engine;

const Engine& GetEngine()
{
    assert(engine && "Engine not initialized!");
    return *engine;
}

Engine::Engine()
    : renderSystem(RenderSystem())
    , inputSystem(InputSystem())
    , assetLoaderSystem(AssetLoaderSystem())
    , currentScene(SceneHolder())
    , currentViewport(SceneViewport())
    , window(std::make_unique<GLFWWindowProvider>())
    , isRunning(true)
{
    engine = this;
}

bool Engine::Initialize()
{
    if (!window->Initialize())
    {
        return false;
    }

    if (!renderSystem.Initialize())
    {
        return false;
    }

    if (!inputSystem.Initialize(*window))
    {
        return false;
    }

    currentViewport.Initialize(*window);

    // --- TESTS
    //Renderer
    sceneObjectTest = &currentScene.CreateObjectInScene();
    
    auto rnd = renderSystem.CreateRenderer(sceneObjectTest->GetTransform());
    renderer = &sceneObjectTest->AddComponentOfType<SOC_Renderer>(*sceneObjectTest, std::move(rnd));
    renderer->SetModel("Ressources/Assets/backpack.obj");

    sceneObjectTest->GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, -10.0f));

    //Light
    sceneObjectLightTest = &currentScene.CreateObjectInScene();

    lightEmitter = &sceneObjectLightTest->AddComponentOfType<SOC_LightEmitter>(*sceneObjectLightTest);

    sceneObjectLightTest->GetTransform().SetEulerAngles(glm::vec3(30.0f, 180.0f, 0.0f));

    // --- TESTS End

    isRunning = true;
    return true;
}


void Engine::Clean()
{
    renderSystem.Clean();
    inputSystem.Clean();
    //assetLoaderSystem.Clean();
    //currentScene.Unload();
}

void Engine::Quit()
{
    //Quit Program
}

void Engine::Update(float dt)
{
    deltaTime = dt;

    currentViewport.Update();
}

void Engine::LateUpdate(float dt)
{
    //Late Update Loop
}

void Engine::Render()
{
    renderSystem.Render(*window, currentViewport);
}

void Engine::ProcessInputs()
{
    inputSystem.ProcessInputs();

    //CODE REVIEW : See where we could put the Quit input
    if (inputSystem.GetKeyPressed({ Key::Escape, Modifier::None }))
    {
        window->Close();
        isRunning = false;
    }
    //End Temp - Quit input
}

float Engine::DeltaTime()
{
    return GetEngine().deltaTime;
}

bool Engine::IsRunning() const
{
    return isRunning && window->ShouldWindowClose();
}
