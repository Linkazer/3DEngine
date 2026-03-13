#pragma once
#include <cstdint>

namespace Inputs
{
    /* NOTE : On utilise un "uint16_t" pour :
    *   - Un meilleure gestion de la mémoire
    *   - Compatibilité avec des conteneurs et hash (et donc être utilisé comme index de maps ou autres)
    *   - Permet de cast plus facilement en fonction des Providers (GLFW, SDL, ...)
    */

    /// <summary>
    /// Keys recognized by the Engine.
    /// </summary>
    enum class Key : uint16_t
    {
        Unknown = 0,

        // Lettres
        A, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

        // Chiffres du haut du clavier
        Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,

        // Fonctions
        F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

        // Modificateurs
        LeftShift, RightShift,
        LeftCtrl, RightCtrl,
        LeftAlt, RightAlt,
        LeftSuper, RightSuper,

        // Navigation
        Up, Down, Left, Right,
        PageUp, PageDown,
        Home, End,
        Insert, Delete,

        // Espace et ponctuation
        Space,
        Tab,
        Enter,
        Escape,
        Backspace,
        CapsLock,
        NumLock,
        ScrollLock,
        // Ponctuation courante
        Minus, Equal, LeftBracket, RightBracket,
        Backslash, Semicolon, Apostrophe,
        Comma, Period, Slash,
        GraveAccent, // `

        // Pavé numérique
        Numpad0, Numpad1, Numpad2, Numpad3, Numpad4,
        Numpad5, Numpad6, Numpad7, Numpad8, Numpad9,
        NumpadDecimal,
        NumpadDivide,
        NumpadMultiply,
        NumpadSubtract,
        NumpadAdd,
        NumpadEnter,

        // Touches supplémentaires
        PrintScreen,
        Pause,
    };

    /// <summary>
    /// Key modifiers recognized by the Engine.
    /// </summary>
    enum class Modifier : uint8_t
    {
        None = 0,
        Shift = 1 << 0,
        Ctrl = 1 << 1,
        Alt = 1 << 2,
        Super = 1 << 3
    };

    inline Modifier operator|(Modifier a, Modifier b)
    {
        return static_cast<Modifier>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
    }

    inline bool operator&(Modifier a, Modifier b)
    {
        return static_cast<uint8_t>(a) & static_cast<uint8_t>(b);
    }
}