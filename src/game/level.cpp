#include "level.h"

// FUNCTION: GRACHTEN 0x004499c0
CString CLevel::GetName()
{
    return "CLevel";
}

// STUB: GRACHTEN 0x00449ad0
CLevel::~CLevel()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0044a710
void CLevel::VTable0x34(MEControlCallback p_callback)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        m_unk0xa4[i]->VTable0x34(p_callback);
    }
}

// FUNCTION: GRACHTEN 0x0044b0b0
void CLevel::VTable0x3c(undefined4 p_unk)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        m_unk0xa4[i]->VTable0x3c(p_unk);
    }
}
