#include "Engine.h"

#include <iostream>
#include <cassert>

//TESTS
#include "Engine\SceneObjects\SceneObject.h"
#include "Engine\SceneObjects\Components\SOC_Renderer.h"
#include "Rendering\Mesh\MeshModel.h"
#include "Engine\SceneObjects\Transform.h"
#include "Engine\Window\GLFW\GLFWWindowProvider.h"

using namespace Inputs;

static Engine* engine;

const Engine& GetEngine()
{
    assert(engine && "Engine not initialized!");
    return *engine;
}

Engine::Engine()
    : renderSystem(std::make_unique<RenderSystem>())
    , inputSystem(std::make_unique<InputSystem>())
    , assetLoaderSystem(std::make_unique<AssetLoaderSystem>())
    , currentScene(std::make_unique<SceneHolder>())
    , currentViewport(std::make_unique<SceneViewport>())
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

    if (!renderSystem->Initialize())
    {
        return false;
    }

    if (!inputSystem->Initialize(*window))
    {
        return false;
    }

    currentViewport->Initialize(*window);

    //CODE REVIEW : TESTS
    mesh = renderSystem->CreateMeshModel();

    sceneObjectTest = &currentScene->CreateObjectInScene();
    
    auto rnd = renderSystem->CreateRenderer(sceneObjectTest->GetTransform());
    renderer = &sceneObjectTest->AddComponentOfType<SOC_Renderer>(*sceneObjectTest, std::move(rnd));
    renderer->SetModel(mesh);

    sceneObjectTest->GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, -10.0f));

    isRunning = true;
    return true;
}


void Engine::Clean()
{
    if (renderSystem != nullptr)
    {
        renderSystem->Clean();
    }
}

void Engine::Quit()
{
    //Quit Program
}

void Engine::Update(float dt)
{
    deltaTime = dt;
    //Update Loop
    currentViewport->Update();

    sceneObjectTest->GetTransform().Rotate(glm::vec3(0.0f, 90.0f, 0.0f) * deltaTime);
}

void Engine::LateUpdate(float dt)
{
    //Late Update Loop
}

void Engine::Render()
{
    renderSystem->Render(*window, *currentViewport);
}

void Engine::ProcessInputs()
{
    //Input handling
    inputSystem->ProcessInputs();

    //REVIEW : See where we could put the Quit input
    if (inputSystem->GetKeyPressed({ Key::Escape, Modifier::None }))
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
