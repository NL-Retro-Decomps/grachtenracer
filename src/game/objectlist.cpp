#include "objectlist.h"

#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "aicontroller.h" // CUserController, CRacerAIController
#include "ambientsoundcontrol.h"
#include "boatcontrol.h" // CBoatControl's constructor (0x00430be0)
#include "gameinfo.h" // KeyDefaults: the byte at 0x08 is read from one of these
#include "level.h"
#include "waterarea.h" // the waypoints
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <math.h>
#include <mbstring.h> // _mbscmp (0x004b6e4a)

DECOMP_SIZE_ASSERT(CObjectEntry, 0x34)
DECOMP_SIZE_ASSERT(CObjectList, 0x18)
DECOMP_SIZE_ASSERT(CEntryBlock, 0x0c)
DECOMP_SIZE_ASSERT(CSortItem, 0x3c)
DECOMP_SIZE_ASSERT(CItemSource, 0x58)
DECOMP_SIZE_ASSERT(CItemListSource, 0x84)
DECOMP_SIZE_ASSERT(CItemSourceEntry, 0x44)
DECOMP_SIZE_ASSERT(CEntryVector, 0x10)

// What the loader adds to the total at the next stage (0x3e99999a = 0.3 and
// 0x3f19999a = 0.6 in the loader at 0x0040f290, 1.0 and 0.04 here) and the
// total itself. The bytes the exe has at these two addresses are not floats;
// whatever owns them at start-up has not been decompiled. names guessed
// GLOBAL: GRACHTEN 0x00520014
float g_loadStep;

// GLOBAL: GRACHTEN 0x00520010
float g_loadTotal;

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

    const MEVector2& rPoint = pSource->m_waypoints[p_a->m_unk0x1c]->m_position;
    const METransform& rA = p_a->m_unk0x08->m_unk0x64;
    const METransform& rB = p_b->m_unk0x08->m_unk0x64;
    float fDxA = rA.m_unk0x00[3] - rPoint.m_x;
    float fDzA = rA.m_unk0x00[11] - rPoint.m_y;
    float fDxB = rB.m_unk0x00[3] - rPoint.m_x;
    float fDzB = rB.m_unk0x00[11] - rPoint.m_y;
    float fNearA = sqrt(fDxA * fDxA + fDzA * fDzA);
    float fNearB = sqrt(fDxB * fDxB + fDzB * fDzB);
    return fNearB > fNearA;
}

// Clears the two pointers and the list, and fills the byte at 0x08 from an
// uninitialized KeyDefaults: the initializer at 0x00403100 pushes nothing, so
// the byte is stack garbage. name guessed
// FUNCTION: GRACHTEN 0x00403230
CObjectList::CObjectList() :
    m_unk0x00(0), m_unk0x04(0), m_unk0x08(KeyDefaults().rgch[3])
{
    // CEntryBlock has no constructor of its own; the original zeroes the three
    // pointers here, right after the stores of the initializer list.
    m_block.m_first = NULL;
    m_block.m_last = NULL;
    m_block.m_end = NULL;
}

// Drops the two objects; the entry block at 0x0c is a member, so its own
// destructor (CEntryBlock, in the header) releases the entries and frees the
// block. The two deletes here are what makes the exception frame: the block is
// the one tracked member, and VC6 marks it (state 0, then -1) while the body
// runs. names guessed
// FUNCTION: GRACHTEN 0x00403250
CObjectList::~CObjectList()
{
    delete m_unk0x00;
    m_unk0x00 = NULL;
    delete m_unk0x04;
    m_unk0x04 = NULL;
}

// The entry block walk: it copies the entries of a range over the block from
// the front and destroys the entries that are left over at the end through
// ~CObjectEntry (0x004033b0), then stores the new end. The copy loop starts at
// the end of the block, so in the exe it copies nothing and the whole call
// just empties the block; it is written here as the machine code reads. The
// reference counted member at 0x08 is the only field that is not copied as a
// plain dword: the old one is dropped with MERefPtr::Clear (0x0041b700) and the
// new one gets a reference through CRefHolder::AddRefHolder (0x00403f20), both
// of them calls, so the original had inlining off here. names guessed
#pragma inline_depth(0)

