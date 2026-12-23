// The class of the object at 0x0051fc78 and the entries it keeps. The exe has
// no RTTI for them and never names them: every name here is a guess.

#ifndef OBJECTLIST_H
#define OBJECTLIST_H

#include "decomp.h"
#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "engine/me3dapi.h" // MEVector2
#include "engine/metransform.h"
#include "engine/mecontrol.h" // MELightControl, for the MERefPtr at 0x4c

class CWaterControl;
class CLevel;
class CCanalBounds;
class CBridgeBounds;
class MEControl;
struct CPathNode;
class CWaterArea;
class CPickUpControl;
class MELensFlareControl;
class MEActuator;
class MEGravityActuator;
class CWaterActuator;

#include <vector>

// CRaceModule advances these times until the boat finishes. StartRace
// resets everything except the championship points. Names guessed.
struct CRaceProgress { // SIZE 0x20, name guessed
    long m_laps;      // 0x00, completed laps, name guessed
    float m_lapTime;  // 0x04, name guessed
    float m_lastLap;  // 0x08, name guessed
    float m_bestLap;  // 0x0c, name guessed
    long m_waypoint;  // 0x10, index of the next waypoint, name guessed
    float m_unk0x14;  // 0x14, advances with the total time
    float m_raceTime; // 0x18, name guessed
    int m_points;     // 0x1c, name guessed
};

// The race sorts this same list at CObjectList + 0x0c. A step of 0x34
// takes the address of the reference at 0x08 to the next one at 0x3c.
// Name guessed.
class CObjectEntry { // SIZE 0x34
public:
    // FUNCTION: GRACHTEN 0x004033b0
    ~CObjectEntry() {}

    // AddEntry leaves the lap fields for StartRace. The assignment to the
    // smart pointer in the body gives VC6 the unwind state for the insert.
    // Names guessed.
    CObjectEntry(unsigned long p_unk0x00, unsigned long p_unk0x04) : m_position(0.0f, 0.0f)
    {
        m_unk0x00 = p_unk0x00;
        m_unk0x04 = p_unk0x04;
        m_unk0x08 = NULL;
        m_race.m_points = 0;
    }

    // The entry holds one reference through the pointer at 0x08, so the
    // members VC6 writes for it are not plain copies: the copy that
    // std::_Construct makes (0x00404270, called by the block's insert) hands
    // over the pointer and gives the new entry a reference of its own, and
    // the assignment the insert makes (CObjectEntry::operator=, 0x004042e0)
    // drops the old reference before taking the new one. The dwords at 0x0c
    // to 0x30 travel as they are. names guessed
    CObjectEntry(const CObjectEntry& p_other) :
        m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04), m_unk0x08(p_other.m_unk0x08)
    {
        // The copy in _Construct uses fixed offsets for these eight words.
        m_unk0x0c[0] = p_other.m_unk0x0c[0];
        m_unk0x0c[1] = p_other.m_unk0x0c[1];
        m_unk0x0c[2] = p_other.m_unk0x0c[2];
        m_unk0x0c[3] = p_other.m_unk0x0c[3];
        m_unk0x0c[4] = p_other.m_unk0x0c[4];
        m_unk0x0c[5] = p_other.m_unk0x0c[5];
        m_unk0x0c[6] = p_other.m_unk0x0c[6];
        m_unk0x0c[7] = p_other.m_unk0x0c[7];
        m_position = p_other.m_position;
    }

    // The vector insert calls this. The sorts inline it in different ways.
    // Copy the X/Z position as a pair so that std::swap uses the same stores.
    // FUNCTION: GRACHTEN 0x004042e0
    CObjectEntry& operator=(const CObjectEntry& p_other)
    {
        m_unk0x00 = p_other.m_unk0x00;
        m_unk0x04 = p_other.m_unk0x04;
        m_unk0x08 = p_other.m_unk0x08;
        m_unk0x0c[0] = p_other.m_unk0x0c[0];
        m_unk0x0c[1] = p_other.m_unk0x0c[1];
        m_unk0x0c[2] = p_other.m_unk0x0c[2];
        m_unk0x0c[3] = p_other.m_unk0x0c[3];
        m_unk0x0c[4] = p_other.m_unk0x0c[4];
        m_unk0x0c[5] = p_other.m_unk0x0c[5];
        m_unk0x0c[6] = p_other.m_unk0x0c[6];
        m_unk0x0c[7] = p_other.m_unk0x0c[7];
        m_position = p_other.m_position;
        return *this;
    }

    unsigned long m_unk0x00; // 0x00, compared with 1 by 0x00403490
    unsigned long m_unk0x04; // 0x04, character record read by MakeBoats, name guessed
    MERefPtr<MEControl> m_unk0x08; // 0x08, the boat from MakeBoats searched for by FindEntry
    // The entry copies move whole words, including before StartRace has
    // set the times. Copying the struct as a whole produces rep movsd.
    union {
        CRaceProgress m_race; // 0x0c, name guessed
        unsigned long m_unk0x0c[8];
    };
    MEVector2 m_position; // 0x2c, last X/Z used for waypoint crossings, name guessed
};

