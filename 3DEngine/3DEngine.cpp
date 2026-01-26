#include <iostream>

#include <glad\glad.h>
#include <GLFW\glfw3.h>

#include "Engine\Engine.h"

int main()
{
    //Create Engine
    std::unique_ptr<Engine> engine = std::make_unique<Engine>();

    //Check for good Initialisation
    if (!engine->Initialize())
    {
        return -1;
    }

    float lastTick = (float)glfwGetTime();
    float currentTick = lastTick;

    //Engine loop
    while (engine->IsRunning())
    {
        engine->InputEvents();
        engine->Update(currentTick);
        engine->LateUpdate(currentTick);
        engine->Render();
    }

    //Quit Engine
    engine->Quit();

    //End
    return 0;
}