// FUNCTION: GRACHTEN 0x00403300
void CObjectList::DropEntries() // name guessed
{
    CObjectEntry* pDst = m_block.m_first;
    CObjectEntry* pEnd = m_block.m_last;
    for (CObjectEntry* pSrc = m_block.m_last; pSrc != pEnd; ++pSrc) {
        pDst->m_unk0x00 = pSrc->m_unk0x00;
        pDst->m_unk0x04 = pSrc->m_unk0x04;
        if (pDst->m_unk0x08 != pSrc->m_unk0x08) {
            ((MERefPtr<MEReferencable>*) &pDst->m_unk0x08)->Clear();
            ((CRefHolder*) &pDst->m_unk0x08)->m_unk0x00 =
                ((CRefHolder*) &pSrc->m_unk0x08)->m_unk0x00;
            ((CRefHolder*) &pDst->m_unk0x08)->AddRefHolder();
        }
        pDst->m_unk0x0c[0] = pSrc->m_unk0x0c[0];
        pDst->m_unk0x0c[1] = pSrc->m_unk0x0c[1];
        pDst->m_unk0x0c[2] = pSrc->m_unk0x0c[2];
        pDst->m_unk0x0c[3] = pSrc->m_unk0x0c[3];
        pDst->m_unk0x0c[4] = pSrc->m_unk0x0c[4];
        pDst->m_unk0x0c[5] = pSrc->m_unk0x0c[5];
        pDst->m_unk0x0c[6] = pSrc->m_unk0x0c[6];
        pDst->m_unk0x0c[7] = pSrc->m_unk0x0c[7];
        pDst->m_unk0x0c[8] = pSrc->m_unk0x0c[8];
        pDst->m_unk0x0c[9] = pSrc->m_unk0x0c[9];
        ++pDst;
    }

    CObjectEntry* pLast = m_block.m_last;
    for (CObjectEntry* pEntry = pDst; pEntry != pLast; ++pEntry) {
        // The qualified call: written without the class name VC6 runs the
        // scalar deleting destructor instead, and the exe calls ~CObjectEntry
        // directly.
        pEntry->CObjectEntry::~CObjectEntry();
    }

    m_block.m_last = pDst;
}

#pragma inline_depth()

// One entry stops holding its reference counted object. The exe has this body
// inlined in the other functions of the block; ~CObjectList (0x00403250) has
// the same code with the release as a call to the out-of-line
// MEReferencable::ReleaseCount (0x00404530) instead.
// FUNCTION: GRACHTEN 0x004033b0
CObjectEntry::~CObjectEntry()
{
    if (m_unk0x08) {
        ((MEReferencable*) m_unk0x08)->Release();
        m_unk0x08 = NULL;
    }
}

// Adds one entry to the end of the block, and does nothing when the second
// argument is 0. The block is read here as the std::vector it is in the
// original: the vector object of this toolchain is 0x10 bytes with its three
// data pointers at +0x04, +0x08 and +0x0c (docs/COMPILER.md), so it starts at
// 0x08 of CObjectList and the call adjusts `this' by 8. The insert itself
// (one entry, at the end) sits at 0x00403f30; the exe keeps it out of line,
// which this file reaches with the inline depth turned off, the same way as
// DropEntries above. names guessed
#pragma inline_depth(0)
// FUNCTION: GRACHTEN 0x004033e0
void CObjectList::AddEntry(unsigned long p_unk0x00, unsigned long p_unk0x04) // name guessed
{
    if (p_unk0x04 == 0) {
        return;
    }

    CObjectEntry entry(p_unk0x00, p_unk0x04);

    ((std::vector<CObjectEntry>&) m_unk0x08).insert(
            ((std::vector<CObjectEntry>&) m_unk0x08).end(), 1, entry);
}
#pragma inline_depth()