// The race start (CObjectList::StartRace, 0x00403760) swaps two entries
// through it while it sorts them.
// TEMPLATE: GRACHTEN 0x00404370
// ?swap@std@@YAXAAVCObjectEntry@@0@Z

// A block of entries written the way the original has it: the 0x10 bytes of a
// std::vector of CObjectEntry (the byte at 0x00 is the vector's empty
// allocator, 0x04/0x08/0x0c are _First/_Last/_End). ~vector (0x00403ee0) reads
// `this' through exactly those three; nothing in the exe calls it any more
// (only the linker's fold thunk at 0x004e2226 is left).
//
// Nothing decompiled has a vector of entries as a real member yet, so the one
// copy of the destructor is kept in the build by an explicit call on a zeroed
// block of memory in the CItemSource constructor stub. name guessed
class CEntryVector { // SIZE 0x10
public:
    // FUNCTION: GRACHTEN 0x00403ee0
    ~CEntryVector() { ((std::vector<CObjectEntry>*) this)->~vector(); } // name guessed

    unsigned char m_unk0x00; // 0x00, the vector's empty allocator
    CObjectEntry* m_first; // 0x04, _First, name guessed
    CObjectEntry* m_last; // 0x08, _Last, name guessed
    CObjectEntry* m_end; // 0x0c, _End, name guessed
};

// One 16-byte entry of the vector at 0x08 of CItemListSource: a point on the
// ground (x and z) first; the level editor picks the entry within 1 of the
// mouse (CLevelEditor::FindPoint, 0x0042a450). names guessed
struct CItemListPoint { // SIZE 0x10
    // The editor calls this constructor when moving a start point.
    // FUNCTION: GRACHTEN 0x00428050
    // ??0CItemListPoint@@QAE@XZ
    CItemListPoint() : m_unk0x00(0.0f, 0.0f), m_unk0x08(0.0f, 0.0f) {}

    MEVector2 m_unk0x00; // 0x00, name guessed: x and z
    MEVector2 m_unk0x08; // 0x08, the stage save writes it as a second point; GetTransform faces along it

    METransform GetTransform() const; // name guessed: at the point, facing along 0x08
};

// Both start point inserts call the 16-byte copy at 0x00486320 for
// uninitialized elements. Keep just _Construct out of line.
namespace std {
template<>
inline void allocator<CItemListPoint>::construct(CItemListPoint* p_dest, const CItemListPoint& p_point)
{
#pragma inline_depth(0)
    _Construct(p_dest, p_point);
#pragma inline_depth()
}
}

// An element of the vector at 0x74 of CItemListSource. name guessed
struct CItemListSourceUnk0x78 { // SIZE 0x10
    CString m_unk0x00;             // 0x00, a file; the stage save writes it relative to the game's folder
    CString m_unk0x04;             // 0x04, a file, the same
    CPathNode* m_unk0x08;          // 0x08, name guessed: root of this boat's path
    MERefPtr<MEControl> m_unk0x0c; // 0x0c, released by the compiler's destructor (0x00412680)

    // The compiler's destructor, written out of line in game/
    // itemlistsource.cpp so that the holders there do not each emit their own
    // copy under `#pragma inline_depth(0)`. name guessed
    ~CItemListSourceUnk0x78(); // 0x00412680
};

