/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mesdlinput.h"

#include "mesdljoystick.h"

// In the original it is in engine/mewindowsmouse.cpp.
float g_mouseScale = 0.01f;

int MEGetVirtualKey(SDL_Keycode p_key)
{
    if (p_key >= SDLK_A && p_key <= SDLK_Z) {
        return 'A' + (p_key - SDLK_A);
    }
    if (p_key >= SDLK_0 && p_key <= SDLK_9) {
        return '0' + (p_key - SDLK_0);
    }
    if (p_key >= SDLK_F1 && p_key <= SDLK_F12) {
        return VK_F1 + (p_key - SDLK_F1);
    }
    if (p_key >= SDLK_KP_1 && p_key <= SDLK_KP_9) {
        return VK_NUMPAD0 + 1 + (p_key - SDLK_KP_1);
    }
    switch (p_key) {
    case SDLK_BACKSPACE: return VK_BACK;
    case SDLK_TAB: return VK_TAB;
    case SDLK_RETURN: return VK_RETURN;
    case SDLK_KP_ENTER: return VK_RETURN;
    case SDLK_LSHIFT: return VK_SHIFT;
    case SDLK_RSHIFT: return VK_SHIFT;
    case SDLK_LCTRL: return VK_CONTROL;
    case SDLK_RCTRL: return VK_CONTROL;
    case SDLK_LALT: return VK_MENU;
    case SDLK_RALT: return VK_MENU;
    case SDLK_PAUSE: return VK_PAUSE;
    case SDLK_ESCAPE: return VK_ESCAPE;
    case SDLK_SPACE: return VK_SPACE;
    case SDLK_PAGEUP: return VK_PRIOR;
    case SDLK_PAGEDOWN: return VK_NEXT;
    case SDLK_END: return VK_END;
    case SDLK_HOME: return VK_HOME;
    case SDLK_LEFT: return VK_LEFT;
    case SDLK_UP: return VK_UP;
    case SDLK_RIGHT: return VK_RIGHT;
    case SDLK_DOWN: return VK_DOWN;
    case SDLK_INSERT: return VK_INSERT;
    case SDLK_DELETE: return VK_DELETE;
    case SDLK_KP_0: return VK_NUMPAD0;
    case SDLK_KP_PLUS: return VK_ADD;
    case SDLK_KP_MINUS: return VK_SUBTRACT;
    }
    return 0;
}

MESDLKeyboard::MESDLKeyboard()
{
    memset(m_down, 0, sizeof(m_down));
    memset(m_pressedSinceRead, 0, sizeof(m_pressedSinceRead));
}

CString MESDLKeyboard::GetName()
{
    return "SDL Keyboard";
}

bool MESDLKeyboard::Read()
{
    for (int i = 0; i < 0x100; i++) {
        m_keysHeld[i] = m_down[i];
        m_keysPressed[i] = m_down[i] || m_pressedSinceRead[i];
        m_pressedSinceRead[i] = false;
        // A gamepad presses keys too.
        if (g_joystick && static_cast<MESDLJoystick*>(g_joystick)->IsKeyDown(i)) {
            m_keysHeld[i] = true;
            m_keysPressed[i] = true;
        }
    }
    return MEKeyboard::Read();
}

bool MESDLKeyboard::SetActive(bool)
{
    Clear();
    return true;
}

void MESDLKeyboard::Clear()
{
    MEKeyboard::Clear();
    memset(m_down, 0, sizeof(m_down));
    memset(m_pressedSinceRead, 0, sizeof(m_pressedSinceRead));
}

void MESDLKeyboard::HandleKey(SDL_Keycode p_key, bool p_down)
{
    int key = MEGetVirtualKey(p_key);
    m_down[key] = p_down && key != 0;
    if (m_down[key]) {
        m_pressedSinceRead[key] = true;
    }
}

MESDLMouse::MESDLMouse(SDL_Window* p_window) : m_window(p_window), m_movedX(0.0f), m_movedY(0.0f)
{
}

CString MESDLMouse::GetName()
{
    return "SDL Mouse";
}

bool MESDLMouse::Read()
{
    m_x = m_movedX * g_mouseScale;
    m_y = m_movedY * g_mouseScale;
    m_movedX = 0.0f;
    m_movedY = 0.0f;
    SDL_MouseButtonFlags buttons = SDL_GetMouseState(NULL, NULL);
    m_buttons[0] = (buttons & SDL_BUTTON_LMASK) != 0;
    m_buttons[1] = (buttons & SDL_BUTTON_RMASK) != 0;
    return true;
}

bool MESDLMouse::SetActive(bool p_active)
{
    Clear();
    return SDL_SetWindowRelativeMouseMode(m_window, p_active);
}

void MESDLMouse::Clear()
{
    m_x = 0.0f;
    m_y = 0.0f;
    m_movedX = 0.0f;
    m_movedY = 0.0f;
}

void MESDLMouse::GetPosition(MEVector2& p_pos)
{
    SDL_GetMouseState(&p_pos.m_x, &p_pos.m_y);
}

void MESDLMouse::Move(float p_x, float p_y)
{
    m_movedX += p_x;
    m_movedY += p_y;
}

void MEHandleSDLEvent(const SDL_Event& p_event)
{
    switch (p_event.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        static_cast<MESDLKeyboard*>(g_keyboard)->HandleKey(p_event.key.key, p_event.type == SDL_EVENT_KEY_DOWN);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        static_cast<MESDLMouse*>(g_mouse)->Move(p_event.motion.xrel, p_event.motion.yrel);
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        // Nobody tells us when a key goes up from here on.
        g_keyboard->Clear();
        break;
    case SDL_EVENT_JOYSTICK_ADDED:
    case SDL_EVENT_JOYSTICK_REMOVED:
    case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
        if (g_joystick) {
            static_cast<MESDLJoystick*>(g_joystick)->HandleEvent(p_event);
        }
        break;
    }
}