// Walks the entries of the block and returns the first one whose dword at
// 0x00 is 1; NULL when the block is empty or none of them is. The entry size
// 0x34 comes from CObjectEntry. name guessed
// FUNCTION: GRACHTEN 0x00403490
CObjectEntry* CObjectList::FindActive() // name guessed
{
    for (CObjectEntry* pEntry = m_block.m_first; pEntry != m_block.m_last;
            ++pEntry) {
        if (pEntry->m_unk0x00 == 1) {
            return pEntry;
        }
    }
    return NULL;
}

// Walks the entries of the block and returns the first one whose pointer at
// 0x08 equals the argument; NULL when the block is empty or none of them is.
// Same shape as FindActive above, and the callers at 0x00444184 and 0x00444786
// push a pointer they got from elsewhere.
// name guessed
// FUNCTION: GRACHTEN 0x004034b0
CObjectEntry* CObjectList::FindEntry(unsigned long p_unk0x08) // name guessed
{
    for (CObjectEntry* pEntry = m_block.m_first; pEntry != m_block.m_last;
            ++pEntry) {
        if (pEntry->m_unk0x08 == p_unk0x08) {
            return pEntry;
        }
    }
    return NULL;
}

// The number of p_entry in the block, or -1 when it is not one of the
// entries: the caller at 0x004444c1 takes the entry it found through
// FindEntry and keeps its number. The block is read here as the std::vector
// it is in the original, the same cast AddEntry (0x004033e0) uses, because
// that is what makes the count come out as the signed division by the entry
// size 0x34 that the exe has. The entry pointer of the pass is written as
// `m_first + i' (a member read plus a running byte offset), not as `&v[i]':
// that is the one form that reloads the member the way the exe does.
// The test of the first pointer at the top of the loop is not written here;
// it comes with this way of reading the block (2026-12-02 probe: leaving it
// out of the source gives the test, writing it by hand gives it twice).
// name guessed
// FUNCTION: GRACHTEN 0x004034d0
long CObjectList::IndexOfEntry(CObjectEntry* p_entry) // name guessed
{
    for (unsigned long i = 0;
            i < ((std::vector<CObjectEntry>&) m_unk0x08).size(); i++) {
        if (m_block.m_first + i == p_entry) {
            return i;
        }
    }
    return -1;
}

// The boat each entry of the block drives: the kind at 0x00 says whether the
// entry is the player's boat (1) or a computer's (2). For those the pass makes
// a controller of the right kind, lets the computer's take the point this list
// keeps for it (through its vtable slot 0x0c), and hands the controller with
// the model source at 0x04 to the boat's constructor (0x00430be0). The boat
// then takes the place of whatever the entry held at 0x08; that assignment is
// the reference counted one of MERefPtr (0x0041b700 shape), so the entry that
// is replaced loses its reference and the new boat gets one. names guessed
// FUNCTION: GRACHTEN 0x00403520
void CObjectList::MakeBoats() // name guessed
{
    for (unsigned long i = 0;
            i < ((std::vector<CObjectEntry>&) m_unk0x08).size(); i++) {
        CController* pController;
        if (m_block.m_first[i].m_unk0x00 == 1) {
            pController = new CUserController;
        }
        else if (m_block.m_first[i].m_unk0x00 == 2) {
            pController = new CRacerAIController;
            CRacerAIController* pAI =
                    dynamic_cast<CRacerAIController*>(pController);
            if (pAI) {
                pAI->VTable0x0c(g_objectList.m_unk0x04->m_unk0x28);
            }
        }
        else {
            continue;
        }

        if (pController == NULL) {
            continue;
        }

        CBoatControl* pBoat = new CBoatControl(
                ((CEntrySource*) m_block.m_first[i].m_unk0x04)->m_unk0x48,
                pController);

        *((MERefPtr<MEReferencable>*) &m_block.m_first[i].m_unk0x08) =
                (MEReferencable*) pBoat;
    }
}