// The compiler's `scalar deleting destructor' for this class without a vtable:
// the item source's destructor (0x00411620) calls it with 0 for every element,
// and VC6 makes one for a destructor call it does not inline; the holder at the
// end of game/itemlistsource.cpp keeps the copy in the build. name guessed
// SYNTHETIC: GRACHTEN 0x00413350
// CItemListSourceUnk0x78::`scalar deleting destructor'

// The insert of the start points, called by the loader (0x00411d30).
// TEMPLATE: GRACHTEN 0x00412af0
// ?insert@?$vector@UCItemListPoint@@V?$allocator@UCItemListPoint@@@std@@@std@@QAEPAUCItemListPoint@@PAU3@ABU3@@Z

// The loader's insert copies and fills uninitialized ranges out of line.
// TEMPLATE: GRACHTEN 0x00413180
// ?_Ucopy@?$vector@UCItemListPoint@@V?$allocator@UCItemListPoint@@@std@@@std@@IAEPAUCItemListPoint@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x004131c0
// ?_Ufill@?$vector@UCItemListPoint@@V?$allocator@UCItemListPoint@@@std@@@std@@IAEXPAUCItemListPoint@@IABU3@@Z

// The editor inserts start points with the count overload.
// TEMPLATE: GRACHTEN 0x0042c2f0
// ?insert@?$vector@UCItemListPoint@@V?$allocator@UCItemListPoint@@@std@@@std@@QAEXPAUCItemListPoint@@IABU3@@Z

// The insert of CItemListSource's AI list with the element copy it calls and
// the list's out-of-line destructor; see the holder at the end of
// game/itemlistsource.cpp. names guessed

// TEMPLATE: GRACHTEN 0x00412e70
// ?insert@?$vector@UCItemListSourceUnk0x78@@V?$allocator@UCItemListSourceUnk0x78@@@std@@@std@@QAEXPAUCItemListSourceUnk0x78@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004132e0
// ?_Construct@std@@YAXPAUCItemListSourceUnk0x78@@ABU2@@Z

// The AI list vector's out-of-line destructor. Nothing calls it: the item
// source's destructor (0x00411620) inlines the same loop. The holder at the
// end of game/itemlistsource.cpp keeps the copy in the build.
// TEMPLATE: GRACHTEN 0x00412ab0
// ??1?$vector@UCItemListSourceUnk0x78@@V?$allocator@UCItemListSourceUnk0x78@@@std@@@std@@QAE@XZ

// The stage at 0x04 of CObjectList. The comparator at 0x00403130 checks
// completed laps and reads the next waypoint for each boat. Name guessed.
class CItemListSource { // SIZE 0x84
public:
    CItemListSource(); // 0x00411130, an empty stage for the editor
    CItemListSource(const char* p_name); // 0x00411340, loads the stage and its path.iff, name guessed
    ~CItemListSource(); // 0x00411620

    // The compiler's `scalar deleting destructor' for this class without a
    // vtable: VC6 makes one for a `delete` it does not inline
    // (CLevelEditor::VTable0x10).
    // SYNTHETIC: GRACHTEN 0x004247d0
    // CItemListSource::`scalar deleting destructor'
    // True when p_control is one of the controls of the vector at 0x64. The
    // item source's save function (0x0040fe80) asks it. name guessed
    bool FUN_00411d00(MEControl* p_control); // 0x00411d00

    CString m_unk0x00; // 0x00, a name, name guessed
    long m_unk0x04; // 0x04, the value 0x00403130 compares against; the stage save writes it as LAPS
    std::vector<CItemListPoint> m_unk0x08; // 0x08, name guessed: one STRT chunk each
    std::vector<CWaterArea*> m_waypoints; // 0x18, name guessed: WAYP chunks indexed by m_race.m_waypoint
    CPathNode* m_unk0x28; // 0x28, handed to CRacerAIController::VTable0x0c by 0x00403520, name guessed
    // CLevelEditor::VTable0x14 calls back() on it (0x00427815) and reads the
    // pointer through the shared getter 0x0042bc20. name guessed
    std::vector<MERefPtr<MEControl> > m_pickups; // 0x2c, one PKUP chunk each, CPickUpControls
    MERefPtr<MEControl> m_skyBox; // 0x3c, name guessed: the MESkyBoxControl the SKY chunk makes
    CString m_sky; // 0x40, name guessed: the SKY chunk
    MERefPtr<MELensFlareControl> m_lensFlare; // 0x44, name guessed
    MERefPtr<MELightControl> m_ambientLight; // 0x48, name guessed
    MERefPtr<MELightControl> m_directionalLight; // 0x4c, name guessed: the character menu puts its choice here (0x00416790)
    MEWorldUnk0xb0 m_fog; // 0x50, name guessed
    // Controls of the level whose STSC chunks the stage save writes, when the
    // item source knows them. name guessed
    std::vector<MEControl*> m_unk0x64; // 0x64
    // CAvoidBoatsBehaviour (0x0045a560) walks it; AISC chunks. names guessed
    std::vector<CItemListSourceUnk0x78> m_unk0x74; // 0x74

