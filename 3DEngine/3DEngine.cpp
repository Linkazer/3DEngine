#include <iostream>

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include "Engine\Engine.h"
#include <chrono>

int main()
{
    //Create Engine
    std::unique_ptr<Engine> engine = std::make_unique<Engine>();

    //Check for good Initialisation
    if (!engine->Initialize())
    {
        return -1;
    }

    float deltaTime = 0.0f;
    std::chrono::steady_clock::time_point currentTime;
    std::chrono::steady_clock::time_point lastTime = std::chrono::high_resolution_clock::now();

    //Engine loop
    while (engine->IsRunning())
    {
        currentTime = std::chrono::high_resolution_clock::now();
        deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        engine->ProcessInputs();
        engine->Update(deltaTime);
        engine->LateUpdate(deltaTime);
        engine->Render();
    }

    //Quit Engine
    engine->Quit();

    //End
    return 0;
}
