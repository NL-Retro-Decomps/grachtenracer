/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/audio/meaudio.h"

// A new world becomes the current world. name guessed
// FUNCTION: GRACHTEN 0x0047e4e0
MEWorld::MEWorld()
{
    if (g_world != this) {
        if (g_world) {
            g_world->Release();
        }
        g_world = this;
        if (this) {
            AddRef();
        }
    }
}

// FUNCTION: GRACHTEN 0x0047e5e0
CString MEWorld::GetName()
{
    return "MEWorld";
}

// FUNCTION: GRACHTEN 0x0047e610
void MEWorld::SetFog(MEFog p_fog)
{
    m_fog = p_fog;
}

// FUNCTION: GRACHTEN 0x0047e650
MEWorld::~MEWorld()
{
    std::vector<MENavigator*>::iterator it;
    for (it = m_navigators.begin(); it != m_navigators.end(); it++) {
        (*it)->Detach();
    }
    std::vector<MELight*>::iterator light;
    for (light = m_lights.begin(); light != m_lights.end(); light++) {
        (*light)->Detach();
    }
}

// FUNCTION: GRACHTEN 0x0047e730
void MEWorld::Update()
{
    std::vector<MENavigator*>::iterator it;
    for (it = m_navigators.begin(); it != m_navigators.end(); it++) {
        (*it)->Update();
    }
    MEContainerControl::Update();
    std::vector<MELight*>::iterator light;
    for (light = m_lights.begin(); light != m_lights.end(); light++) {
        if (*light) {
            (*light)->Update();
        }
    }
    if (g_audioManager) {
        g_audioManager->Update();
    }
}

// FUNCTION: GRACHTEN 0x0047e7a0
void MEWorld::Draw()
{
    g_3dAPI->SetFog(GetFog());
    MEContainerControl::Draw();
}

// The original's linker kept one copy of the vector<T*> helpers for every
// pointer type (annotated as the MEAudioSource ones in engine/audio/meaudio.h).
// FUNCTION: GRACHTEN 0x0047e7e0
void MEWorld::AddLight(MELight* p_light)
{
    m_lights.push_back(p_light);
}

// FUNCTION: GRACHTEN 0x0047e9a0
bool MEWorld::RemoveLight(MELight* p_light)
{
    for (std::vector<MELight*>::iterator it = m_lights.begin(); it != m_lights.end(); it++) {
        if (*it == p_light) {
            m_lights.erase(it);
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047ea00
void MEWorld::AddNavigator(MENavigator* p_navigator)
{
    m_navigators.push_back(p_navigator);
}

// FUNCTION: GRACHTEN 0x0047ebc0
bool MEWorld::RemoveNavigator(MENavigator* p_navigator)
{
    for (std::vector<MENavigator*>::iterator it = m_navigators.begin(); it != m_navigators.end(); it++) {
        if (*it == p_navigator) {
            m_navigators.erase(it);
            return true;
        }
    }
    return false;
}