// Every entry drops the reference it holds through the pointer at 0x08: the
// count drops, the last one deletes the object through its virtual
// destructor and the pointer is cleared. That is ~CObjectEntry (0x004033b0)
// inlined once per entry; the block is read as the std::vector it is, the way
// IndexOfEntry (0x004034d0) does. The pointer local below is what keeps the
// address of the member in a register over the delete (docs/COMPILER.md).
// names guessed
// FUNCTION: GRACHTEN 0x00403700
void CObjectList::ReleaseEntries() // name guessed
{
    for (unsigned long i = 0;
            i < ((std::vector<CObjectEntry>&) m_unk0x08).size(); i++) {
        unsigned long* pRef = &m_block.m_first[i].m_unk0x08;
        if (*pRef) {
            ((MEReferencable*) *pRef)->Release();
            *pRef = NULL;
        }
    }
}

// The comparator the walk at 0x00403760 uses while it moves through the entry
// block: it swaps p_a and p_b when this returns true. An entry of the player's
// kind (the dword at 0x00 is 1, see FindActive) is never moved, the others
// come in the order of the float the boat at 0x08 keeps at 0x124, the larger
// one first.
// names guessed
// FUNCTION: GRACHTEN 0x00403b80
bool EntryLess(CObjectEntry* p_a, CObjectEntry* p_b)
{
    return (((CBoatControl*) p_a->m_unk0x08)->GetUnk0x124()
                    > ((CBoatControl*) p_b->m_unk0x08)->GetUnk0x124()
            || p_b->m_unk0x00 == 1)
        && p_a->m_unk0x00 != 1;
}

// Every entry that holds a boat switches that boat on: FUN_00432b30 (1) is
// what notes the game time the first time it sees a 1. The block is walked as
// the std::vector it is, the same way ReleaseEntries (0x00403700) walks it.
// names guessed
// FUNCTION: GRACHTEN 0x00403bc0
void CObjectList::SwitchOnBoats() // name guessed
{
    for (unsigned long i = 0;
            i < ((std::vector<CObjectEntry>&) m_unk0x08).size(); i++) {
        if (m_block.m_first[i].m_unk0x08) {
            ((CBoatControl*) m_block.m_first[i].m_unk0x08)->FUN_00432b30(true);
        }
    }
}

// Drops the two source objects, the same two deletes ~CObjectList (0x00403250)
// starts with, and then empties the entry block the way DropEntries
// (0x00403300) does: the same copy of a range over the block from the front
// (again a range that starts at the end of the block, so it copies nothing)
// and ~CObjectEntry (0x004033b0) over the entries that are left, and the store
// of the new end. The block keeps its storage here, unlike the destructor.
// The reference counted member at 0x08 again goes through the out-of-line
// MERefPtr::Clear (0x0041b700) and CRefHolder::AddRefHolder (0x00403f20).
// names guessed
// The copy loop below needs `#pragma inline_depth(0)' (as DropEntries does),
// and that pragma also turns the two deletes into a call to the scalar
// deleting destructor, which the original does not have: it calls the
// destructor and operator delete separately. They are written out here.
// What still differs (2026-12-02, best of five tries): the original loads
// pDst->m_unk0x08 (`mov ecx, [edi]') after the store to 0x04, ours one
// instruction earlier, and stores m_unk0x04 last instead of third; both are
// VC6 scheduling, the same two spots DropEntries (0x00403300) has.
#pragma inline_depth(0)

