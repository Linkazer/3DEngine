#include "WindowProvider.h"

#include <Windows.h>

static WindowProvider* windowInstance;

WindowProvider& WindowProvider::GetInstance()
{
    assert(windowInstance && "Window not initialized!");
    return *windowInstance;
}

WindowProvider::WindowProvider()
{
    windowInstance = this;
}

void* WindowProvider::GetProcAdress(const char* name)
{
#ifdef _WIN32
    void* proc = (void*)wglGetProcAddress(name);

    if (proc == nullptr ||
        proc == (void*)0x1 ||
        proc == (void*)0x2 ||
        proc == (void*)0x3 ||
        proc == (void*)-1)
    {
        static HMODULE module = LoadLibraryA("opengl32.dll");
        proc = (void*)GetProcAddress(module, name);
    }

    return proc;
#else
    return nullptr;
#endif
}

