#include "GLFWInputProvider.h"

#include <GLFW\glfw3.h>
#include "Engine\Window\WindowProvider.h"
#include "Engine\Window\GLFW\GLFWWindowProvider.h"

#include <array>

using namespace Inputs;

bool GLFWInputProvider::Initialize(WindowProvider& nWindow
							, std::function<void(const KeyInput&)> callbackPressInput
							, std::function<void(const KeyInput&)> callbackReleaseInput
							, std::function<void(int)> callbackPressMouseButton
							, std::function<void(int)> callbackReleaseMouseButton)
{
    window = dynamic_cast<GLFWWindowProvider*>(&nWindow);

    pressInputDelegate = Delegate<const KeyInput&>();
    pressInputDelegateHandle = pressInputDelegate.AddCallback(callbackPressInput);

    releaseInputDelegate = Delegate<const KeyInput&>();
    releaseInputDelegateHandle = releaseInputDelegate.AddCallback(callbackReleaseInput);

    pressMouseButtonDelegate = Delegate<int>();
    pressMouseButtonDelegateHandle = pressMouseButtonDelegate.AddCallback(callbackPressMouseButton);

    releaseMouseButtonDelegate = Delegate<int>();
    releaseMouseButtonDelegateHandle = releaseMouseButtonDelegate.AddCallback(callbackReleaseMouseButton);

    glfwSetWindowUserPointer(window->GetWindow(), this);
    glfwSetKeyCallback(window->GetWindow(), KeyCallback);
    glfwSetMouseButtonCallback(window->GetWindow(), MouseButtonCallback);

    //Mouse Input
    glfwSetCursorPosCallback(window->GetWindow(), CursorPosCallback);

    return true;
}

void GLFWInputProvider::Clean()
{
    pressInputDelegate.RemoveCallback(pressInputDelegateHandle);
    releaseInputDelegate.RemoveCallback(releaseInputDelegateHandle);

    pressMouseButtonDelegate.RemoveCallback(pressMouseButtonDelegateHandle);
    releaseMouseButtonDelegate.RemoveCallback(releaseMouseButtonDelegateHandle);
}

void GLFWInputProvider::ProcessInputs()
{
    glfwPollEvents();
}

void GLFWInputProvider::ProcessKeyInput(int key, int scancode, int action, int mods)
{
    KeyInput input = GetKeyInput(key, mods);

    switch (action)
    {
    case GLFW_PRESS:
        pressInputDelegate.Invoke(input);
        break;
    case GLFW_RELEASE:
        releaseInputDelegate.Invoke(input);
        break;
    }
}

void GLFWInputProvider::ProcessMouseButton(int button, int action, int mods)
{
    switch (action)
    {
    case GLFW_PRESS:
        pressMouseButtonDelegate.Invoke(button);
        break;
    case GLFW_RELEASE:
        releaseMouseButtonDelegate.Invoke(button);
        break;
    }
}

void GLFWInputProvider::UpdateMousePosition(double newMousePosX, double newMousePosY)
{
    mousePosition.x = newMousePosX;
    mousePosition.y = newMousePosY;
}

KeyInput GLFWInputProvider::GetKeyInput(int key, int mods)
{
    return KeyInput{ GlfwKeyToInputKey(key), GlfwModsToInputModifier(mods) };
}

