#include "module.h"
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041c550
CNewProfileMenu::CNewProfileMenu()
{
    m_unk0x18 = NULL;
    m_unk0x1c = NULL;
    m_unk0x20 = NULL;
    m_unk0x24 = false;
}

// STUB: GRACHTEN 0x0041c590
CNewProfileMenu::~CNewProfileMenu()
{
    // TODO
}

// The same code as CStaticCreditsModule::VTable0x10 (0x0042fb00); the linker kept that copy.
void CNewProfileMenu::VTable0x10()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}
