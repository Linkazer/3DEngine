#include "GLFWWindowProvider.h"

const int START_HEIGHT = 720;
const int START_WIDTH = 1280;

GLFWWindowProvider::GLFWWindowProvider()
    : WindowProvider()
    , window(nullptr)
{
    resolution = { START_WIDTH, START_HEIGHT };
}

bool GLFWWindowProvider::Initialize()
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
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(0); // Disable Vsyncs for FPS tests.
    glfwSetFramebufferSizeCallback(window, UpdateWindowSize);

    return true;
}

void GLFWWindowProvider::Close()
{
    glfwSetWindowShouldClose(window, true);
}

bool GLFWWindowProvider::ShouldWindowClose()
{
    return !glfwWindowShouldClose(window);
}

void GLFWWindowProvider::SwapBuffers()
{
    glfwSwapBuffers(window);
}

void GLFWWindowProvider::SetResolution(const glm::ivec2& nResolution)
{
    resolution = nResolution;
    onChangeWindowSize.Invoke(resolution);
}

glm::ivec2 GLFWWindowProvider::GetResolution()
{
    return resolution;
}

void GLFWWindowProvider::UpdateWindowSize(GLFWwindow* nWindow, int nWidth, int nHeight)
{
    GetWindowInstance().SetResolution(glm::ivec2(nWidth, nHeight));
}
