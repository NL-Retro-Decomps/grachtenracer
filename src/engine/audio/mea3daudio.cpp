#include "mea3daudio.h"

DECOMP_SIZE_ASSERT(MEA3DAudioManager, 0x40)

// FUNCTION: GRACHTEN 0x004a3970
CString MEA3DAudioManager::GetName()
{
    return "Aureal A3D Audiomanager";
}

// FUNCTION: GRACHTEN 0x004a3a50
void MEA3DAudioManager::VTable0x20()
{
    if (m_device) {
        m_device->VTable0x34();
    }
}
