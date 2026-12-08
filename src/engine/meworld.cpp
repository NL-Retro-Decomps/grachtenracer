#include "engine/mecontrol.h"
#include "engine/audio/meaudio.h"

// Drops the reference the current world holds and clears the global. Runs at
// exit; registered by the initialiser at 0x0047e490. name guessed
// FUNCTION: GRACHTEN 0x0047e4b0
void ReleaseCurrentWorld() // name guessed
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}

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
void MEWorld::VTable0x48(MEWorldUnk0xb0 p_value)
{
    m_unk0xb0 = p_value;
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
void MEWorld::VTable0x08()
{
    std::vector<MENavigator*>::iterator it;
    for (it = m_navigators.begin(); it != m_navigators.end(); it++) {
        (*it)->VTable0x04();
    }
    MEContainerControl::VTable0x08();
    std::vector<MELight*>::iterator light;
    for (light = m_lights.begin(); light != m_lights.end(); light++) {
        if (*light) {
            (*light)->VTable0x04();
        }
    }
    if (g_audioManager) {
        g_audioManager->Update();
    }
}

// FUNCTION: GRACHTEN 0x0047e7a0
void MEWorld::VTable0x0c()
{
    g_unk0x522e6c->VTable0x30(GetUnk0xb0());
    MEContainerControl::VTable0x0c();
}

// 95.88%: only the calls differ. The original's linker kept one copy of the
// vector<T*> helpers for every pointer type (annotated as the MEAudioSource
// ones in engine/audio/meaudio.h); ours keeps a copy per type.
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

// 95.88%, as AddLight.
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