    // Adds the stage's pick-ups, buoys, AI boats and scenery to the world. name guessed
    void FUN_004119e0(); // 0x004119e0
};


// The vector that starts at 0x2c of CItemListSource holds four-byte
// elements: CLevelEditor::VTable0x14 takes the object at 0x0051fc7c, calls
// back() on +0x2c (call at 0x00427815) and hands the element straight to
// CString::operator char const* (0x0042bc20). names guessed
// TEMPLATE: GRACHTEN 0x0042bcd0
// std::vector<CString,std::allocator<CString> >::back

// The same vector's operator[], four-byte elements like back(). The level
// editor and 0x0044f360 call it out of line. name guessed
// TEMPLATE: GRACHTEN 0x0042bcc0
// ??A?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAEAAVCString@@I@Z

// The reference an entry holds on its control. A MERefPtr<MEControl> whose
// default constructor also goes through AddRefHolder and whose destructor
// uses MERelease: CLevelEditor::UpdateMusic (0x004247f0) calls the first and
// inlines the second for its local entry. Class and member names guessed.
class CItemSourceRef { // SIZE 0x04
public:
    CItemSourceRef() : m_ptr(NULL) { AddRefHolder(); }

    CItemSourceRef(const CItemSourceRef& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~CItemSourceRef() { MERelease(m_ptr); }

    CItemSourceRef& operator=(const CItemSourceRef& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder();
        }
        return *this;
    }

    CItemSourceRef& operator=(MEControl* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    void AddRefHolder()
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    MEControl* operator->() const { return m_ptr; }
    operator MEControl*() const { return m_ptr; }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEControl* m_ptr; // 0x00
};

// One 0x44-byte entry of the list CItemSource keeps at 0x38: a placed
// control and what it was made from. name guessed
struct CItemSourceEntry { // SIZE 0x44
    // Inlined into the item list loader (0x00411d30). name guessed
    CItemSourceEntry() : m_unk0x38(false), m_unk0x3c(2) {}

    CString m_unk0x00;             // 0x00
    CString m_unk0x04;             // 0x04
    METransform m_unk0x08;         // 0x08, name guessed: where the control is placed
    bool m_unk0x38;                // 0x38
    unsigned long m_unk0x3c;       // 0x3c
    CItemSourceRef m_unk0x40;      // 0x40, name guessed: the control
};

// FUNCTION: GRACHTEN 0x0040fe00
// CItemSourceEntry::~CItemSourceEntry

class CGameInfoParams;
void WriteParamString(CGameInfoParams& p_params, const CString& p_value); // 0x00466810
void WriteParamByte(CGameInfoParams& p_params, unsigned char p_value);   // 0x004666d0
void WriteParamLong(CGameInfoParams& p_params, long p_value);            // 0x00466750
void WriteTransform(CGameInfoParams& p_params, const METransform& p_transform); // 0x0046b1c0

// What an STSC chunk holds for one placed object: its two names, its
// transform, 0x38 and 0x3c. The item source's save (0x0040fe80) inlines the
// copy in its own file (game/iffids/ids_0040db40.cpp); the stage save
// (0x00412700) calls the out-of-line ones. names guessed
void ReadItemSourceEntry(CGameInfoParams& p_params, CItemSourceEntry* p_entry);  // 0x0040e3b0
void WriteItemSourceEntry(CGameInfoParams& p_params, CItemSourceEntry* p_entry); // 0x0040e430

// The other object of the list: 0x00 of CObjectList. The loader at 0x00403d00
// makes it with `new 0x58` and the constructor at 0x0040e620. name guessed
class CItemSource { // SIZE 0x58
public:
    // The constructor at 0x0040e620 starts by building the string at 0x00 from
    // its argument with CString::CString(LPCTSTR), and SetItemSource
    // (0x00403d00) copies that string out of the object to compare it. The
    // argument of the constructor is therefore the name. name guessed
    CItemSource(); // 0x0040e470, name guessed
    CItemSource(const char* p_name); // 0x0040e620, name guessed: reads a SCEN chunk
    ~CItemSource(); // 0x0040e880
    void FUN_0040eae0(); // 0x0040eae0, name guessed: adds the source to the world and switches its ambient sounds on
    // The first entry whose control at 0x40 is p_control, or NULL when the
    // source has none. name guessed
    CItemSourceEntry* FindControl(MEControl* p_control); // 0x0040f030, name guessed

