/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mesdljoystick.h"

#include <math.h>

static const float g_deadZone = 0.12f; // a stick that is let go is rarely exactly in the middle

// The stick has to go this far to count as an arrow key.
static const float g_keyZone = 0.5f;

static float GetAxisValue(Sint16 p_value)
{
    float value = SDL_max(p_value / 32767.0f, -1.0f);
    float size = (fabs(value) - g_deadZone) / (1.0f - g_deadZone);
    return size <= 0.0f ? 0.0f : value < 0.0f ? -size : size;
}

MESDLJoystick::MESDLJoystick() : m_current(-1), m_use(ME_PAD_MENU), m_camera(1), m_cameraHeld(false)
{
    m_available = false;
    memset(m_blocked, 0, sizeof(m_blocked));
    Clear();
    // What is plugged in already comes as an event too.
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "No gamepads: %s\n", SDL_GetError());
    }
}

MESDLJoystick::~MESDLJoystick()
{
    while (!m_devices.empty()) {
        Remove(m_devices.back().m_id);
    }
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
}

CString MESDLJoystick::GetName()
{
    return "SDL Joystick";
}

bool MESDLJoystick::SetActive(bool)
{
    Clear();
    return true;
}

void MESDLJoystick::Clear()
{
    m_x = 0.0f;
    m_y = 0.0f;
    memset(m_buttons, 0, sizeof(m_buttons));
    memset(m_keys, 0, sizeof(m_keys));
}

void MESDLJoystick::HandleEvent(const SDL_Event& p_event)
{
    switch (p_event.type) {
    case SDL_EVENT_JOYSTICK_ADDED:
        Add(p_event.jdevice.which);
        break;
    case SDL_EVENT_JOYSTICK_REMOVED:
        Remove(p_event.jdevice.which);
        break;
    case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
        for (int i = 0; i < (int) m_devices.size(); i++) {
            if (m_devices[i].m_id == p_event.jbutton.which) {
                m_current = i;
            }
        }
        break;
    }
}

void MESDLJoystick::Add(SDL_JoystickID p_id)
{
    for (int i = 0; i < (int) m_devices.size(); i++) {
        if (m_devices[i].m_id == p_id) {
            return;
        }
    }
    Device device = {p_id, NULL, NULL};
    if (SDL_IsGamepad(p_id)) {
        device.m_gamepad = SDL_OpenGamepad(p_id);
        device.m_joystick = SDL_GetGamepadJoystick(device.m_gamepad);
    }
    else {
        device.m_joystick = SDL_OpenJoystick(p_id);
    }
    if (!device.m_joystick) {
        fprintf(stderr, "Can't open a joystick: %s\n", SDL_GetError());
        return;
    }
    m_devices.push_back(device);
    if (m_current < 0 || (device.m_gamepad && !m_devices[m_current].m_gamepad)) {
        m_current = (int) m_devices.size() - 1;
    }
    m_available = true;
    printf("%s: %s\n", device.m_gamepad ? "Gamepad" : "Joystick", SDL_GetJoystickName(device.m_joystick));
    fflush(stdout);
}

void MESDLJoystick::Remove(SDL_JoystickID p_id)
{
    for (int i = 0; i < (int) m_devices.size(); i++) {
        if (m_devices[i].m_id != p_id) {
            continue;
        }
        if (m_devices[i].m_gamepad) {
            SDL_CloseGamepad(m_devices[i].m_gamepad);
        }
        else {
            SDL_CloseJoystick(m_devices[i].m_joystick);
        }
        m_devices.erase(m_devices.begin() + i);
        if (m_current == i) {
            m_current = (int) m_devices.size() - 1;
            Clear();
        }
        else if (m_current > i) {
            m_current--;
        }
        break;
    }
    m_available = !m_devices.empty();
}

bool MESDLJoystick::GetButton(int p_button) const
{
    if (m_current < 0) {
        return false;
    }
    const Device& device = m_devices[m_current];
    return device.m_gamepad ? p_button < SDL_GAMEPAD_BUTTON_COUNT
                                  && SDL_GetGamepadButton(device.m_gamepad, (SDL_GamepadButton) p_button)
                            : SDL_GetJoystickButton(device.m_joystick, p_button);
}