// FUNCTION: GRACHTEN 0x00403c10
void CObjectList::Reset() // name guessed
{
    CItemSource* pSource = m_unk0x00;
    if (pSource) {
        // The qualified calls: without the class name VC6 runs the scalar
        // deleting destructor instead, as it does for ~CObjectEntry in
        // DropEntries.
        pSource->CItemSource::~CItemSource();
        operator delete(pSource);
    }
    m_unk0x00 = NULL;

    CItemListSource* pListSource = m_unk0x04;
    if (pListSource) {
        pListSource->CItemListSource::~CItemListSource();
        operator delete(pListSource);
    }
    m_unk0x04 = NULL;

    CObjectEntry* pDst = m_block.m_first;
    CObjectEntry* pEnd = m_block.m_last;
    for (CObjectEntry* pSrc = m_block.m_last; pSrc != pEnd; ++pSrc) {
        pDst->m_unk0x00 = pSrc->m_unk0x00;
        pDst->m_unk0x04 = pSrc->m_unk0x04;
        if (pDst->m_unk0x08 != pSrc->m_unk0x08) {
            ((MERefPtr<MEReferencable>*) &pDst->m_unk0x08)->Clear();
            ((CRefHolder*) &pDst->m_unk0x08)->m_unk0x00 =
                ((CRefHolder*) &pSrc->m_unk0x08)->m_unk0x00;
            ((CRefHolder*) &pDst->m_unk0x08)->AddRefHolder();
        }
        pDst->m_unk0x0c[0] = pSrc->m_unk0x0c[0];
        pDst->m_unk0x0c[1] = pSrc->m_unk0x0c[1];
        pDst->m_unk0x0c[2] = pSrc->m_unk0x0c[2];
        pDst->m_unk0x0c[3] = pSrc->m_unk0x0c[3];
        pDst->m_unk0x0c[4] = pSrc->m_unk0x0c[4];
        pDst->m_unk0x0c[5] = pSrc->m_unk0x0c[5];
        pDst->m_unk0x0c[6] = pSrc->m_unk0x0c[6];
        pDst->m_unk0x0c[7] = pSrc->m_unk0x0c[7];
        pDst->m_unk0x0c[8] = pSrc->m_unk0x0c[8];
        pDst->m_unk0x0c[9] = pSrc->m_unk0x0c[9];
        ++pDst;
    }

    CObjectEntry* pLast = m_block.m_last;
    for (CObjectEntry* pEntry = pDst; pEntry != pLast; ++pEntry) {
        // The qualified call, as in DropEntries: without the class name VC6
        // runs the scalar deleting destructor instead.
        pEntry->CObjectEntry::~CObjectEntry();
    }

    m_block.m_last = pDst;
}

#pragma inline_depth()

// The name of the thing this list makes boats for. The two functions here read
// the global at its address instead of through `this'; that is what the exe
// does, so it is written out here. names guessed
//
// The name is compared the way the audio manager normalizes its names
// (MEAudioSource's constructor, 0x00474120): lower case, '/' turned into '\\'.
// The compare itself is the wide-byte one, _mbscmp.
// FUNCTION: GRACHTEN 0x00403d00
bool CObjectList::SetItemSource(const char* p_name) // name guessed
{
    bool bChanged = true;

    if (g_objectList.m_unk0x00) {
        CString strOld(g_objectList.m_unk0x00->m_unk0x00);
        CString strNew(p_name);

        strOld.MakeLower();
        strNew.MakeLower();
        strOld.Replace('/', '\\');
        strNew.Replace('/', '\\');
        bChanged = _mbscmp((const unsigned char*) (LPCTSTR) strOld,
                (const unsigned char*) (LPCTSTR) strNew) != 0;
    }

    if (bChanged) {
        delete g_objectList.m_unk0x00;
        g_objectList.m_unk0x00 = new CItemSource(p_name);
    }

    return bChanged;
}

// The list source of the same record: the old one is dropped without the
// pointer being cleared first, and the new one takes its place. Unlike
// SetItemSource above this is done whether or not there was a source.
// name guessed
// FUNCTION: GRACHTEN 0x00403e10
void CObjectList::SetListSource(const char* p_name) // name guessed
{
    delete g_objectList.m_unk0x04;
    g_objectList.m_unk0x04 = new CItemListSource(p_name);
}

