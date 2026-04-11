#include "Engine.h"

#include <iostream>
#include <cassert>

//TESTS
#include <Engine\Scene\SceneObjects\SceneObject.h>
#include <Engine\Scene\SceneObjects\Components\SceneObjectComponent.h>
#include <Engine\Scene\SceneObjects\Components\SOC_Renderer.h>
#include <Engine\Scene\SceneObjects\Components\SOC_LightEmitter.h>
#include <Engine\Scene\SceneObjects\Transform.h>
#include <UserInterface\Common\UIW_SceneHierarchy.h>

#include <Engine\Window\GLFW\GLFWWindowProvider.h>

using namespace Inputs;

Engine::Engine()
    : renderSystem(RenderSystem())
    , inputSystem(InputSystem())
    , assetLoaderSystem(AssetLoaderSystem())
    , window(std::make_unique<GLFWWindowProvider>())
    , userInterfaceSystem(UserInterfaceSystem())
    , currentScene(SceneHolder())
    , currentViewport(SceneViewport())
    , isRunning(true)
{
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

    userInterfaceSystem.Initialize(*window, *this);

    currentViewport.Initialize(*window);

    // --- TESTS
    //Teapot Renderer
    SceneObject& sceneObjectTeapot = currentScene.CreateObjectInScene();
    sceneObjectTeapot.SetName("Teapot Renderer");
    
    auto rnd1 = renderSystem.CreateRenderer(sceneObjectTeapot.GetTransform());
    SOC_Renderer& TeapotRenderer = sceneObjectTeapot.AddComponentOfType<SOC_Renderer>(std::move(rnd1));
    TeapotRenderer.SetModel("Ressources/Assets/utah_teapot.obj");

    sceneObjectTeapot.GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, 0.0f));

    //Tower Renderer
    SceneObject& sceneObjectTower = currentScene.CreateObjectInScene();
    sceneObjectTower.SetName("Tower Renderer");

    auto rnd2 = renderSystem.CreateRenderer(sceneObjectTower.GetTransform());
    SOC_Renderer& towerRenderer = sceneObjectTower.AddComponentOfType<SOC_Renderer>(std::move(rnd2));
    towerRenderer.SetModel("Ressources/Assets/Tower/SkyTower.obj");

    sceneObjectTower.GetTransform().SetPosition(glm::vec3(5.0f, 0.0f, 0.0f));

    //Backpack Renderer
    SceneObject& sceneObjectBackpack = currentScene.CreateObjectInScene();
    sceneObjectBackpack.SetName("Backapck Renderer");

    auto rnd3 = renderSystem.CreateRenderer(sceneObjectBackpack.GetTransform());
    SOC_Renderer& backpackRenderer = sceneObjectBackpack.AddComponentOfType<SOC_Renderer>(std::move(rnd3));
    backpackRenderer.SetModel("Ressources/Assets/backpack.obj");

    sceneObjectBackpack.GetTransform().SetPosition(glm::vec3(-5.0f, 0.0f, 0.0f));

    //Lights
    // Directional
    SceneObject& sceneObjectLightTest = currentScene.CreateObjectInScene();
    sceneObjectLightTest.SetName("Directional Light");

    SOC_LightEmitter& lightEmitter = sceneObjectLightTest.AddComponentOfType<SOC_LightEmitter>();
    lightEmitter.SetColor(glm::vec3(1.0f, 1.0f, 1.0f));

    sceneObjectLightTest.GetTransform().SetEulerAngles(glm::vec3(30.0f, 135.0f, 0.0f));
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

    userInterfaceSystem.Clean();
}

void Engine::Quit()
{
    //Quit Program
}

void Engine::Update(float dt)
{
    deltaTime = dt;

    currentScene.Update();

    currentViewport.Update();
}

void Engine::LateUpdate(float dt)
{
    currentScene.LateUpdate();
    //Late Update Loop
}

void Engine::Render()
{
    userInterfaceSystem.PreRender();

    renderSystem.Render(*window, currentViewport);

    userInterfaceSystem.Render();

    window->SwapBuffers();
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
    return deltaTime;
}

bool Engine::IsRunning() const
{
    return isRunning && window->ShouldWindowClose();
}
