#include "Engine.h"

#include <iostream>
#include <cassert>
#include <GLFW\glfw3.h>

//TESTS
#include "Engine\SceneObjects\SceneObject.h"
#include "Engine\SceneObjects\Components\SOC_Renderer.h"
#include "Rendering\Mesh\MeshModel.h"
#include "Engine\SceneObjects\Transform.h"

const int START_HEIGHT = 720;
const int START_WIDTH = 1280;

static Engine* engine;

const Engine& GetEngine()
{
    assert(engine && "Engine not initialized!");
    return *engine;
}

void UpdateEngineWindowSize(GLFWwindow* window, int width, int height);

Engine::Engine()
    : renderSystem(std::make_unique<RenderSystem>())
    , inputSystem(std::make_unique<InputSystem>())
    , currentScene(std::make_unique<SceneHolder>())
    , currentViewport(std::make_unique<SceneViewport>())
{
    engine = this;
}

bool Engine::Initialize()
{
    if (!glfwInit()) //Initialise GLFW
    {
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); //Définit la version majeure d’OpenGL à utiliser (4.2)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);  //Définit la version mineure d’OpenGL à utiliser (4.2)
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  //Définit le type de profil à utiliser

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    window = glfwCreateWindow(START_WIDTH, START_HEIGHT, "Test Window", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        Quit();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0); // Disable Vsyncs for FPS tests.
    glfwSetFramebufferSizeCallback(window, UpdateEngineWindowSize);

    if (!renderSystem->Initialize())
    {
        return false;
    }

    if (!inputSystem->Initialize(window))
    {
        return false;
    }

    currentViewport->Initialize(START_WIDTH, START_HEIGHT);

    //CODE REVIEW : TESTS
    mesh = renderSystem->CreateMeshModel();
    mesh->LoadMesh();

    sceneObjectTest = &currentScene->CreateObjectInScene();

    auto rnd = renderSystem->CreateRenderer();
    renderer = &sceneObjectTest->AddComponentOfType<SOC_Renderer>(std::move(rnd));
    renderer->SetModel(*mesh);

    sceneObjectTest->GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, -10.0f));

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

    glfwTerminate();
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

void UpdateEngineWindowSize(GLFWwindow* window, int width, int height)
{
    //GetEngine().UpdateWindowSize(window, width, height);
}


void Engine::UpdateWindowSize(GLFWwindow* window, int width, int height)
{
    currentViewport->ChangeSize(width, height);
}

void Engine::ProcessInputs()
{
    //Input handling
    inputSystem->ProcessInputs();

    //REVIEW : See where we could put the Quit input
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
    //End Temp - Quit input
}

float Engine::DeltaTime()
{
    return GetEngine().deltaTime;
}

bool Engine::IsRunning() const
{
    return !glfwWindowShouldClose(window);
}
