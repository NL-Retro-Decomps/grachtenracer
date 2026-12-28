/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MESDLJOYSTICK_H
#define PORT_MESDLJOYSTICK_H

#include <SDL3/SDL.h>

#include <vector>

#include "engine/meinput.h"

// What the player is doing, which decides what the buttons of a gamepad mean.
enum MEPadUse {
    ME_PAD_MENU,  // choosing or reading something
    ME_PAD_DRIVE, // steering a boat
};

// The original's one joystick, for the option "Joystick" in the menu with the controls. Here it
// is any gamepad or joystick, plugged in at any moment; with more of them the last one on which
// a button was pressed counts. A gamepad also presses keys: enough for the menus and a race
// without a keyboard. Of a joystick, whose buttons can be anywhere, all buttons do the same in a
// race, as in the original.
class MESDLJoystick : public MEJoystick {
public:
    MESDLJoystick();
    ~MESDLJoystick();
    CString GetName();
    bool Read(); // the axes, and the buttons that use a power-up
    bool SetActive(bool p_active);
    void Clear();
    void HandleEvent(const SDL_Event& p_event);

    // Chooses the keys that are down now, once a frame. A button that is still down from another
    // use doesn't count: what closes a question must not fire a torpedo.
    void UpdateKeys(MEPadUse p_use);
    bool IsKeyDown(int p_key) const { return m_keys[p_key]; }

private:
    enum { c_buttons = 64 };

    struct Device {
        SDL_JoystickID m_id;
        SDL_Joystick* m_joystick;
        SDL_Gamepad* m_gamepad; // NULL when SDL doesn't know where its buttons are
    };

    void Add(SDL_JoystickID p_id);
    void Remove(SDL_JoystickID p_id);
    bool GetButton(int p_button) const; // of a gamepad an SDL_GamepadButton
    bool Presses(int p_button) const { return GetButton(p_button) && !m_blocked[p_button]; }
    void GetStick(float* p_x, float* p_y) const; // -1 to 1, to the right and down
    void PressDirections(float p_x, float p_y);

    std::vector<Device> m_devices;
    int m_current; // in m_devices, -1 without one
    MEPadUse m_use;
    bool m_blocked[c_buttons]; // down since before m_use
    bool m_keys[0x100];
    int m_camera;       // the key '1' to '4' it pressed last, from 0
    bool m_cameraHeld;
};

#endif // PORT_MESDLJOYSTICK_H
