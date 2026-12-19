#ifndef GRACHTENAPP_H
#define GRACHTENAPP_H

#include <afxwin.h>
#include <map>
#include <vector>

#include "decomp.h"
#include "engine/mereferencable.h"
#include "gameconfig.h"

extern char g_unk0x520028[]; // an empty text, defined in module.cpp

// One entry of the array at CGrachtenApp+0xd4: two CStrings and a list of
// CStrings. The entry size (0x20) follows from the shifts in 0x00408570.
// name guessed
struct CAppEntry { // SIZE 0x20, name guessed
    CAppEntry();                 // 0x0040d540, name guessed
    CAppEntry(const char* p_name); // 0x0040d580, name guessed
    bool FUN_0040d5f0(const CString& p_name); // 0x0040d5f0
    CString m_unk0x00;           // 0x00, name guessed
    CString m_unk0x04;           // 0x04, name guessed
    unsigned long m_unk0x08;     // 0x08
    // 0x0c..0x0e are copied byte by byte in the entry copy constructor
    // (0x0040a680), so they are bytes, not one dword. name guessed
    bool m_unk0x0c;              // 0x0c, name guessed: written with WriteParamByte, a bool
    bool m_unk0x0d;              // 0x0d, name guessed
    bool m_unk0x0e;              // 0x0e, name guessed
    std::vector<CString> m_list; // 0x10, name guessed
};

// The insert that push_back on an entry's string list expands to.
// TEMPLATE: GRACHTEN 0x0041bd90
// std::vector<CString,std::allocator<CString> >::insert

// The implicit destructor of one entry; _Destroy and the CGrachtenApp
// destructor use it.
// SYNTHETIC: GRACHTEN 0x00405e50
// CAppEntry::~CAppEntry


// The list at CGrachtenApp+0xe4. Its constructor 0x0040b960 stores a garbage
// byte at +0x00, then three null pointers and one zero byte: that is an
// inlined std::vector default constructor (the byte is VC6's copy of the
// empty allocator member, the same byte CGrachtenApp+0xd4 gets) plus one more
// member. The destructor 0x0040b980 frees what the pointers point at, and
// 0x004057d1 tests it as `m_items.end() - m_items.begin() != 0' for a four
// byte element. name guessed
// One time in a track's high-score list: the player's name and the time.
// Only the two members the save code reads are known. names guessed
struct CHighScoreEntry { // SIZE 0x08, name guessed
    CHighScoreEntry() : m_name(g_unk0x520028) { m_time = 0.0f; }
    CHighScoreEntry(CString p_name, float p_time); // 0x0040bf80, name guessed

    CString m_name; // 0x00, name guessed
    float m_time;   // 0x04, name guessed
};

// The high scores of one track, as the high-score file stores them: the
// track's name and two lists, saved as TOBE (0x04) and LABE (0x14).
// names guessed
struct CTrackHighScores { // SIZE unknown, name guessed
    ~CTrackHighScores(); // 0x0040c440, name guessed: deletes the entries of both lists

    CString m_name;                              // 0x00, name guessed
    std::vector<CHighScoreEntry*> m_unk0x04;     // 0x04, saved as TOBE
    std::vector<CHighScoreEntry*> m_unk0x14;     // 0x14, saved as LABE
    bool m_unk0x24;                              // 0x24, cleared when the file holds an unknown chunk
};

// The global at 0x51ff94 that the high-score code calls into: the tracks'
// high-score lists, found or made by name. The callers pass a key whose
// name sits at 0x38. name guessed
class CHighScoreTable { // name guessed
public:
    // The list of one track; makes it when the name is not in m_items yet.
    // 0x0040ba30 names it after the key and appends the new list.
    CTrackHighScores* FUN_0040ba30(void* p_key); // 0x0040ba30, name guessed

    // True when the last of a track's at least ten entries is not below
    // p_time. 0x0040bd70, name guessed
    bool FUN_0040bd70(void* p_key, float p_time); // name guessed

