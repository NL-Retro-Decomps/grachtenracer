#include "engine/meconfig.h"
#include "engine/audio/mea3daudio.h"
#include "engine/audio/menullaudio.h"

DECOMP_SIZE_ASSERT(MEAudioConfig, 0x10)

// FUNCTION: GRACHTEN 0x00475000
MEAudioConfig::MEAudioConfig() : m_unk0x00(1), m_unk0x04(12), m_unk0x08(1.0f), m_unk0x0c(1.0f)
{
}

// FUNCTION: GRACHTEN 0x004750e0
void MEAudioConfig::CreateManager(HWND p_hwnd, const char* p_configFile)
{
    MEAudioManager* manager;
    switch (m_unk0x00) {
    case 0:
        manager = new MENullAudioManager(p_hwnd, p_configFile);
        break;
    case 1:
        manager = new MEA3DAudioManager(p_hwnd, p_configFile);
        break;
    default:
        manager = NULL;
        break;
    }
    // Fall back to no sound when the chosen device does not start.
    if (manager == NULL || !manager->m_ready) {
        manager = new MENullAudioManager(p_hwnd, p_configFile);
    }
    if (manager) {
        manager->SetVolume(m_unk0x0c);
        manager->SetNumFallbackSources(m_unk0x04);
    }
}