    // Takes the control out of the level's sectors and puts it back in the
    // one it is in now, while the last entry has no second name. name guessed
    void UpdateSector(MEControl* p_control); // 0x0040f050, name guessed
    void RemoveControl(MEControl* p_control); // 0x0040f100, name guessed
    // Adds a copy of p_entry, makes its control and returns the copy.
    // name guessed
    CItemSourceEntry* AddEntry(const CItemSourceEntry& p_entry); // 0x0040ebb0
    void FUN_0040f210(); // 0x0040f210, calls the level's slot 0x3c with 1
    void EnableAmbientSounds(bool p_enable); // 0x0040f220, name guessed

    CString m_unk0x00; // 0x00, the name of the source, name guessed
    // The constructors (0x0040e470 and 0x0040e620) make it with
    // `new 0xb0` and MEContainerControl's constructor; 0x0040f100 calls
    // RemoveChild on it. name guessed
    MERefPtr<MEContainerControl> m_unk0x04;
    MERefPtr<CLevel> m_unk0x08;    // 0x08, the destructor releases it; 0x0040f100 calls CLevel's 0x0044b070 on it
    // The file names come from the save function (0x0040fe80), which writes
    // them as LVFN, CBFN, BBFN and WFN. names guessed
    CString m_levelFile;           // 0x0c, name guessed
    MERefPtr<CCanalBounds> m_unk0x10; // 0x10, the reader loads it; CUsePowerupBehaviour::FUN_0045c830 tests a line against it with slot 0x2c
    CString m_canalBoundsFile;     // 0x14, name guessed
    MERefPtr<CBridgeBounds> m_unk0x18; // 0x18, the reader loads it; 0x0040eae0 adds it to the world
    CString m_bridgeBoundsFile;    // 0x1c, name guessed
    MERefPtr<CWaterControl> m_unk0x20; // 0x20, the type is a guess: CMineControl::Explode calls 0x00457aa0 on it; the character menu (0x004161f0) assigns it with reference counting
    CString m_waterFile0;          // 0x24, name guessed: the three water files; the constructors (0x0040e470, 0x0040e620) leave them empty one by one, which is why they are not an array
    CString m_waterFile1;          // 0x28, name guessed
    CString m_waterFile2;          // 0x2c, name guessed
    // The actuators the constructors (0x0040e470 and 0x0040e620) make; the
    // game hands them to AddObserver in 0x0040eae0. names guessed
    MERefPtr<MEGravityActuator> m_unk0x30;      // 0x30
    MERefPtr<CWaterActuator> m_unk0x34;         // 0x34
    std::vector<CItemSourceEntry> m_unk0x38; // 0x38, name guessed
    std::vector<MEVector3> m_unk0x48;        // 0x48, saved as BOOK chunks, name guessed
};

// Finishers by time, other boats by laps, waypoint and distance. Names guessed.
bool SortItemLess(CObjectEntry* p_a, CObjectEntry* p_b); // 0x00403130, name guessed

// The comparator the walk at 0x00403760 uses while it moves through the entry
// block: it swaps p_a and p_b when this returns true. An entry of the player's
// kind (the dword at 0x00 is 1, see FindActive) is never moved; the others
// come in the order of the float the boat at 0x08 keeps at 0x124, the larger
// one first. names guessed
bool EntryLess(CObjectEntry* p_a, CObjectEntry* p_b); // 0x00403b80, name guessed

// The block of 0x34-byte entries at 0x0c of CObjectList: the first entry, one
// past the last one and one past the storage. ~CObjectList (0x00403250) calls
// this destructor inline: it releases the reference counted object of every
// entry and frees the block with a bare operator delete, clearing the three
// pointers by hand, so this is not a std::vector (compare CEntryArray in
// unknowns.h). The release is a call to the out-of-line
// MEReferencable::ReleaseCount (0x00404530); the entry destructor 0x004033b0,
// which other functions of this file call, has the same code inlined.
// names guessed
class CEntryBlock { // SIZE 0x0c
public:
    ~CEntryBlock()
    {
        CObjectEntry* pLast = m_last;
        for (CObjectEntry* pEntry = m_first; pEntry != pLast; ++pEntry) {
            if (pEntry->m_unk0x08.m_ptr) {
                pEntry->m_unk0x08.m_ptr->ReleaseCount();
                pEntry->m_unk0x08.m_ptr = NULL;
            }
        }
        operator delete((void*) m_first);
        m_first = NULL;
        m_last = NULL;
        m_end = NULL;
    }

