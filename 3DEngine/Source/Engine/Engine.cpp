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

static Engine* engine;

Engine& Engine::GetInstance()
{
    assert(engine && "Engine not initialized!");
    return *engine;
}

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

    userInterfaceSystem.Initialize(*window);

    currentViewport.Initialize(*window);

    // --- TESTS
    //Renderer
    SceneObject& sceneObjectTest = currentScene.CreateObjectInScene();
    sceneObjectTest.SetName("Renderer");
    
    auto rnd = renderSystem.CreateRenderer(sceneObjectTest.GetTransform());
    SOC_Renderer& renderer = sceneObjectTest.AddComponentOfType<SOC_Renderer>(std::move(rnd));
    renderer.SetModel("Ressources/Assets/Tower/SkyTower.obj");

    sceneObjectTest.GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, -10.0f));

    //Lights
    // Directional
    SceneObject& sceneObjectLightTest = currentScene.CreateObjectInScene();
    sceneObjectLightTest.SetName("Directional Light");

    SOC_LightEmitter& lightEmitter = sceneObjectLightTest.AddComponentOfType<SOC_LightEmitter>();
    lightEmitter.SetColor(glm::vec3(0.2f, 0.2f, 0.2f));

    sceneObjectLightTest.GetTransform().SetEulerAngles(glm::vec3(30.0f, 180.0f, 0.0f));

    // Point
    SceneObject& pointLightObject = currentScene.CreateObjectInScene();
    pointLightObject.SetName("Point Light");

    SOC_LightEmitter& pointLightEmitter = pointLightObject.AddComponentOfType<SOC_LightEmitter>();
    pointLightEmitter.SetLightType(LightType::Point);
    pointLightEmitter.SetColor(glm::vec3(0.1f, 0.0f, 0.7f));
    pointLightEmitter.SetDistance(0.09f, 0.032f);

    pointLightObject.GetTransform().SetPosition(glm::vec3(0.0f, -2.0f, -13.0f));

    // Spot
    SceneObject& spotLightObject = currentScene.CreateObjectInScene();
    spotLightObject.SetName("Spot Light");

    SOC_LightEmitter& spotLightEmitter = spotLightObject.AddComponentOfType<SOC_LightEmitter>();
    spotLightEmitter.SetLightType(LightType::Spot);
    spotLightEmitter.SetColor(glm::vec3(1.0f, 0.1f, 0.1f));
    spotLightEmitter.SetDistance(0.35f, 0.44f);
    spotLightEmitter.SetSpotAngle(35.0f, 45.0f);

    spotLightObject.GetTransform().SetPosition(glm::vec3(1.0f, 2.0f, -8.0f));
    spotLightObject.GetTransform().SetEulerAngles(glm::vec3(0.0f, 0.0f, 0.0f));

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

    currentViewport.Update();
}

void Engine::LateUpdate(float dt)
{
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
    return Engine::GetInstance().deltaTime;
}

bool Engine::IsRunning() const
{
    return isRunning && window->ShouldWindowClose();
}