    // Add a lap time and a race time with the player's name. names guessed
    void FUN_0040bdd0(void* p_key, float p_time, const CString& p_name); // 0x0040bdd0
    void FUN_0040bfe0(void* p_key, float p_time, const CString& p_name); // 0x0040bfe0

    std::vector<CTrackHighScores*> m_items; // 0x00, name guessed
};

class CAppRecord { // SIZE 0x14, name guessed
public:
    CAppRecord();  // 0x0040b960
    ~CAppRecord(); // 0x0040b980, name guessed

    void FUN_0040bc30(); // 0x0040bc30, not decompiled yet

    std::vector<void*> m_items;    // 0x00, name guessed: CTrackHighScores pointers (FUN_0040c3e0)
    unsigned char m_unk0x10;       // 0x10, name guessed
};

// What CGrachtenApp+0x15c points at. All that is known is that ExitInstance
// (0x00405750) deletes it and that its scalar deleting destructor sits at
// vtable+0x00, so the class does not derive from CObject. name guessed
class CAppObject { // SIZE unknown, name guessed
public:
    virtual ~CAppObject(); // vtable+0x00, name guessed
};

struct CTrackList;
class CModule; // the base of the class at +0xd0; see game/module.h

// The game's MFC application. The class chain comes from the RTTI.
// The original class does not declare a destructor: 0x00404df0 does not
// store the vtable pointer, which VC6 only leaves out of implicit ones.
// VTABLE: GRACHTEN 0x004ec5b4
class CGrachtenApp : public CWinApp {
public:
    CGrachtenApp(); // 0x00404f30

    // MFC's; the exe has CGrachtenApp's copy at vtable+0x68 of 0x004ec5b4.
    int ExitInstance(); // 0x00405750

    // Member names guessed; the layout comes from the destructor 0x00404df0
    // and from the entry array used by 0x00408570 and its callers.
    // The menus choose their slot 0x1c value from it (2 to 5, and 6 to 9).
    // Meaning not known yet.
    int m_unk0xc0;                    // 0xc0
    CTrackList* m_unk0xc4;            // 0xc4, the track menu reads its tracks from it
    unsigned long m_unk0xc8[2];       // 0xc8, two dwords we do not know
    CModule* m_unk0xd0;               // 0xd0, the module that is on screen; NULL to start
                                      // with, name guessed
    std::vector<CAppEntry> m_entries; // 0xd4, name guessed
    CAppRecord m_unk0xe4;             // 0xe4, name guessed
    CGameConfig m_config;             // 0xf8, name guessed: the game's settings
    bool m_unk0x154;                  // 0x154, name guessed: 1 to start with; while set, the main window
                                      // refuses the screen saver and monitor power-off
    unsigned long m_unk0x158;         // 0x158, name guessed: from GlobalMemoryStatus
    CAppObject* m_unk0x15c;           // 0x15c, name guessed: deleted by 0x00405750
    // What the loader adds to the total at the next stage (0.3 and 0.6 in the
    // loader at 0x0040f290, 1.0 and 0.04 in CObjectList::SetSources), and the
    // total itself, which moves the shutter while a level loads (0x00408200).
    float m_loadTotal;                // 0x160, name guessed
    float m_loadStep;                 // 0x164, name guessed: 1.0 to start with
    MERefPtr<MEReferencable> m_unk0x168; // 0x168, name guessed
    float m_unk0x16c;                 // 0x16c, name guessed: the mixer volume
    bool m_unk0x170;                  // 0x170, name guessed: the mixer mute flag
    HANDLE m_unk0x174;                // 0x174, name guessed: closed by 0x00405750