    CObjectEntry* m_first; // 0x00, name guessed
    CObjectEntry* m_last; // 0x04, name guessed
    CObjectEntry* m_end; // 0x08, name guessed
};

// The object at 0x0051fc78: two pointers, a byte and, at 0x0c, the block of
// 0x34-byte entries (0x0c first, 0x10 one past the last, 0x14 one past the
// storage). name guessed
class CObjectList { // SIZE 0x18
public:
    CObjectList(); // 0x00403230, name guessed
    ~CObjectList(); // 0x00403250

    // Drops the entries of the block. name guessed
    void DropEntries(); // 0x00403300, name guessed

    // Adds one entry with the two arguments at its front to the end of the
    // block. name guessed
    void AddEntry(unsigned long p_unk0x00, unsigned long p_unk0x04); // 0x004033e0, name guessed

    // The first entry whose dword at 0x00 is 1, or NULL when the block has
    // none. name guessed
    CObjectEntry* FindActive(); // 0x00403490, name guessed

    // The first entry whose pointer at 0x08 is the argument, or NULL when the
    // block has none. The callers pass a pointer they have just looked up
    // somewhere else, so this is most likely the reference counted object of
    // the entry. name guessed
    CObjectEntry* FindEntry(unsigned long p_unk0x08); // 0x004034b0, name guessed

    // The place of p_entry in the block, or -1 when it is not one of the
    // entries. name guessed
    long IndexOfEntry(CObjectEntry* p_entry); // 0x004034d0, name guessed

    // Walks the entries of the block and gives every entry that asks for one
    // (the kind at 0x00 is 1 for the player's controller and 2 for the AI's)
    // a controller of its own and a boat: the controller and the model source
    // at 0x04 go to the boat's constructor, and the boat takes the place of
    // whatever the entry held at 0x08, dropping that reference. names guessed
    void MakeBoats(); // 0x00403520, name guessed

    // Gives every entry back the reference counted object it holds, the same
    // body as ~CObjectEntry (0x004033b0) once per entry. The game module's
    // destructor (0x0041faf0) calls it on the global list. name guessed
    void ReleaseEntries(); // 0x00403700, name guessed

    // Gets the entries ready for a race: the player's boat gets a new
    // CUserController, the entries are sorted with EntryLess (0x00403b80), and
    // every entry's race fields and boat are reset, the boats placed on the
    // start points of the list source in turn. names guessed
    void StartRace(); // 0x00403760, name guessed

    // Entry p_index of the block. name guessed
    CObjectEntry& GetEntry(unsigned long p_index) { return m_block.m_first[p_index]; }

    unsigned int GetEntryCount() const // name guessed
    {
        CObjectEntry* first = m_block.m_first;
        return first == NULL ? 0 : m_block.m_last - first;
    }

    // Gives every entry that holds a boat to CBoatControl::FUN_00432b30 with
    // 1, which is what notes the game time the boat went. name guessed
    void SwitchOnBoats(); // 0x00403bc0, name guessed

    // Drops the two source objects and empties the entry block the way
    // DropEntries (0x00403300) does, without freeing the block itself.
    // name guessed
    void Reset(); // 0x00403c10, name guessed

