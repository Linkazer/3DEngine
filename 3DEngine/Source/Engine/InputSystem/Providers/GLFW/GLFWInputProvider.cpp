#include "GLFWInputProvider.h"

#include <GLFW\glfw3.h>
#include "Engine\Window\Window.h"
#include "Engine\Window\GLFW\WindowGlfw.h"

#include <array>

bool GLFWInputProvider::Initialize(Window& nWindow
							, std::function<void(const KeyInput&)> callbackPressInput
							, std::function<void(const KeyInput&)> callbackReleaseInput
							, std::function<void(int)> callbackPressMouseButton
							, std::function<void(int)> callbackReleaseMouseButton)
{
    window = dynamic_cast<WindowGlfw*>(&nWindow);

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

InputKey GLFWInputProvider::GlfwKeyToInputKey(int glfwKey)
{
    // Table statique initialisée une seule fois
    static const std::array<InputKey, GLFW_KEY_LAST + 1> s_GlfwToEngineKey = [] {
        std::array<InputKey, GLFW_KEY_LAST + 1> table{};
        table.fill(InputKey::Unknown);

        // Lettres
        table[GLFW_KEY_A] = InputKey::A;
        table[GLFW_KEY_B] = InputKey::B;
        table[GLFW_KEY_C] = InputKey::C;
        table[GLFW_KEY_D] = InputKey::D;
        table[GLFW_KEY_E] = InputKey::E;
        table[GLFW_KEY_F] = InputKey::F;
        table[GLFW_KEY_G] = InputKey::G;
        table[GLFW_KEY_H] = InputKey::H;
        table[GLFW_KEY_I] = InputKey::I;
        table[GLFW_KEY_J] = InputKey::J;
        table[GLFW_KEY_K] = InputKey::K;
        table[GLFW_KEY_L] = InputKey::L;
        table[GLFW_KEY_M] = InputKey::M;
        table[GLFW_KEY_N] = InputKey::N;
        table[GLFW_KEY_O] = InputKey::O;
        table[GLFW_KEY_P] = InputKey::P;
        table[GLFW_KEY_Q] = InputKey::Q;
        table[GLFW_KEY_R] = InputKey::R;
        table[GLFW_KEY_S] = InputKey::S;
        table[GLFW_KEY_T] = InputKey::T;
        table[GLFW_KEY_U] = InputKey::U;
        table[GLFW_KEY_V] = InputKey::V;
        table[GLFW_KEY_W] = InputKey::W;
        table[GLFW_KEY_X] = InputKey::X;
        table[GLFW_KEY_Y] = InputKey::Y;
        table[GLFW_KEY_Z] = InputKey::Z;

        // Chiffres
        table[GLFW_KEY_0] = InputKey::Num0;
        table[GLFW_KEY_1] = InputKey::Num1;
        table[GLFW_KEY_2] = InputKey::Num2;
        table[GLFW_KEY_3] = InputKey::Num3;
        table[GLFW_KEY_4] = InputKey::Num4;
        table[GLFW_KEY_5] = InputKey::Num5;
        table[GLFW_KEY_6] = InputKey::Num6;
        table[GLFW_KEY_7] = InputKey::Num7;
        table[GLFW_KEY_8] = InputKey::Num8;
        table[GLFW_KEY_9] = InputKey::Num9;

        // Fonctions
        table[GLFW_KEY_F1] = InputKey::F1;
        table[GLFW_KEY_F2] = InputKey::F2;
        table[GLFW_KEY_F3] = InputKey::F3;
        table[GLFW_KEY_F4] = InputKey::F4;
        table[GLFW_KEY_F5] = InputKey::F5;
        table[GLFW_KEY_F6] = InputKey::F6;
        table[GLFW_KEY_F7] = InputKey::F7;
        table[GLFW_KEY_F8] = InputKey::F8;
        table[GLFW_KEY_F9] = InputKey::F9;
        table[GLFW_KEY_F10] = InputKey::F10;
        table[GLFW_KEY_F11] = InputKey::F11;
        table[GLFW_KEY_F12] = InputKey::F12;

        // Modificateurs
        table[GLFW_KEY_LEFT_SHIFT] = InputKey::LeftShift;
        table[GLFW_KEY_RIGHT_SHIFT] = InputKey::RightShift;
        table[GLFW_KEY_LEFT_CONTROL] = InputKey::LeftCtrl;
        table[GLFW_KEY_RIGHT_CONTROL] = InputKey::RightCtrl;
        table[GLFW_KEY_LEFT_ALT] = InputKey::LeftAlt;
        table[GLFW_KEY_RIGHT_ALT] = InputKey::RightAlt;
        table[GLFW_KEY_LEFT_SUPER] = InputKey::LeftSuper;
        table[GLFW_KEY_RIGHT_SUPER] = InputKey::RightSuper;

        // Navigation
        table[GLFW_KEY_UP] = InputKey::Up;
        table[GLFW_KEY_DOWN] = InputKey::Down;
        table[GLFW_KEY_LEFT] = InputKey::Left;
        table[GLFW_KEY_RIGHT] = InputKey::Right;
        table[GLFW_KEY_PAGE_UP] = InputKey::PageUp;
        table[GLFW_KEY_PAGE_DOWN] = InputKey::PageDown;
        table[GLFW_KEY_HOME] = InputKey::Home;
        table[GLFW_KEY_END] = InputKey::End;
        table[GLFW_KEY_INSERT] = InputKey::Insert;
        table[GLFW_KEY_DELETE] = InputKey::Delete;

        // Autres touches
        table[GLFW_KEY_SPACE] = InputKey::Space;
        table[GLFW_KEY_TAB] = InputKey::Tab;
        table[GLFW_KEY_ENTER] = InputKey::Enter;
        table[GLFW_KEY_ESCAPE] = InputKey::Escape;
        table[GLFW_KEY_BACKSPACE] = InputKey::Backspace;
        table[GLFW_KEY_CAPS_LOCK] = InputKey::CapsLock;
        table[GLFW_KEY_NUM_LOCK] = InputKey::NumLock;
        table[GLFW_KEY_SCROLL_LOCK] = InputKey::ScrollLock;
        table[GLFW_KEY_PRINT_SCREEN] = InputKey::PrintScreen;
        table[GLFW_KEY_PAUSE] = InputKey::Pause;

        return table;
        }();

    if (glfwKey < 0 || glfwKey > GLFW_KEY_LAST)
        return InputKey::Unknown;

    return s_GlfwToEngineKey[glfwKey];
}

InputModifier GLFWInputProvider::GlfwModsToInputModifier(int mods)
{
    InputModifier result = InputModifier::None;
    if (mods & GLFW_MOD_SHIFT) result = result | InputModifier::Shift;
    if (mods & GLFW_MOD_CONTROL) result = result | InputModifier::Ctrl;
    if (mods & GLFW_MOD_ALT) result = result | InputModifier::Alt;
    if (mods & GLFW_MOD_SUPER) result = result | InputModifier::Super;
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