    bool FUN_00405890(); // 0x00405890, name guessed
    bool FUN_004059e0(); // 0x004059e0, name guessed: opens CAdvancedDlg,
                         // then writes the settings, the scores and the profiles
    void FUN_00405c20(bool p_flag); // 0x00405c20, name guessed
    bool FUN_00405c60(); // 0x00405c60, name guessed
    unsigned long FUN_00405c90(); // 0x00405c90, name guessed: memory used since start-up
    CAppEntry* FUN_00405cc0(); // 0x00405cc0, not decompiled yet, name guessed
    void FUN_00405d00(const char* p_name); // 0x00405d00; CNewProfileMenu passes the new name
    bool FUN_00405ee0(unsigned long p_value); // 0x00405ee0, name guessed
    bool FUN_00405f60(unsigned long p_value); // 0x00405f60, name guessed
    void FUN_00406000(bool p_flag); // 0x00406000, name guessed
    void FUN_004060b0(int p_unk); // 0x004060b0, name guessed: closes the module at 0xd0 and opens another
    void FUN_00407ec0(bool p_unk1, bool p_unk2); // 0x00407ec0, not decompiled yet, name guessed
    void FUN_004072b0(int p_id); // 0x004072b0, name guessed: the choice the menu hands over
    void FUN_004073b0(int p_id); // 0x004073b0, name guessed: the championship menus' choice
    void FUN_00407690(int p_id); // 0x00407690, name guessed: as FUN_00407830 for other menus
    void FUN_00407760(int p_id); // 0x00407760, name guessed: as FUN_00407830 for other menus
    void FUN_00407830(int p_id); // 0x00407830, name guessed: records the menu choice and opens the next module
    void FUN_00407940(int p_id); // 0x00407940, name guessed: the options menus' choice
    void FUN_00407bc0(int p_id); // 0x00407bc0, name guessed: the CD music volume menu's choice
    void FUN_00407c50(int p_id); // 0x00407c50, name guessed: the sound volume menu's choice
    void FUN_00407ce0(); // 0x00407ce0, name guessed: reloads the track at 0xc4
    bool HasJoystick();        // 0x00408260, name guessed
    bool FUN_00408280();       // 0x00408280, name guessed: whether the current profile allows the joystick
    void FUN_00408300();       // 0x00408300, name guessed: reads the player name from the registry
    bool FUN_00408400();       // 0x00408400, name guessed: checks the Blaze manager files are present
};

// The std::vector<CString> destructor; ~vector<CAppEntry> and the entry
// cleanup use it.
// TEMPLATE: GRACHTEN 0x004084f0
// ??1?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAE@XZ

// The std::vector<CAppEntry> destructor of m_entries.
// TEMPLATE: GRACHTEN 0x00408530
// ??1?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAE@XZ

// m_entries.insert(_Where, _X); one entry, reallocation grown by size().
// TEMPLATE: GRACHTEN 0x00408590
// ?insert@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAEPAUCAppEntry@@PAU3@ABU3@@Z

// Destroys a range of entries; insert calls it when it reallocates.
// TEMPLATE: GRACHTEN 0x00408720
// std::vector<CAppEntry,std::allocator<CAppEntry> >::_Destroy

// m_entries.insert(_Where, _M, _X); several entries.
// TEMPLATE: GRACHTEN 0x00408760
// ?insert@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAEXPAUCAppEntry@@IABU3@@Z

// m_entries.size(); the insert above calls it to grow the storage.
// TEMPLATE: GRACHTEN 0x00408570
// ?size@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0040a680
// ?_Construct@std@@YAXPAUCAppEntry@@ABU2@@Z

// Copy-constructs a range of entries; insert calls it.
// TEMPLATE: GRACHTEN 0x00408a60
// std::vector<CAppEntry,std::allocator<CAppEntry> >::_Ucopy

// Copy-constructs N copies of one entry; insert calls it.
// TEMPLATE: GRACHTEN 0x00408aa0
// std::vector<CAppEntry,std::allocator<CAppEntry> >::_Ufill

// Shared copies the insert above calls.
// TEMPLATE: GRACHTEN 0x0040a1b0
// ?fill@std@@YAXPAUCAppEntry@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0040a430
// ?copy_backward@std@@YAPAUCAppEntry@@PAU2@00@Z