    // Compares the name the item source at 0x00 holds with p_name - both made
    // lower case and with every '/' turned into a '\\' - and replaces the
    // source when they differ, or when there is no source yet. True when the
    // source was replaced. names guessed
    bool SetItemSource(const char* p_name); // 0x00403d00, name guessed

    // Drops the list source at 0x04 and makes a new one for p_name, keeping no
    // pointer to the old one in between. name guessed
    void SetListSource(const char* p_name); // 0x00403e10, name guessed

    // Takes the two source names out of the record at p_unk (the name of the
    // item source at 0x3c and the list source name at 0x40) and loads them.
    // The step this adds to the loading total is 0.04 when the item source
    // changed and 1.0 when it did not. names guessed
    void SetSources(unsigned long p_unk); // 0x00403e90, name guessed

    CItemSource* m_unk0x00; // 0x00, deleted by ~CObjectList (0x00403250)
    CItemListSource* m_unk0x04; // 0x04, deleted by ~CObjectList (0x00403250)
    unsigned char m_unk0x08; // 0x08
    CEntryBlock m_block; // 0x0c, name guessed
};

// The one instance, in game/objectlist.cpp. name guessed
extern CObjectList g_objectList;

// The block's insert: `_M' copies of one entry before `_Where'. AddEntry
// (0x004033e0) calls it out of line; the function inlines the vector's own
// copy, fill and destroy loops and calls the entry's members (std::
// _Construct 0x00404270, CObjectEntry::operator= 0x004042e0 and
// ~CObjectEntry 0x004033b0). name guessed
// TEMPLATE: GRACHTEN 0x00403f30
// std::vector<CObjectEntry,std::allocator<CObjectEntry> >::insert

// The STL's own construction of one entry in place, `new ((void *) _P)
// CObjectEntry(_V)' from <xmemory>; the insert above calls it six times. The
// `test' of the destination at the top is the placement new's, the name is the
// STL's own.
// TEMPLATE: GRACHTEN 0x00404270
// ?_Construct@std@@YAXPAVCObjectEntry@@ABV2@@Z

// TEMPLATE: GRACHTEN 0x00410050
// ??1?$vector@UCItemSourceEntry@@V?$allocator@UCItemSourceEntry@@@std@@@std@@QAE@XZ

// The out-of-line members of the two vectors above that the item source keeps:
// the entry vector's _Destroy, size, _Ucopy and _Ufill, the point vector's
// _Ucopy and _Ufill, and the two std::_Construct the loops call. The callers
// (the loader's insert at 0x00410090 and the point vector's users) are not
// decompiled yet; the holders in objectlist.cpp keep these copies in the
// build. names guessed

// TEMPLATE: GRACHTEN 0x00410280
// std::vector<CItemSourceEntry,std::allocator<CItemSourceEntry> >::_Destroy

// TEMPLATE: GRACHTEN 0x004102b0
// std::vector<CItemSourceEntry,std::allocator<CItemSourceEntry> >::size

// TEMPLATE: GRACHTEN 0x004102e0
// std::vector<CItemSourceEntry,std::allocator<CItemSourceEntry> >::_Ucopy

// TEMPLATE: GRACHTEN 0x00410320
// std::vector<CItemSourceEntry,std::allocator<CItemSourceEntry> >::_Ufill

// The loader's insert into the entry vector and the copies it calls.
// TEMPLATE: GRACHTEN 0x00410090
// ?insert@?$vector@UCItemSourceEntry@@V?$allocator@UCItemSourceEntry@@@std@@@std@@QAEPAUCItemSourceEntry@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004103c0
// ?fill@std@@YAXPAUCItemSourceEntry@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x00410450
// ?copy_backward@std@@YAPAUCItemSourceEntry@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x00410350
// std::vector<MEVector3,std::allocator<MEVector3> >::_Ucopy

// TEMPLATE: GRACHTEN 0x00410390
// std::vector<MEVector3,std::allocator<MEVector3> >::_Ufill

// The decorated name, because other element types have a std::_Construct too.
// TEMPLATE: GRACHTEN 0x00410510
// ?_Construct@std@@YAXPAUCItemSourceEntry@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004105a0
// ?_Construct@std@@YAXPAUMEVector3@@ABU2@@Z

#endif // OBJECTLIST_H
