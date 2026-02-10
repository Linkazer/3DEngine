#include "Engine.h"

#include <iostream>
#include <GLFW\glfw3.h>

#include "Rendering\RenderSystem.h"
#include "Engine\InputSystem\InputSystem.h"

#include "Engine\SceneHolder.h"
#include "Engine\SceneViewport.h"

//Tests
#include "Engine\SceneObjects\SceneObject.h"
#include "Engine\SceneObjects\Components\SOC_Renderer.h"
#include "Rendering\Mesh\MeshModel.h"
#include "Engine\SceneObjects\Transform.h"

const int START_HEIGHT = 720;
const int START_WIDTH = 1280;

void TESTInput()
{
    std::cout << "Input has been done" << std::endl;
}

void UpdateEngineWindowSize(GLFWwindow* window, int width, int height);

Engine::Engine()
{
    renderSystem = std::make_unique<RenderSystem>();
    inputSystem = std::make_unique<InputSystem>();

    currentScene = std::make_unique<SceneHolder>();
    currentViewport = std::make_unique<SceneViewport>();
}

Engine::~Engine()
{
    
}

bool Engine::Initialize()
{
    if (instance != this)
    {
        return false;
    }

    glfwInit(); //Initialise GLFW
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

    currentViewport->Initialize(START_WIDTH, START_HEIGHT);

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0); // Disable Vsyncs for FPS tests.
    glfwSetFramebufferSizeCallback(window, UpdateEngineWindowSize);

    //Init Renderer used

    //Init other Managers
    // - Note : Vérifier qu'ils soient bien initalisé eux aussi. Si non, on renvoie une erreur et on initialise pas le moteur

    if (!renderSystem->Initialize())
    {
        return false;
    }

    if (!inputSystem->Initialize(window))
    {
        return false;
    }

    //TESTS
    renderer = renderSystem->CreateRenderer();
    mesh = renderSystem->CreateMeshModel();
    sceneObjectTest = std::make_shared<SceneObject>();

    mesh->LoadMesh();
    renderer->SetModel(*mesh);

    sceneObjectTest->AddComponent(*renderer);
    sceneObjectTest->GetTransform().SetPosition(glm::vec3(0.0f, 0.0f, -10.0f));

    currentScene->AddObjectInScene(*sceneObjectTest);

    inputSystem->AddKeyActionCallback(GLFW_KEY_Z, 0, GLFW_PRESS, TESTInput);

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

void Engine::Update(float deltaTime)
{
    //Update Loop
    sceneObjectTest->GetTransform().Rotate(glm::vec3(0.0f, 0.1f, 0.0f) * deltaTime);
}

void Engine::LateUpdate(float deltaTime)
{
    //Late Update Loop
}

void Engine::Render()
{
    renderSystem->Render(*window, *currentViewport);
}

void UpdateEngineWindowSize(GLFWwindow* window, int width, int height)
{
    Engine::GetInstance()->UpdateWindowSize(window, width, height);
}


void Engine::UpdateWindowSize(GLFWwindow* window, int width, int height)
{
    currentViewport->ChangeSize(width, height);
}


void Engine::InputEvents()
{
    //Input handling

    //Temp - Quit input
    glfwPollEvents();

    //REVIEW : See where we could put the Quit input
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
    //End Temp - Quit input
}

bool Engine::IsRunning()
{
    return !glfwWindowShouldClose(window);
}