// The two sources of one record of the loader: the name of the item source at
// 0x3c and the list source at 0x40. The step this adds to the loading total is
// 0.04 when the item source was replaced and 1.0 when the name was the one it
// already had.
// names guessed
// What still differs (2026-12-03, best of five tries): the original picks the
// step with the FPU - `je / fld [0.04] / jmp / fld [1.0] / fstp [g_loadStep]' -
// where our build stores the two values as immediates (`mov [g_loadStep],
// 0x3d23d70a; jne; mov [g_loadStep], 0x3f800000'). Named `static const float'
// constants instead of literals make it two `mov reg, [const]' copies (74.51%),
// an if/else does the same, and a pointer, a reference, a template, a local
// float, an array of the two floats and inlined float-returning helpers all
// fold back to the immediates (build/night_probe_step*.cpp). Only a `return'
// of a float literal makes VC6 load a constant pool entry (`fld [const]'), so
// the original's step is most likely the value of a helper that returned it;
// that helper is not known.
// FUNCTION: GRACHTEN 0x00403e90
void CObjectList::SetSources(unsigned long p_unk) // name guessed
{
    if (p_unk) {
        g_loadStep = SetItemSource(*(const char**) (p_unk + 0x3c)) ? 0.04f : 1.0f;
        SetListSource(*(const char**) (p_unk + 0x40));
        g_loadTotal += g_loadStep;
    }
}

// The entry's assignment. It keeps one reference through the pointer at
// 0x08, so the reference the target held is dropped before the new one is
// taken; the dwords at 0x0c to 0x30 travel as they are. The exe has this
// copy at 0x004042e0 and the vector's algorithms call it.
// names guessed
// FUNCTION: GRACHTEN 0x004042e0
CObjectEntry& CObjectEntry::operator=(const CObjectEntry& p_other)
{
    m_unk0x00 = p_other.m_unk0x00;
    m_unk0x04 = p_other.m_unk0x04;
    if (m_unk0x08 != p_other.m_unk0x08) {
        if (m_unk0x08) {
            ((MEReferencable*) m_unk0x08)->Release();
            m_unk0x08 = 0;
        }
        m_unk0x08 = p_other.m_unk0x08;
        if (m_unk0x08) {
            ((MEReferencable*) m_unk0x08)->AddRef();
        }
    }
    // The exe copies these ten dwords one at a time at fixed offsets; a loop
    // over the array gives a strength-reduced copy through a running pointer.
    m_unk0x0c[0] = p_other.m_unk0x0c[0];
    m_unk0x0c[1] = p_other.m_unk0x0c[1];
    m_unk0x0c[2] = p_other.m_unk0x0c[2];
    m_unk0x0c[3] = p_other.m_unk0x0c[3];
    m_unk0x0c[4] = p_other.m_unk0x0c[4];
    m_unk0x0c[5] = p_other.m_unk0x0c[5];
    m_unk0x0c[6] = p_other.m_unk0x0c[6];
    m_unk0x0c[7] = p_other.m_unk0x0c[7];
    m_unk0x0c[8] = p_other.m_unk0x0c[8];
    m_unk0x0c[9] = p_other.m_unk0x0c[9];
    return *this;
}

// The constructor of the object at 0x00; its body is not decompiled yet, only
// the CString at 0x00 it starts with (through 0x004d711d) and the calls
// SetItemSource (0x00403d00) and 0x00429040 make.
// name guessed
// STUB: GRACHTEN 0x0040e620
CItemSource::CItemSource(const char* p_name) : m_unk0x00(p_name)
{
    // The exe keeps one copy of the entry block's vector destructor
    // (0x00403ee0) and nothing in it calls it. Until a real vector member is
    // decompiled, this call on a zeroed block of memory (which frees nothing)
    // is what keeps that one copy in the build; inline_depth(0) stops it being
    // expanded away here.
#pragma inline_depth(0)
    unsigned long rgEmpty[4] = { 0, 0, 0, 0 };
    ((CEntryVector*) rgEmpty)->CEntryVector::~CEntryVector();
#pragma inline_depth()
    // TODO
}

// The destructor of the object at 0x00; its body is not decompiled yet, only
// the call ~CObjectList makes.
// STUB: GRACHTEN 0x0040e880
CItemSource::~CItemSource()
{
    // TODO
}

