#include "level.h"
#include "sector.h"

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

// A free function between CLevel's functions; it copies two floats and puts
// a zero between them. name guessed
// FUNCTION: GRACHTEN 0x0044a1e0
void FUN_0044a1e0(MEVector3* p_dst, const float* p_src) // name guessed
{
    float first = p_src[0];
    float second = p_src[1];
    (*p_dst).m_x = first;
    (*p_dst).m_y = 0.0f;
    (*p_dst).m_z = second;
}

// The CString at 0xb0 overlaps the child vector's third pointer in our
// layout, so it is reached through the vector's address. name guessed
// FUNCTION: GRACHTEN 0x0044a220
void CLevel::FUN_0044a220(CString p_str) // name guessed
{
    CString& name = *(CString*)((char*)&m_unk0xa4 + 0xc); // name guessed
    name = p_str;
}

// FUNCTION: GRACHTEN 0x0044a710
void CLevel::VTable0x34(MEControlCallback p_callback)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        m_unk0xa4[i]->VTable0x34(p_callback);
    }
}

// FUNCTION: GRACHTEN 0x0044ae60
int CLevel::FindSector(const MEVector2& p_point)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        CSector* sector = (CSector*) m_unk0xa4[i];
        if (sector->Contains(MEVector3(p_point.m_x, 0.0f, p_point.m_y))) {
            return i;
        }
    }
    return -1;
}

// FUN_0047d7a0 works on a child list at 0xa4/0xa8 of its argument, so the
// children are probably not plain CLevels; the cast only lets us call it.
// name guessed
// FUNCTION: GRACHTEN 0x0044b070
void CLevel::FUN_0044b070(undefined4 p_unk) // name guessed
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        ((CLevel*)m_unk0xa4[i])->FUN_0047d7a0(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x0044b0b0
void CLevel::VTable0x3c(undefined4 p_unk)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        m_unk0xa4[i]->VTable0x3c(p_unk);
    }
}

// STUB: GRACHTEN 0x0047d7a0
void CLevel::FUN_0047d7a0(undefined4 p_unk)
{
    // TODO
}
