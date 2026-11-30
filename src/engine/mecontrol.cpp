#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/meutil.h"

// GLOBAL: GRACHTEN 0x00522e6c
ME3DAPI* g_unk0x522e6c; // name guessed: the 3D API in use

// GLOBAL: GRACHTEN 0x00522fa0
bool g_unk0x522fa0;

// GLOBAL: GRACHTEN 0x00522fa1
bool g_unk0x522fa1;

// GLOBAL: GRACHTEN 0x00522fa4
MEWorld* g_world;

// GLOBAL: GRACHTEN 0x00523314
undefined4 g_unk0x523314;

// FUNCTION: GRACHTEN 0x00410600
void MEControl::VTable0x04()
{
    m_unk0x60 = false;
}

// FUNCTION: GRACHTEN 0x00410610
MEControl* MEControl::FindByName(const CString& p_name)
{
    CString name = GetName();
    return _stricmp(name, p_name) == 0 ? this : NULL;
}

// FUNCTION: GRACHTEN 0x004134b0
MEBoundingBox* MEControl::VTable0x14(MEBoundingBox* p_box)
{
    p_box->FUN_004807a0();
    return p_box;
}

// FUNCTION: GRACHTEN 0x004134d0
float MEControl::VTable0x1c()
{
    return 0.0f;
}

// FUNCTION: GRACHTEN 0x004134e0
bool MEControl::VTable0x28(undefined4, undefined4, undefined4)
{
    return false;
}

// FUNCTION: GRACHTEN 0x004434b0
CString MEControl::GetName()
{
    return "MEControl";
}

// STUB: GRACHTEN 0x0047de20
MEControl::~MEControl()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047dfc0
void MEControl::VTable0x38(MENavigator* p_navigator)
{
    if (m_navigator && p_navigator != m_navigator) {
        delete m_navigator;
        m_navigator = NULL;
    }
    m_navigator = p_navigator;
}

// STUB: GRACHTEN 0x0047e000
void MEControl::FUN_0047e000(MELight* p_light)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047e330
void MEControl::VTable0x40(undefined4 p_unk)
{
    for (std::vector<MEControlObserver*>::iterator it = m_unk0x08.begin(); it != m_unk0x08.end(); it++) {
        (*it)->VTable0x04(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x0047e360
void MEControl::VTable0x0c()
{
    if (g_unk0x522fa0) {
        g_unk0x522e6c->FUN_00479850();
        g_unk0x522e6c->VTable0x18(m_matrix);
        FUN_0048e640(m_unk0x40, &g_unk0x523314, g_unk0x522fa1);
        g_unk0x522e6c->FUN_00479870();
    }
}
