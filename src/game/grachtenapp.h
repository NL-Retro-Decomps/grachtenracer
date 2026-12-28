/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef GRACHTENAPP_H
#define GRACHTENAPP_H

#include <afxwin.h>
#include <map>
#include <vector>

#include "decomp.h"
#include "engine/mereferencable.h"
#include "gameconfig.h"

// A player's profile: a name with settings and progress of its own. The file
// is \profile.iff.
struct CProfile { // SIZE 0x20
    CProfile();                                // 0x0040d540
    CProfile(const char* p_name);              // 0x0040d580
    bool KnowsHelp(const CString& p_name);     // 0x0040d5f0
    CString m_championship;                    // 0x00, the furthest championship won
    CString m_name;                            // 0x04
    unsigned long m_difficulty;                // 0x08, 0 easy, 1 medium, 2 hard
    bool m_useJoystick;                        // 0x0c
    bool m_rotateMap;                          // 0x0d
    bool m_extraHelp;                          // 0x0e, show a help text the first time
    std::vector<CString> m_list;               // 0x10, the help texts already shown
};

// The insert that push_back on an entry's string list expands to.
// TEMPLATE: GRACHTEN 0x0041bd90
// std::vector<CString,std::allocator<CString> >::insert

// The implicit destructor of one entry; _Destroy and the CGrachtenApp
// destructor use it.
// SYNTHETIC: GRACHTEN 0x00405e50
// CProfile::~CProfile

// One time in a track's high-score list: the player's name and the time.
struct CHighScoreEntry { // SIZE 0x08
    CHighScoreEntry() : m_name("") { m_time = 0.0f; }
    CHighScoreEntry(CString p_name, float p_time); // 0x0040bf80

    CString m_name; // 0x00
    float m_time;   // 0x04
};

// The high scores of one track, as the high-score file stores them: the
// track's name and two lists, saved as TOBE (0x04) and LABE (0x14).
struct CTrackHighScores { // SIZE unknown
    ~CTrackHighScores(); // 0x0040c440, deletes the entries of both lists

    CString m_name;                            // 0x00
    std::vector<CHighScoreEntry*> m_raceTimes; // 0x04, saved as TOBE
    std::vector<CHighScoreEntry*> m_lapTimes;  // 0x14, saved as LABE
    bool m_ok;                                 // 0x24, cleared when the file holds an unknown chunk
};

class CTrackInfo; // game/gameinfo.h

// The high scores of all tracks. This is the same object as CHighScores below
// (theApp.m_highScores), as the race and the high-score screen see it. The
// track's name says which list to use.
class CHighScoreTable {
public:
    CTrackHighScores* GetTrack(CTrackInfo* p_info); // 0x0040ba30, a new one the first time

    // Whether a lap time gets into the track's ten best.
    bool IsLapRecord(CTrackInfo* p_info, float p_time); // 0x0040bd70

    // Both keep the ten best times.
    void AddLapTime(CTrackInfo* p_info, float p_time, const CString& p_name);  // 0x0040bdd0
    void AddRaceTime(CTrackInfo* p_info, float p_time, const CString& p_name); // 0x0040bfe0

    std::vector<CTrackHighScores*> m_items; // 0x00
};

// The high scores as the application keeps them. The file is \highscore.iff.
class CHighScores { // SIZE 0x14
public:
    CHighScores();  // 0x0040b960
    ~CHighScores(); // 0x0040b980

    void Sort(); // 0x0040bc30, both lists of every track by time

    std::vector<void*> m_items; // 0x00, CTrackHighScores pointers
    unsigned char m_unk0x10;    // 0x10
};

class MEStereoAudioSource;
class CChampionshipInfo; // game/gameinfo.h
class CCharacterInfo;
class CModule; // game/module.h

// The game's MFC application. The class chain comes from the RTTI.
// The original class does not declare a destructor: 0x00404df0 does not
// store the vtable pointer, which VC6 only leaves out of implicit ones.
// VTABLE: GRACHTEN 0x004ec5b4
class CGrachtenApp : public CWinApp {
public:
    CGrachtenApp(); // 0x00404f30