// The range erase of m_entries: copies [last, end) down to first, destroys
// the tail and returns first. The method at 0x00405030 calls it with the
// list's own begin() and end(); the holder in grachtenapp.cpp keeps it.
// TEMPLATE: GRACHTEN 0x0040aec0
// ?erase@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAEPAUCAppEntry@@PAU3@0@Z

// CAppEntry's implicit assignment operator, used by fill and insert.
// SYNTHETIC: GRACHTEN 0x0040a7b0
// CAppEntry::operator=

// std::vector<CString>::operator=, used by CAppEntry::operator=.
// TEMPLATE: GRACHTEN 0x0040ac10
// ??4?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAEAAV01@ABV01@@Z

// SYNTHETIC: GRACHTEN 0x00405010
// CGrachtenApp::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x00404df0
// CGrachtenApp::~CGrachtenApp

// The element-destructor callback the vector<CString> cleanup in the
// destructor 0x00404df0 calls.
// SYNTHETIC: GRACHTEN 0x00408750
// std::allocator<CString>::destroy

// Shared CString helpers called by the CAppEntry copy and assignment code.
// SYNTHETIC: GRACHTEN 0x0040a790
// ??_GCString@@QAEPAXI@Z

// TEMPLATE: GRACHTEN 0x0040a630
// ?_Construct@std@@YAXPAVCString@@ABV2@@Z

// TEMPLATE: GRACHTEN 0x0040a3f0
// ?_Ucopy@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@IAEPAVCString@@PBV3@0PAV3@@Z

// TEMPLATE: GRACHTEN 0x0040a3c0
// ?_Destroy@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@IAEXPAVCString@@0@Z

// TEMPLATE: GRACHTEN 0x0044b240
// ?size@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QBEIXZ

// The single-element insert and the helpers the inserts call; see the
// holder in grachtenapp.cpp. names guessed
// TEMPLATE: GRACHTEN 0x00423020
// ?insert@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAEPAVCString@@PAV3@ABV3@@Z

// TEMPLATE: GRACHTEN 0x0040da80
// ?_Ufill@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@IAEXPAVCString@@IABV3@@Z

// TEMPLATE: GRACHTEN 0x0040dab0
// ?fill@std@@YAXPAVCString@@0ABV2@@Z

// TEMPLATE: GRACHTEN 0x0040dae0
// ?copy_backward@std@@YAPAVCString@@PAV2@00@Z

// The derived class is only there so the protected tree can be named.
struct CAppLinksHolder : std::map<void*, unsigned long> {
    void Keep(); // name guessed
};

// The single instance of the application object. name guessed
extern CGrachtenApp theApp; // name guessed

// The save file's link map (CAppFile::m_links) is cleared by its destructor
// 0x0040a9e0 with the tree's erase(begin(), end()). Its erase
// of one node and _Lbound are the dialog map's (the linker shares them), but
// this tree keeps its own erase of a range and _Erase. CAppLinksHolder
// keeps them in the build. The key and value types are guesses.
// names guessed
// TEMPLATE: GRACHTEN 0x0040ae10
// ?erase@?$_Tree@PAXU?$pair@QAXK@std@@U_Kfn@?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@2@U?$less@PAX@2@V?$allocator@K@2@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GRACHTEN 0x0040af80
// ?_Erase@?$_Tree@PAXU?$pair@QAXK@std@@U_Kfn@?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@2@U?$less@PAX@2@V?$allocator@K@2@@std@@IAEXPAU_Node@12@@Z

// The map's destructor, out of line: a constructor's unwind code jumps to
// it (0x004e70b9). name guessed
// TEMPLATE: GRACHTEN 0x00465640
// ??1?$map@PAXKU?$less@PAX@std@@V?$allocator@K@2@@std@@QAE@XZ

// The ostream destructor the app's file streams use, out of line.
// TEMPLATE: GRACHTEN 0x00408cf0
// ??1?$basic_ostream@DU?$char_traits@D@std@@@std@@UAE@XZ

#endif // GRACHTENAPP_H