// The entry of the control made from this source, or NULL when the source has
// none. name guessed
// FUNCTION: GRACHTEN 0x0040f030
CItemSourceEntry* CItemSource::FindControl(MEControl* p_control) // name guessed
{
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        if (entry->m_unk0x40 == p_control) {
            return entry;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x0040f100
void CItemSource::RemoveControl(MEControl* p_control) // name guessed
{
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        if (entry->m_unk0x40 == p_control) {
            m_unk0x08->FUN_0044b070((undefined4) p_control);
            ((MEContainerControl*)m_unk0x04)->RemoveChild(p_control);
            m_unk0x38.erase(entry);
            return;
        }
    }
}

// FUNCTION: GRACHTEN 0x0040f210
void CItemSource::FUN_0040f210()
{
    if (m_unk0x08) {
        m_unk0x08->VTable0x3c(1);
    }
}

// Switches the ambient sounds of the source on or off. name guessed
// FUNCTION: GRACHTEN 0x0040f220
void CItemSource::EnableAmbientSounds(bool p_enable)
{
    for (CItemSourceEntry* entry = m_unk0x38.begin(); entry != m_unk0x38.end(); entry++) {
        CAmbientSoundControl* control = dynamic_cast<CAmbientSoundControl*>((MEControl*) entry->m_unk0x40);
        if (control) {
            control->m_unk0xb8 = p_enable;
            if (control->m_sound) {
                if (p_enable) {
                    control->m_sound->VTable0x1c(false);
                }
                else {
                    control->m_sound->VTable0x24();
                }
            }
        }
    }
}

// 69.14%: the original keeps -y on the FPU stack for both corners and passes
// x through a float temporary.
// FUNCTION: GRACHTEN 0x00411080
METransform CItemListPoint::GetTransform() const
{
    METransform result;
    result.m_unk0x00[0] = -m_unk0x08.m_y;
    result.m_unk0x00[1] = 0.0f;
    result.m_unk0x00[2] = -m_unk0x08.m_x;
    result.m_unk0x00[4] = 0.0f;
    result.m_unk0x00[5] = 1.0f;
    result.m_unk0x00[6] = 0.0f;
    result.m_unk0x00[8] = m_unk0x08.m_x;
    result.m_unk0x00[9] = 0.0f;
    result.m_unk0x00[10] = -m_unk0x08.m_y;
    result.SetPosition(MEVector3(m_unk0x00.m_x, 0.0f, m_unk0x00.m_y));
    return result;
}

// The constructor of the object at 0x04; its body is not decompiled yet, only
// the CString at 0x00 it starts with and the call SetListSource (0x00403e10)
// and 0x00429cd0 make. name guessed
// STUB: GRACHTEN 0x00411340
CItemListSource::CItemListSource(const char* p_name) : m_unk0x00(p_name)
{
    // TODO
}

// The destructor of the object at 0x04; its body is not decompiled yet.
// STUB: GRACHTEN 0x00411620
CItemListSource::~CItemListSource()
{
    // TODO
}

// True when p_control is one of the controls of the vector at 0x64. name guessed
// FUNCTION: GRACHTEN 0x00411d00
bool CItemListSource::FUN_00411d00(MEControl* p_control)
{
    for (std::vector<MEControl*>::iterator p = m_unk0x64.begin(); p != m_unk0x64.end(); p++) {
        if (*p == p_control) {
            return true;
        }
    }
    return false;
}

// Nothing decompiled calls back() of the vector<CString> at 0x2c of
// CItemListSource yet; its only call sits in the stubbed
// CLevelEditor::VTable0x14. Taking the member's address instantiates the
// out-of-line copy the original obj kept (docs/COMPILER.md). Delete this
// holder once that method is decompiled.
static CString& (std::vector<CString>::*const g_listSourceBack)() =
    &std::vector<CString>::back;

// Looks like the compiler's `scalar deleting destructor', but the destructor
// it calls stores no vtable pointer, so the class is not polymorphic. The
// shape is reproduced with an explicit helper and operator delete.
// name guessed
// FUNCTION: GRACHTEN 0x004247d0
void* CItemListSource::Delete(int p_flags) // name guessed
{
    this->CItemListSource::~CItemListSource();
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}