    BOOL InitInstance(); // 0x00405030, vtable+0x50
    int ExitInstance();  // 0x00405750, vtable+0x68

    int m_screen;                        // 0xc0, a ScreenType (screens.h)
    CChampionshipInfo* m_championship;          // 0xc4, the championship whose tracks are on offer
    CTrackInfo* m_track;                 // 0xc8, the chosen track
    CCharacterInfo* m_character;         // 0xcc, the player's, or NULL
    CModule* m_module;                   // 0xd0, the module of the screen, or NULL
    std::vector<CProfile> m_entries;     // 0xd4, the profiles; m_config.m_profile is the current one
    CHighScores m_highScores;            // 0xe4
    CGameConfig m_config;                // 0xf8
    bool m_active;                       // 0x154, the window is active: the game runs and keeps the
                                         // screen saver and the monitor's power saving away
    unsigned long m_freeMemory;          // 0x158, free memory when the game started
    MEStereoAudioSource* m_menuMusic;    // 0x15c
    // How far loading is. ShowLoadProgress shows m_loadStep times the progress
    // of the file being read, plus m_loadTotal.
    float m_loadTotal;                   // 0x160
    float m_loadStep;                    // 0x164
    MERefPtr<MEReferencable> m_loadShutter; // 0x168, a CShutterControl, while a level loads
    float m_savedVolume;                 // 0x16c, of the CD music; ExitInstance puts both back
    bool m_savedMuted;                   // 0x170
    HANDLE m_semaphore;                  // 0x174, lets a second copy of the game find this one

    // Inline in CMovieModule::Open (0x0042d910). Reading m_pMainWnd
    // directly there loads it after the call's other arguments.
    CWnd* GetMainWindow() { return m_pMainWnd; }

    // The devices, the 3D API, the sound and the first screen; false when it fails.
    bool Start(); // 0x00405890
    // Opens CAdvancedDlg, then writes the settings, the scores and the profiles.
    bool ShowAdvancedDialog(); // 0x004059e0
    void SetActive(bool p_active); // 0x00405c20
    bool TryClose(); // 0x00405c60, false when the module wants to stay
    unsigned long GetUsedMemory(); // 0x00405c90, since the start
    CProfile* GetProfile(); // 0x00405cc0, the current one, or NULL
    void SelectProfile(const char* p_name); // 0x00405d00, makes it when there is none
    bool IsChampionshipUnlocked(CChampionshipInfo* p_championship); // 0x00405ee0
    bool IsCharacterUnlocked(CCharacterInfo* p_character); // 0x00405f60
    // Fills the object list with the player's character and, with p_opponents,
    // others of the championship: six at most.
    void ChooseRacers(bool p_opponents); // 0x00406000
    void OpenScreen(int p_screen); // 0x004060b0, closes the old one first
    // What a module's Update returned (a ChoiceType), by the kind of screen.
    void HandleChoice(int p_choice); // 0x00406f40
    void HandleMainMenuChoice(int p_choice); // 0x004072b0
    void HandleChampionshipChoice(int p_choice); // 0x004073b0
    void HandleSightseeingChoice(int p_choice); // 0x00407690
    void HandleEasterEggChoice(int p_choice); // 0x00407760
    void HandleQuickRaceChoice(int p_choice); // 0x00407830
    void HandleOptionsChoice(int p_choice); // 0x00407940
    void HandleMusicVolumeChoice(int p_choice); // 0x00407bc0
    void HandleEffectsVolumeChoice(int p_choice); // 0x00407c50
    // A track in the level that is loaded, or else any track.
    void ChooseDemoTrack();                                     // 0x00407ce0
    void MakeLoadShutter(bool p_showTexts, bool p_secretLevel); // 0x00407ec0, with the names of what loads
    bool HasJoystick();                                         // 0x00408260
    bool UsesJoystick();                                        // 0x00408280, there is one and the profile wants it
    void ChooseFirstProfile();                                  // 0x00408300, named after the registered owner
    bool IsCDPresent();                                         // 0x00408400, looks for the BLAZEMGR files on the CD
};

