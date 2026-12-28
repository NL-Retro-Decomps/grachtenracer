/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MESDLINPUT_H
#define PORT_MESDLINPUT_H

#include <SDL3/SDL.h>

#include "engine/meinput.h"

// The port's input devices, next to the original's for Windows and DirectInput.
// They get what happens as SDL's events, through MEHandleSDLEvent.

class MESDLKeyboard : public MEKeyboard {
public:
    MESDLKeyboard();
    CString GetName();
    bool Read();
    bool SetActive(bool p_active);
    void Clear();
    void HandleKey(SDL_Keycode p_key, bool p_down);

private:
    bool m_down[0x100];
    bool m_pressedSinceRead[0x100]; // also when it is up again already
};

class MESDLMouse : public MEMouse {
public:
    MESDLMouse(SDL_Window* p_window);
    CString GetName();
    bool Read();
    bool SetActive(bool p_active); // hides the cursor and keeps it in the window
    void Clear();
    void GetPosition(MEVector2& p_pos);
    void Move(float p_x, float p_y);

private:
    SDL_Window* m_window;
    float m_movedX; // since the last read
    float m_movedY;
};

// Hands an event to g_keyboard and g_mouse, which have to be the ones above, and to g_joystick,
// which is a MESDLJoystick or NULL.
void MEHandleSDLEvent(const SDL_Event& p_event);

// The number Windows has for a key; 0 when the game knows no such key.
int MEGetVirtualKey(SDL_Keycode p_key);

#endif // PORT_MESDLINPUT_H
