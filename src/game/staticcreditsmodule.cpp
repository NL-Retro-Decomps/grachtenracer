#include "module.h"
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0042f900
CStaticCreditsModule::CStaticCreditsModule()
{
    m_unk0x18 = NULL;
    m_unk0x1c = false;
}

// STUB: GRACHTEN 0x0042f940
CStaticCreditsModule::~CStaticCreditsModule()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0042fb00
void CStaticCreditsModule::VTable0x10()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}
