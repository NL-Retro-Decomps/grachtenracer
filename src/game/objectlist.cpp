#include "objectlist.h"

#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "aicontroller.h" // CUserController, CRacerAIController
#include "ambientsoundcontrol.h"
#include "boatcontrol.h" // CBoatControl's constructor (0x00430be0)
#include "engine/menavigator.h" // MEPhysicsNavigator
#include "engine/methreedwords.h"
#include "gameinfo.h" // KeyDefaults: the byte at 0x08 is read from one of these
#include "grachtenapp.h" // theApp: the loading step and total
#include "level.h"
#include "waterarea.h" // the waypoints
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <math.h>
#include <mbstring.h> // _mbscmp (0x004b6e4a)

namespace std {
// Both insert and ~CEntryVector call ~CObjectEntry for each old entry.
// Calling it directly here leaves enough inline budget for the last fill
// in insert to expand ReplaceEntryRef. Parameter names guessed.
#pragma inline_depth(0)
template <>
inline void vector<CObjectEntry>::_Destroy(iterator p_first, iterator p_last)
{
    for (; p_first != p_last; ++p_first) {
        p_first->CObjectEntry::~CObjectEntry();
    }
}
#pragma inline_depth()
}

DECOMP_SIZE_ASSERT(CObjectEntry, 0x34)
DECOMP_SIZE_ASSERT(CObjectList, 0x18)
DECOMP_SIZE_ASSERT(CEntryBlock, 0x0c)
DECOMP_SIZE_ASSERT(CSortItem, 0x3c)
DECOMP_SIZE_ASSERT(CItemSource, 0x58)
DECOMP_SIZE_ASSERT(CItemListSource, 0x84)
DECOMP_SIZE_ASSERT(CItemSourceEntry, 0x44)
DECOMP_SIZE_ASSERT(CEntryVector, 0x10)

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
        unsigned long& destination = pDst->m_unk0x08; // name guessed
        if (destination != pSrc->m_unk0x08) {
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
// (one entry, at the end) sits at 0x00403f30; push_back keeps it a call here,
// because the entry has a destructor (docs/COMPILER.md). names guessed
// FUNCTION: GRACHTEN 0x004033e0
void CObjectList::AddEntry(unsigned long p_unk0x00, unsigned long p_unk0x04) // name guessed
{
    if (p_unk0x04 == 0) {
        return;
    }

    ((std::vector<CObjectEntry>&) m_unk0x08).push_back(CObjectEntry(p_unk0x00, p_unk0x04));
}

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
        std::vector<CObjectEntry>& entries = (std::vector<CObjectEntry>&) m_unk0x08; // name guessed
        if (entries[i].m_unk0x00 == 1) {
            pController = new CUserController;
        }
        else if (entries[i].m_unk0x00 == 2) {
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
                (const char*) ((CEntrySource*) entries[i].m_unk0x04)->m_unk0x48,
                pController);

        *((MERefPtr<MEReferencable>*) &entries[i].m_unk0x08) =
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

bool EntryLess(CObjectEntry* p_a, CObjectEntry* p_b); // 0x00403b80, below

// A cocktail sort, as the draw list's (0x0047bc70) and the container's
// (0x0047db00): up and down the block, each pass ending where the last swap
// was made. StartRace inlines it; its share of the budget is small, so the
// comparator and the swap (0x00404370) stay calls. names guessed
inline void SortObjectEntries(CObjectEntry* p_first, CObjectEntry* p_last, bool (*p_less)(CObjectEntry*, CObjectEntry*))
{
    if (p_last - p_first > 1) {
        CObjectEntry* low = p_first;      // name guessed
        CObjectEntry* high = p_last - 1;  // name guessed
        CObjectEntry* end = p_last - 1;   // name guessed
        while (low < high) {
            CObjectEntry* lastSwap = NULL; // name guessed
            CObjectEntry* it;              // name guessed
            for (it = low; it < high; it++) {
                if (p_less(it + 1, it)) {
                    std::swap(it[0], it[1]);
                    lastSwap = it;
                }
            }
            high = lastSwap;
            lastSwap = end;
            for (it = high; it > low; it--) {
                if (p_less(it, it - 1)) {
                    std::swap(it[-1], it[0]);
                    lastSwap = it;
                }
            }
            low = lastSwap;
        }
    }
}

// 53.9%: the calls are the exe's; `this' and the start point sit in other
// registers and stack slots. GetEntry keeps the sort's share small: each use
// is a free inline site that counts in VC6's budget, and with the entries
// indexed directly the comparator was inlined.
// FUNCTION: GRACHTEN 0x00403760
void CObjectList::StartRace() // name guessed
{
    CItemListPoint* pPoint; // name guessed
    if (m_unk0x04) {
        pPoint = m_unk0x04->m_unk0x08.begin();
    }

    if (g_objectList.FindActive() && g_objectList.FindActive()->m_unk0x08) {
        CUserController* pController = new CUserController;
        ((CBoatControl*) g_objectList.FindActive()->m_unk0x08)->SetController(pController);
    }

    SortObjectEntries(m_block.m_first, m_block.m_last, EntryLess);

    for (unsigned long i = 0;
            i < ((std::vector<CObjectEntry>&) m_unk0x08).size(); i++) {
        GetEntry(i).m_unk0x0c[0] = 0;
        GetEntry(i).m_unk0x0c[1] = 0;
        *(float*) &GetEntry(i).m_unk0x0c[2] = 2400.0f;
        *(float*) &GetEntry(i).m_unk0x0c[3] = 2400.0f;
        GetEntry(i).m_unk0x0c[4] = 0;
        GetEntry(i).m_unk0x0c[5] = 0;
        GetEntry(i).m_unk0x0c[6] = 0;
        *(MEVector2*) &GetEntry(i).m_unk0x0c[8] = MEVector2(0.0f, 0.0f);

        if (GetEntry(i).m_unk0x08) {
            CBoatControl* pBoat = (CBoatControl*) GetEntry(i).m_unk0x08;
            pBoat->m_matrix = METransform();
            pBoat->m_unk0x94 = MEVector3(0.0f, 0.0f, 0.0f);
            MEPhysicsNavigator* pPhysics = dynamic_cast<MEPhysicsNavigator*>(pBoat->m_navigator);
            if (pPhysics) {
                pPhysics->m_unk0x90 = MEVector3(0.0f, 0.0f, 0.0f);
                *(CThreeDwords*) &pPhysics->m_spin = CThreeDwords();
            }
            pBoat->FUN_00432b30(false);
            pBoat->SetUnk0xd0(NULL);

            if (m_unk0x04 && m_unk0x04->m_unk0x08.size() != 0) {
                pBoat->m_matrix = METransform(MEVector3(0.0f, 0.0f, 0.0f)) * pPoint->GetTransform();
                METransform transform = pPoint->GetTransform(); // name guessed
                *(MEVector2*) &GetEntry(i).m_unk0x0c[8] = MEVector2(transform.Get(0, 3), transform.Get(2, 3));
                pPoint++;
                if (pPoint == m_unk0x04->m_unk0x08.end()) {
                    pPoint = m_unk0x04->m_unk0x08.begin();
                }
            }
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
    CItemListSource*& listSource = m_unk0x04; // name guessed
    CItemListSource* pListSource = listSource;
    m_unk0x00 = NULL;

    if (pListSource) {
        pListSource->CItemListSource::~CItemListSource();
        operator delete(pListSource);
    }
    listSource = NULL;

    CObjectEntry* pDst = m_block.m_first;
    CObjectEntry* pEnd = m_block.m_last;
    for (CObjectEntry* pSrc = m_block.m_last; pSrc != pEnd; ++pSrc) {
        pDst->m_unk0x00 = pSrc->m_unk0x00;
        pDst->m_unk0x04 = pSrc->m_unk0x04;
        unsigned long& destination = pDst->m_unk0x08; // name guessed
        if (destination != pSrc->m_unk0x08) {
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

        strOld.MakeUpper();
        strNew.MakeUpper();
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
// step with the FPU - `je / fld [0.04] / jmp / fld [1.0] / fstp [theApp + 0x164]' -
// where our build stores the two values as immediates (`mov [theApp + 0x164],
// 0x3d23d70a; jne; mov [theApp + 0x164], 0x3f800000'). Named `static const float'
// constants instead of literals make it two `mov reg, [const]' copies (74.51%),
// an if/else does the same, and a pointer, a reference, a template, a local
// float, an array of the two floats and inlined float-returning helpers all
// fold back to the immediates (build/night_probe_step*.cpp). Only a `return'
// of a float literal makes VC6 load a constant pool entry (`fld [const]'), so
// the original's step is most likely the value of a helper that returned it;
// that helper is not known.
// Sets the share of the loading bar the next step fills. name guessed
static inline void SetLoadStep(float p_step)
{
    theApp.m_loadStep = p_step;
}

// FUNCTION: GRACHTEN 0x00403e90
void CObjectList::SetSources(unsigned long p_unk) // name guessed
{
    if (p_unk) {
        SetLoadStep(SetItemSource(*(const CString*) (p_unk + 0x3c)) ? 0.04f : 1.0f);
        SetListSource(*(const CString*) (p_unk + 0x40));
        theApp.m_loadTotal += theApp.m_loadStep;
    }
}

// The caller has already checked that the references differ. Read the
// new pointer after dropping the old one, as MERefPtr does. names guessed
static inline void ReplaceEntryRef(MERefPtr<MEReferencable>& p_ref, const MERefPtr<MEReferencable>& p_other)
{
    p_ref.Clear();
    p_ref.m_ptr = p_other.m_ptr;
    p_ref.AddRefHolder();
}

// The swap in StartRace (0x00404370) inlines both assignments. Keeping
// the comparison here and the replacement together leaves Clear and
// AddRefHolder as calls in the second one. The final two dwords are the
// X/Z position that StartRace writes and the race uses for crossing a
// waypoint. Copying them as one MEVector2 gives the swap's store order.
// The last fill in vector::insert (0x00403f30) also calls Clear and
// AddRefHolder separately. names guessed
// FUNCTION: GRACHTEN 0x004042e0
inline CObjectEntry& CObjectEntry::operator=(const CObjectEntry& p_other)
{
    m_unk0x00 = p_other.m_unk0x00;
    m_unk0x04 = p_other.m_unk0x04;
    MERefPtr<MEReferencable>& ref = *(MERefPtr<MEReferencable>*) &m_unk0x08; // name guessed
    const MERefPtr<MEReferencable>& otherRef = *(const MERefPtr<MEReferencable>*) &p_other.m_unk0x08; // name guessed
    if (ref.m_ptr != otherRef.m_ptr) {
        ReplaceEntryRef(ref, otherRef);
    }
    m_unk0x0c[0] = p_other.m_unk0x0c[0];
    m_unk0x0c[1] = p_other.m_unk0x0c[1];
    m_unk0x0c[2] = p_other.m_unk0x0c[2];
    m_unk0x0c[3] = p_other.m_unk0x0c[3];
    m_unk0x0c[4] = p_other.m_unk0x0c[4];
    m_unk0x0c[5] = p_other.m_unk0x0c[5];
    m_unk0x0c[6] = p_other.m_unk0x0c[6];
    m_unk0x0c[7] = p_other.m_unk0x0c[7];
    *(MEVector2*) &m_unk0x0c[8] = *(const MEVector2*) &p_other.m_unk0x0c[8];
    return *this;
}

// The holders below are not in the exe, names guessed. The exe keeps these
// vector members out of line (the entry vector's _Destroy, size, _Ucopy and
// _Ufill at 0x00410280 to 0x00410320, the point vector's _Ucopy and _Ufill at
// 0x00410350 and 0x00410390, and the two std::_Construct the loops call at
// 0x00410510 and 0x004105a0), and the loader's insert into the entry vector
// (0x00410090) with the copies it calls; the functions that call them are
// not decompiled yet. The Keep functions below call the members with the inline
// depth turned off, which keeps the calls as calls and VC6 emits what it
// calls; the derived classes are
// only there so the protected _Destroy/_Ucopy/_Ufill can be named. The two
// std::_Construct pointers take the address of the instantiation, which VC6
// does not inline either (docs/COMPILER.md). Delete all of it once the
// callers are decompiled.
struct CItemSourceVectorHolder : std::vector<CItemSourceEntry> {
    static void Keep(); // name guessed
};

struct CPointVectorHolder : std::vector<MEVector3> {
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CItemSourceVectorHolder::Keep() // name guessed
{
    CItemSourceVectorHolder v;
    v._Destroy(v.begin(), v.end());
    v._Ucopy(v.begin(), v.end(), v.begin());
    v._Ufill(v.begin(), 0, *v.begin());
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
    }
    v.insert(v.end(), *v.begin());
}

void CPointVectorHolder::Keep() // name guessed
{
    CPointVectorHolder v;
    v._Ucopy(v.begin(), v.end(), v.begin());
    v._Ufill(v.begin(), 0, *v.begin());
}
#pragma inline_depth()

static void (*const g_constructEntry)(CItemSourceEntry*, const CItemSourceEntry&) =
    &std::_Construct<CItemSourceEntry, CItemSourceEntry>;

static void (*const g_constructPoint)(MEVector3*, const MEVector3&) =
    &std::_Construct<MEVector3, MEVector3>;
