#include "mea3daudio.h"

DECOMP_SIZE_ASSERT(MEA3DAudioManager, 0x40)

// FUNCTION: GRACHTEN 0x004a3970
CString MEA3DAudioManager::GetName()
{
    return "Aureal A3D Audiomanager";
}

// FUNCTION: GRACHTEN 0x004a3a40
void MEA3DAudioManager::VTable0x1c()
{
    if (m_device) {
        m_device->VTable0x30();
    }
}

// FUNCTION: GRACHTEN 0x004a3a50
void MEA3DAudioManager::VTable0x20()
{
    if (m_device) {
        m_device->VTable0x34();
    }
}

// FUNCTION: GRACHTEN 0x004a3aa0
void MEA3DAudioManager::VTable0x14(undefined4 p_unk)
{
    m_device->VTable0x6c(p_unk);
}

// FUNCTION: GRACHTEN 0x004a3b10
float MEA3DAudioManager::GetVolume()
{
    float volume;
    m_device->VTable0x68(&volume);
    return volume;
}
