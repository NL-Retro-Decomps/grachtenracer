#include "engine/mecontrol.h"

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

// FUNCTION: GRACHTEN 0x0047dfc0
void MEControl::VTable0x38(MEControl* p_unk)
{
    if (m_unk0x1c && p_unk != m_unk0x1c) {
        delete m_unk0x1c;
        m_unk0x1c = NULL;
    }
    m_unk0x1c = p_unk;
}
