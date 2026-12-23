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

#include <math.h>
#include <mbstring.h> // _mbscmp (0x004b6e4a)

namespace std {
// Both insert and ~CEntryVector call ~CObjectEntry for each old entry.
// Calling it directly here leaves enough inline budget for the last fill
// in insert to expand the reference assignment. Parameter names guessed.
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

DECOMP_SIZE_ASSERT(CRaceProgress, 0x20)
DECOMP_SIZE_ASSERT(CObjectEntry, 0x34)
DECOMP_SIZE_ASSERT(CObjectList, 0x18)
DECOMP_SIZE_ASSERT(CEntryBlock, 0x0c)
DECOMP_SIZE_ASSERT(CItemSource, 0x58)
DECOMP_SIZE_ASSERT(CItemListSource, 0x84)
DECOMP_SIZE_ASSERT(CItemSourceRef, 0x04)
DECOMP_SIZE_ASSERT(CItemSourceEntry, 0x44)
DECOMP_SIZE_ASSERT(CEntryVector, 0x10)

// The linker folded the empty virtuals into this copy, just before the
// object list initializer in the original.
// FUNCTION: GRACHTEN 0x00403030
void MEControl::VTable0x08()
{
}

// The one instance; the exe builds it before main through the global
// initializer at 0x00403100. name guessed
// GLOBAL: GRACHTEN 0x0051fc78
CObjectList g_objectList;

// Finished boats are ordered by their total time. Until then the number
// of laps, the next waypoint and the distance to it decide the order.
// Equal times and equal distances leave the boats in place. Names guessed.
// FUNCTION: GRACHTEN 0x00403130
bool SortItemLess(CObjectEntry* p_a, CObjectEntry* p_b)
{
    if (p_a->m_race.m_laps > p_b->m_race.m_laps) {
        return true;
    }
    if (p_a->m_race.m_laps == p_b->m_race.m_laps) {
        CItemListSource* source = g_objectList.m_unk0x04; // name guessed
        if (p_a->m_race.m_laps == source->m_unk0x04) {
            if (p_a->m_race.m_raceTime < p_b->m_race.m_raceTime) {
                return true;
            }
        }
        else if (p_a->m_race.m_waypoint > p_b->m_race.m_waypoint) {
            return true;
        }
        else if (p_a->m_race.m_waypoint == p_b->m_race.m_waypoint) {
            const MEVector2& mark = source->m_waypoints[p_a->m_race.m_waypoint]->m_position; // name guessed
            MEVector2 point; // name guessed
            point.m_x = mark.m_x;
            point.m_y = mark.m_y;

            MEVector3 a = p_a->m_unk0x08.m_ptr->m_matrix.GetPosition(); // name guessed
            MEVector2 deltaA = MEVector2(a.m_x, a.m_z) - point; // name guessed
            MEVector3 b = p_b->m_unk0x08.m_ptr->m_matrix.GetPosition(); // name guessed
            MEVector2 deltaB = MEVector2(b.m_x, b.m_z) - point; // name guessed
            if (deltaA.Length() < deltaB.Length()) {
                return true;
            }
        }
    }
    return false;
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
        MERefPtr<MEControl>& destination = pDst->m_unk0x08; // name guessed
        if (destination.m_ptr != pSrc->m_unk0x08.m_ptr) {
            destination.Clear();
            destination.m_ptr = pSrc->m_unk0x08.m_ptr;
            destination.AddRefHolder();
        }
        pDst->m_unk0x0c[0] = pSrc->m_unk0x0c[0];
        pDst->m_unk0x0c[1] = pSrc->m_unk0x0c[1];
        pDst->m_unk0x0c[2] = pSrc->m_unk0x0c[2];
        pDst->m_unk0x0c[3] = pSrc->m_unk0x0c[3];
        pDst->m_unk0x0c[4] = pSrc->m_unk0x0c[4];
        pDst->m_unk0x0c[5] = pSrc->m_unk0x0c[5];
        pDst->m_unk0x0c[6] = pSrc->m_unk0x0c[6];
        pDst->m_unk0x0c[7] = pSrc->m_unk0x0c[7];
        pDst->m_position = pSrc->m_position;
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
        if ((unsigned long) pEntry->m_unk0x08.m_ptr == p_unk0x08) {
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

        // CGrachtenApp::FUN_00406000 takes the entries from m_characters.
        CBoatControl* pBoat = new CBoatControl(
            ((CGameInfoWide*) entries[i].m_unk0x04)->m_unk0x48, pController);
        entries[i].m_unk0x08 = pBoat;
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
        MEControl** pRef = &m_block.m_first[i].m_unk0x08.m_ptr;
        if (*pRef) {
            (*pRef)->Release();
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

// As in the level editor, the two matrix setters here are inlined.
// Names guessed.
static inline void SetBoatMatrix(MEControl* p_control, const METransform& p_matrix)
{
    p_control->m_matrix = p_matrix;
}

// Assign the boats their starting positions in order, wrapping around if
// there are fewer starting points than boats. GetEntry keeps the comparator
// and swap out of line and reloads the boat after each call. Names guessed.
// FUNCTION: GRACHTEN 0x00403760
void CObjectList::StartRace() // name guessed
{
    CItemListPoint* pPoint; // name guessed
    if (m_unk0x04) {
        pPoint = m_unk0x04->m_unk0x08.begin();
    }

    if (g_objectList.FindActive() && g_objectList.FindActive()->m_unk0x08.m_ptr) {
        CUserController* pController = new CUserController;
        ((CBoatControl*) g_objectList.FindActive()->m_unk0x08.m_ptr)->SetController(pController);
    }

    SortObjectEntries(m_block.m_first, m_block.m_last, EntryLess);

    for (unsigned long i = 0;
            i < ((std::vector<CObjectEntry>&) m_unk0x08).size(); i++) {
        GetEntry(i).m_race.m_laps = 0;
        GetEntry(i).m_race.m_lapTime = 0.0f;
        GetEntry(i).m_race.m_lastLap = 2400.0f;
        GetEntry(i).m_race.m_bestLap = 2400.0f;
        GetEntry(i).m_race.m_waypoint = 0;
        GetEntry(i).m_race.m_unk0x14 = 0.0f;
        GetEntry(i).m_race.m_raceTime = 0.0f;
        GetEntry(i).m_position = MEVector2(0.0f, 0.0f);

        if (GetEntry(i).m_unk0x08.m_ptr) {
            SetBoatMatrix(GetEntry(i).m_unk0x08, METransform());
            GetEntry(i).m_unk0x08->m_unk0x94 = MEVector3(0.0f, 0.0f, 0.0f);
            MENavigator* navigator = GetEntry(i).m_unk0x08->m_navigator; // name guessed
            MEPhysicsNavigator* pPhysics = dynamic_cast<MEPhysicsNavigator*>(navigator);
            if (pPhysics) {
                pPhysics->m_unk0x90 = MEVector3(0.0f, 0.0f, 0.0f);
                *(CThreeDwords*) &pPhysics->m_spin = CThreeDwords();
            }
            ((CBoatControl*) GetEntry(i).m_unk0x08.m_ptr)->FUN_00432b30(false);
            ((CBoatControl*) GetEntry(i).m_unk0x08.m_ptr)->SetUnk0xd0(NULL);

            if (m_unk0x04 && m_unk0x04->m_unk0x08.size() != 0) {
                SetBoatMatrix(GetEntry(i).m_unk0x08, METransform(MEVector3(0.0f, 0.0f, 0.0f)) * pPoint->GetTransform());
                MEVector3 position = pPoint->GetTransform().GetPosition(); // name guessed
                GetEntry(i).m_position = MEVector2(position.m_x, position.m_z);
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
    return (((CBoatControl*) p_a->m_unk0x08.m_ptr)->GetUnk0x124()
                    > ((CBoatControl*) p_b->m_unk0x08.m_ptr)->GetUnk0x124()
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
        if (m_block.m_first[i].m_unk0x08.m_ptr) {
            ((CBoatControl*) m_block.m_first[i].m_unk0x08.m_ptr)->FUN_00432b30(true);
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
        MERefPtr<MEControl>& destination = pDst->m_unk0x08; // name guessed
        if (destination.m_ptr != pSrc->m_unk0x08.m_ptr) {
            destination.Clear();
            destination.m_ptr = pSrc->m_unk0x08.m_ptr;
            destination.AddRefHolder();
        }
        pDst->m_unk0x0c[0] = pSrc->m_unk0x0c[0];
        pDst->m_unk0x0c[1] = pSrc->m_unk0x0c[1];
        pDst->m_unk0x0c[2] = pSrc->m_unk0x0c[2];
        pDst->m_unk0x0c[3] = pSrc->m_unk0x0c[3];
        pDst->m_unk0x0c[4] = pSrc->m_unk0x0c[4];
        pDst->m_unk0x0c[5] = pSrc->m_unk0x0c[5];
        pDst->m_unk0x0c[6] = pSrc->m_unk0x0c[6];
        pDst->m_unk0x0c[7] = pSrc->m_unk0x0c[7];
        pDst->m_position = pSrc->m_position;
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
