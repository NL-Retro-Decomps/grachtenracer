#include "objectlist.h"

#include "gameinfo.h" // KeyDefaults: the byte at 0x08 is read from one of these

#include <math.h>

DECOMP_SIZE_ASSERT(CObjectEntry, 0x34)
DECOMP_SIZE_ASSERT(CObjectList, 0x18)
DECOMP_SIZE_ASSERT(CSortItem, 0x3c)

// The one instance; the exe builds it before main through the global
// initializer at 0x00403100. name guessed
// GLOBAL: GRACHTEN 0x0051fc78
CObjectList g_objectList;

// The sort that uses this (0x00422430) walks an array of 0x3c-byte entries and
// swaps them while the comparator returns true. Entries are ordered by the
// value at 0x0c; equal values fall back to the value at 0x1c, and equal values
// of that to the distance in the x/z plane from the point this list keeps for
// that value - the entry nearest the point comes first. The float compare for
// the last value of m_unk0x0c is the only place m_unk0x24 is used.
// names guessed
//
// What still differs (2026-12-02, best of five tries 50%): the original reads
// the two transform z values through a stack slot (`fld [t + 0x2c]; fstp
// [esp + 0x20]; fld [esp + 0x20]; fstp [esp + 0x1c]`), which is how VC6 stages
// a float argument for an inlined helper - the helper is not known, and the
// x values come straight from memory, so only the z goes through it. Writing
// the checks as one nested `if (a == b) { ... }` with a single `return false`
// at the end does reproduce the shared false tail (0x403223) and the `jne` to
// it, but scored 47%, and the float compare there tests `ah, 1` (C0) where
// this form tests `ah, 0x41`.
// FUNCTION: GRACHTEN 0x00403130
bool SortItemLess(CSortItem* p_a, CSortItem* p_b)
{
    if (p_a->m_unk0x0c > p_b->m_unk0x0c) {
        return true;
    }
    if (p_a->m_unk0x0c < p_b->m_unk0x0c) {
        return false;
    }

    CItemListSource* pSource = (CItemListSource*) g_objectList.m_unk0x04;
    if (p_a->m_unk0x0c == pSource->m_unk0x04) {
        // The last value: ordered by the float at 0x24.
        if (p_a->m_unk0x24 <= p_b->m_unk0x24) {
            return true;
        }
        return false;
    }

    if (p_a->m_unk0x1c > p_b->m_unk0x1c) {
        return true;
    }
    if (p_a->m_unk0x1c < p_b->m_unk0x1c) {
        return false;
    }

    const float* pPoint = pSource->m_unk0x1c[p_a->m_unk0x1c];
    const METransform& rA = p_a->m_unk0x08->m_unk0x64;
    const METransform& rB = p_b->m_unk0x08->m_unk0x64;
    float fDxA = rA.m_unk0x00[3] - pPoint[0];
    float fDzA = rA.m_unk0x00[11] - pPoint[1];
    float fDxB = rB.m_unk0x00[3] - pPoint[0];
    float fDzB = rB.m_unk0x00[11] - pPoint[1];
    float fNearA = sqrt(fDxA * fDxA + fDzA * fDzA);
    float fNearB = sqrt(fDxB * fDxB + fDzB * fDzB);
    return fNearB > fNearA;
}

// Clears the two pointers and the list, and fills the byte at 0x08 from an
// uninitialized KeyDefaults: the initializer at 0x00403100 pushes nothing, so
// the byte is stack garbage. name guessed
// FUNCTION: GRACHTEN 0x00403230
CObjectList::CObjectList() :
    m_unk0x00(0), m_unk0x04(0), m_unk0x08(KeyDefaults().rgch[3]),
    m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0)
{
}
