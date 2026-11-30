#include "unknowns.h"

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
