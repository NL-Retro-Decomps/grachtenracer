#include "unknowns.h"
#include "menu.h" // CMenuControlHolder

DECOMP_SIZE_ASSERT(CRefHolder, 0x04)
DECOMP_SIZE_ASSERT(CThreeDwords, 0x0c)
DECOMP_SIZE_ASSERT(CPtrSource, 0x08)
DECOMP_SIZE_ASSERT(CEntryArray, 0x10)

// FUNCTION: GRACHTEN 0x00403f20
void CRefHolder::AddRefHolder() // name guessed
{
    if (m_unk0x00) {
        m_unk0x00->AddRef();
    }
}

// FUNCTION: GRACHTEN 0x00404520
CThreeDwords::CThreeDwords() : // name guessed
    m_unk0x00(0), m_unk0x04(0), m_unk0x08(0)
{
}

// Returns true; many classes share this one virtual, so it is compiled once.
// The camera controls keep it at vtable+0x4c. Name guessed.
// FUNCTION: GRACHTEN 0x00406a30
bool MEPivotFocusCam::VTable0x4c() // name guessed
{
    return true;
}

// FUNCTION: GRACHTEN 0x00408570
int CEntryArray::GetCount() // name guessed
{
    if (m_unk0x04 == 0) {
        return 0;
    }
    return ((int) m_unk0x08 - (int) m_unk0x04) >> 5; // entries are 0x20 bytes
}

// FUNCTION: GRACHTEN 0x0040ae00
void CPtrSource::GetPtr(void*& p_out) // name guessed
{
    p_out = *m_unk0x04;
}

// The menus build their camera vectors through this shared constructor.
// FUNCTION: GRACHTEN 0x00413490
CThreeDwords::CThreeDwords(float p_x, float p_y, float p_z) : // name guessed
    m_unk0x00(p_x), m_unk0x04(p_y), m_unk0x08(p_z)
{
}

// One-instruction pointer getter. The exe links one copy for this and for
// CString's conversion to char*, because both bodies are the same.
// FUNCTION: GRACHTEN 0x0042bc20
void* CMenuControlHolder::Get() // name guessed
{
    return m_unk0x00;
}