Key GLFWInputProvider::GlfwKeyToInputKey(int glfwKey)
{
    // Table statique initialisée une seule fois
    static const std::array<Key, GLFW_KEY_LAST + 1> s_GlfwToEngineKey = [] {
        std::array<Key, GLFW_KEY_LAST + 1> table{};
        table.fill(Key::Unknown);

        // Lettres
        table[GLFW_KEY_A] = Key::A;
        table[GLFW_KEY_B] = Key::B;
        table[GLFW_KEY_C] = Key::C;
        table[GLFW_KEY_D] = Key::D;
        table[GLFW_KEY_E] = Key::E;
        table[GLFW_KEY_F] = Key::F;
        table[GLFW_KEY_G] = Key::G;
        table[GLFW_KEY_H] = Key::H;
        table[GLFW_KEY_I] = Key::I;
        table[GLFW_KEY_J] = Key::J;
        table[GLFW_KEY_K] = Key::K;
        table[GLFW_KEY_L] = Key::L;
        table[GLFW_KEY_M] = Key::M;
        table[GLFW_KEY_N] = Key::N;
        table[GLFW_KEY_O] = Key::O;
        table[GLFW_KEY_P] = Key::P;
        table[GLFW_KEY_Q] = Key::Q;
        table[GLFW_KEY_R] = Key::R;
        table[GLFW_KEY_S] = Key::S;
        table[GLFW_KEY_T] = Key::T;
        table[GLFW_KEY_U] = Key::U;
        table[GLFW_KEY_V] = Key::V;
        table[GLFW_KEY_W] = Key::W;
        table[GLFW_KEY_X] = Key::X;
        table[GLFW_KEY_Y] = Key::Y;
        table[GLFW_KEY_Z] = Key::Z;

        // Chiffres
        table[GLFW_KEY_0] = Key::Num0;
        table[GLFW_KEY_1] = Key::Num1;
        table[GLFW_KEY_2] = Key::Num2;
        table[GLFW_KEY_3] = Key::Num3;
        table[GLFW_KEY_4] = Key::Num4;
        table[GLFW_KEY_5] = Key::Num5;
        table[GLFW_KEY_6] = Key::Num6;
        table[GLFW_KEY_7] = Key::Num7;
        table[GLFW_KEY_8] = Key::Num8;
        table[GLFW_KEY_9] = Key::Num9;

        // Fonctions
        table[GLFW_KEY_F1] = Key::F1;
        table[GLFW_KEY_F2] = Key::F2;
        table[GLFW_KEY_F3] = Key::F3;
        table[GLFW_KEY_F4] = Key::F4;
        table[GLFW_KEY_F5] = Key::F5;
        table[GLFW_KEY_F6] = Key::F6;
        table[GLFW_KEY_F7] = Key::F7;
        table[GLFW_KEY_F8] = Key::F8;
        table[GLFW_KEY_F9] = Key::F9;
        table[GLFW_KEY_F10] = Key::F10;
        table[GLFW_KEY_F11] = Key::F11;
        table[GLFW_KEY_F12] = Key::F12;

        // Modificateurs
        table[GLFW_KEY_LEFT_SHIFT] = Key::LeftShift;
        table[GLFW_KEY_RIGHT_SHIFT] = Key::RightShift;
        table[GLFW_KEY_LEFT_CONTROL] = Key::LeftCtrl;
        table[GLFW_KEY_RIGHT_CONTROL] = Key::RightCtrl;
        table[GLFW_KEY_LEFT_ALT] = Key::LeftAlt;
        table[GLFW_KEY_RIGHT_ALT] = Key::RightAlt;
        table[GLFW_KEY_LEFT_SUPER] = Key::LeftSuper;
        table[GLFW_KEY_RIGHT_SUPER] = Key::RightSuper;

        // Navigation
        table[GLFW_KEY_UP] = Key::Up;
        table[GLFW_KEY_DOWN] = Key::Down;
        table[GLFW_KEY_LEFT] = Key::Left;
        table[GLFW_KEY_RIGHT] = Key::Right;
        table[GLFW_KEY_PAGE_UP] = Key::PageUp;
        table[GLFW_KEY_PAGE_DOWN] = Key::PageDown;
        table[GLFW_KEY_HOME] = Key::Home;
        table[GLFW_KEY_END] = Key::End;
        table[GLFW_KEY_INSERT] = Key::Insert;
        table[GLFW_KEY_DELETE] = Key::Delete;

        // Autres touches
        table[GLFW_KEY_SPACE] = Key::Space;
        table[GLFW_KEY_TAB] = Key::Tab;
        table[GLFW_KEY_ENTER] = Key::Enter;
        table[GLFW_KEY_ESCAPE] = Key::Escape;
        table[GLFW_KEY_BACKSPACE] = Key::Backspace;
        table[GLFW_KEY_CAPS_LOCK] = Key::CapsLock;
        table[GLFW_KEY_NUM_LOCK] = Key::NumLock;
        table[GLFW_KEY_SCROLL_LOCK] = Key::ScrollLock;
        table[GLFW_KEY_PRINT_SCREEN] = Key::PrintScreen;
        table[GLFW_KEY_PAUSE] = Key::Pause;

        return table;
        }();

    if (glfwKey < 0 || glfwKey > GLFW_KEY_LAST)
        return Key::Unknown;

    return s_GlfwToEngineKey[glfwKey];
}

Modifier GLFWInputProvider::GlfwModsToInputModifier(int mods)
{
    Modifier result = Modifier::None;
    if (mods & GLFW_MOD_SHIFT) result = result | Modifier::Shift;
    if (mods & GLFW_MOD_CONTROL) result = result | Modifier::Ctrl;
    if (mods & GLFW_MOD_ALT) result = result | Modifier::Alt;
    if (mods & GLFW_MOD_SUPER) result = result | Modifier::Super;
    return result;
}

void GLFWInputProvider::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    GLFWInputProvider* instance = static_cast<GLFWInputProvider*>(glfwGetWindowUserPointer(window));

    if (instance != nullptr)
    {
        instance->ProcessKeyInput(key, scancode, action, mods);
    }
}

void GLFWInputProvider::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    GLFWInputProvider* instance = static_cast<GLFWInputProvider*>(glfwGetWindowUserPointer(window));

    if (instance != nullptr)
    {
        instance->ProcessMouseButton(button, action, mods);
    }
}

void GLFWInputProvider::CursorPosCallback(GLFWwindow* window, double newMousePosX, double newMousePosY)
{
    GLFWInputProvider* instance = static_cast<GLFWInputProvider*>(glfwGetWindowUserPointer(window));

    if (instance != nullptr)
    {
        instance->UpdateMousePosition(newMousePosX, newMousePosY);
    }
}

void GLFWInputProvider::ShowMouse(bool show)
{
    if (show != isMouseShown)
    {
        if (!show)
        {
            glfwSetInputMode(window->GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        else
        {
            glfwSetInputMode(window->GetWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
        isMouseShown = show;
    }
}

const glm::vec2& GLFWInputProvider::GetMousePosition() const
{
    return mousePosition;
}