// The std::vector<CString> destructor; ~vector<CProfile> and the entry
// cleanup use it.
// TEMPLATE: GRACHTEN 0x004084f0
// ??1?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAE@XZ

// The std::vector<CProfile> destructor of m_entries.
// TEMPLATE: GRACHTEN 0x00408530
// ??1?$vector@UCProfile@@V?$allocator@UCProfile@@@std@@@std@@QAE@XZ

// m_entries.insert(_Where, _X); one entry, reallocation grown by size().
// TEMPLATE: GRACHTEN 0x00408590
// ?insert@?$vector@UCProfile@@V?$allocator@UCProfile@@@std@@@std@@QAEPAUCProfile@@PAU3@ABU3@@Z

// Destroys a range of entries; insert calls it when it reallocates.
// TEMPLATE: GRACHTEN 0x00408720
// std::vector<CProfile,std::allocator<CProfile> >::_Destroy

// m_entries.insert(_Where, _M, _X); several entries.
// TEMPLATE: GRACHTEN 0x00408760
// ?insert@?$vector@UCProfile@@V?$allocator@UCProfile@@@std@@@std@@QAEXPAUCProfile@@IABU3@@Z

// m_entries.size(); the insert above calls it to grow the storage.
// TEMPLATE: GRACHTEN 0x00408570
// ?size@?$vector@UCProfile@@V?$allocator@UCProfile@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0040a680
// ?_Construct@std@@YAXPAUCProfile@@ABU2@@Z

// Copy-constructs a range of entries; insert calls it.
// TEMPLATE: GRACHTEN 0x00408a60
// std::vector<CProfile,std::allocator<CProfile> >::_Ucopy

// Copy-constructs N copies of one entry; insert calls it.
// TEMPLATE: GRACHTEN 0x00408aa0
// std::vector<CProfile,std::allocator<CProfile> >::_Ufill

// Shared copies the insert above calls.
// TEMPLATE: GRACHTEN 0x0040a1b0
// ?fill@std@@YAXPAUCProfile@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0040a430
// ?copy_backward@std@@YAPAUCProfile@@PAU2@00@Z

// The range erase of m_entries: copies [last, end) down to first, destroys
// the tail and returns first. InitInstance calls it through clear().
// TEMPLATE: GRACHTEN 0x0040aec0
// ?erase@?$vector@UCProfile@@V?$allocator@UCProfile@@@std@@@std@@QAEPAUCProfile@@PAU3@0@Z

// CProfile's implicit assignment operator, used by fill and insert.
// SYNTHETIC: GRACHTEN 0x0040a7b0
// CProfile::operator=

// std::vector<CString>::operator=, used by CProfile::operator=.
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

// Shared CString helpers called by the CProfile copy and assignment code.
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

// The single-element insert used by CRaceModule::UpdateRace and its helpers.
// TEMPLATE: GRACHTEN 0x00423020
// ?insert@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAEPAVCString@@PAV3@ABV3@@Z

// TEMPLATE: GRACHTEN 0x0040da80
// ?_Ufill@?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@IAEXPAVCString@@IABV3@@Z

// TEMPLATE: GRACHTEN 0x0040dab0
// ?fill@std@@YAXPAVCString@@0ABV2@@Z

// TEMPLATE: GRACHTEN 0x0040dae0
// ?copy_backward@std@@YAPAVCString@@PAV2@00@Z

// Nothing uses this class, but without its declaration VC6 picks other registers
// in CChampionshipMenu::Open (0x00415b70) and CTrackMenu::Open
// (0x0041e3a0): both drop to an effective match. So the declaration stays.
struct CAppLinksHolder : std::map<void*, unsigned long> {
    void Keep(); // name guessed
};

// The single instance of the application object.
extern CGrachtenApp theApp;

// The save file's link map (MEIFFOStream::m_links) is cleared by its destructor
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