void MESDLJoystick::GetStick(float* p_x, float* p_y) const
{
    *p_x = 0.0f;
    *p_y = 0.0f;
    if (m_current < 0) {
        return;
    }
    const Device& device = m_devices[m_current];
    if (!device.m_gamepad) {
        *p_x = GetAxisValue(SDL_GetJoystickAxis(device.m_joystick, 0));
        *p_y = GetAxisValue(SDL_GetJoystickAxis(device.m_joystick, 1));
        return;
    }
    float x = GetAxisValue(SDL_GetGamepadAxis(device.m_gamepad, SDL_GAMEPAD_AXIS_LEFTX));
    float y = GetAxisValue(SDL_GetGamepadAxis(device.m_gamepad, SDL_GAMEPAD_AXIS_LEFTY));
    // It moves in a circle. The joysticks of then could go all the way to the right and forward
    // together, and so can the arrow keys: without this, steering would slow the boat down.
    float largest = SDL_max(fabs(x), fabs(y));
    if (largest > 0.0f) {
        float stretch = sqrt(x * x + y * y) / largest;
        x = SDL_clamp(x * stretch, -1.0f, 1.0f);
        y = SDL_clamp(y * stretch, -1.0f, 1.0f);
    }
    if (GetButton(SDL_GAMEPAD_BUTTON_DPAD_LEFT) || GetButton(SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) {
        x = GetButton(SDL_GAMEPAD_BUTTON_DPAD_LEFT) ? -1.0f : 1.0f;
    }
    if (GetButton(SDL_GAMEPAD_BUTTON_DPAD_UP) || GetButton(SDL_GAMEPAD_BUTTON_DPAD_DOWN)) {
        y = GetButton(SDL_GAMEPAD_BUTTON_DPAD_UP) ? -1.0f : 1.0f;
    }
    *p_x = x;
    *p_y = y;
}

bool MESDLJoystick::Read()
{
    if (m_current < 0) {
        Clear();
        return false;
    }
    GetStick(&m_x, &m_y);
    SDL_Gamepad* gamepad = m_devices[m_current].m_gamepad;
    if (gamepad) {
        // The right trigger is the throttle, the left one goes back.
        float forward = GetAxisValue(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));
        float back = GetAxisValue(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER));
        if (forward > 0.0f || back > 0.0f) {
            m_y = back - forward;
        }
    }
    m_x *= g_axisScale;
    m_y *= g_axisScale;
    for (int i = 0; i < 32; i++) {
        // A gamepad presses the key for it instead.
        m_buttons[i] = !gamepad && Presses(i);
    }
    return true;
}

void MESDLJoystick::PressDirections(float p_x, float p_y)
{
    m_keys[VK_LEFT] = p_x < -g_keyZone;
    m_keys[VK_RIGHT] = p_x > g_keyZone;
    m_keys[VK_UP] = p_y < -g_keyZone;
    m_keys[VK_DOWN] = p_y > g_keyZone;
}

void MESDLJoystick::UpdateKeys(MEPadUse p_use)
{
    for (int i = 0; i < c_buttons; i++) {
        m_blocked[i] = GetButton(i) && (m_blocked[i] || p_use != m_use);
    }
    m_use = p_use;
    memset(m_keys, 0, sizeof(m_keys));
    if (m_current < 0) {
        return;
    }
    const Device& device = m_devices[m_current];
    float x, y;
    if (p_use == ME_PAD_MENU) {
        GetStick(&x, &y);
        if (!device.m_gamepad && SDL_GetNumJoystickHats(device.m_joystick) > 0) {
            Uint8 hat = SDL_GetJoystickHat(device.m_joystick, 0);
            x = hat & SDL_HAT_LEFT ? -1.0f : hat & SDL_HAT_RIGHT ? 1.0f : x;
            y = hat & SDL_HAT_UP ? -1.0f : hat & SDL_HAT_DOWN ? 1.0f : y;
        }
        PressDirections(x, y);
        // The first two buttons of a joystick are the ones of a gamepad with the same numbers.
        m_keys[VK_RETURN] = Presses(SDL_GAMEPAD_BUTTON_SOUTH);
        m_keys[VK_ESCAPE] = Presses(SDL_GAMEPAD_BUTTON_EAST);
        if (device.m_gamepad) {
            m_keys[VK_RETURN] = m_keys[VK_RETURN] || Presses(SDL_GAMEPAD_BUTTON_START);
            m_keys[VK_ESCAPE] = m_keys[VK_ESCAPE] || Presses(SDL_GAMEPAD_BUTTON_BACK);
            m_keys[VK_F1] = Presses(SDL_GAMEPAD_BUTTON_NORTH);
        }
        return;
    }
    if (!device.m_gamepad) {
        return; // all it does is in Read
    }
    // With the option "Toetsenbord" the game looks at the arrow keys, else at Read.
    Read();
    PressDirections(m_x / g_axisScale, m_y / g_axisScale);
    m_keys[VK_SPACE] = Presses(SDL_GAMEPAD_BUTTON_SOUTH);
    m_keys['Z'] = Presses(SDL_GAMEPAD_BUTTON_EAST);
    m_keys['P'] = Presses(SDL_GAMEPAD_BUTTON_START);
    m_keys[VK_ESCAPE] = Presses(SDL_GAMEPAD_BUTTON_BACK);
    // Looking back.
    m_keys['5'] = Presses(SDL_GAMEPAD_BUTTON_WEST) || Presses(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)
        || Presses(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
    // The next of the four distances of the camera; a race starts with the second.
    bool camera = Presses(SDL_GAMEPAD_BUTTON_NORTH);
    if (camera && !m_cameraHeld) {
        m_camera = (m_camera + 1) % 4;
    }
    m_cameraHeld = camera;
    m_keys['1' + m_camera] = camera;
}
