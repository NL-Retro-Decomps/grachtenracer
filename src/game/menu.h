#ifndef MENU_H
#define MENU_H

#include <vector>

#include "module.h"
#include "textboxcontrol.h"
#include "grachtenapp.h"
#include "engine/mecontrol.h"
#include "shuttercontrol.h"

class CItemSource;

// The menus are modules. CMenuModule and CSimpleMenu come from the RTTI; their
// own methods and members are not known yet.

class CGameInfoStrings;

// Held by CMenuModule at 0x18 and deleted with it. The RTTI next to its
// functions (vtable 0x004eca3c) calls it C3DMenuControl; its slot 0x00 is not
// a destructor. name guessed
// SIZE 0x34
// VTABLE: GRACHTEN 0x004eca3c
class CMenuModuleUnk0x18 {
public:
    class Page;

    // SIZE 0x1c
    struct Item {              // name guessed
        Item(int p_index, const CString& p_unk0x08, const CString& p_unk0x0c, float p_unk0x10, bool p_active, Page* p_unk0x14, Page* p_unk0x18); // 0x004154e0, name guessed
        bool Read(class MEScriptReader& p_reader); // 0x00415660, name guessed
        inline ~Item();        // deletes the page it opens; inlined into ~Page

        // The menu file reader's out-of-line copy, with ~Page inlined; see
        // the holder in 3dmenucontrol.cpp.
        // FUNCTION: GRACHTEN 0x00415560
        // CMenuModuleUnk0x18::Item::~Item


        int m_index;           // 0x00, into CSimpleMenu's table at 0x90
        bool m_active;         // 0x04
        undefined m_unk0x05[0x03]; // 0x05
        CString m_unk0x08;     // 0x08
        CString m_unk0x0c;     // 0x0c, VTable0x00 hands it to m_unk0x08's VTable0x20
        float m_unk0x10;       // 0x10, VTable0x00 copies it to m_unk0x28
        Page* m_unk0x14;       // 0x14, name guessed: the page it is on
        Page* m_unk0x18;       // 0x18, name guessed: the page it opens
    };

    // One page of the menu: its items. name guessed
    // SIZE 0x18
    class Page {
    public:
        // The vtable+0x0c functions of CChampionshipMenu, CCharacterMenu and
        // CTrackMenu new one per page. names guessed
        Page(const CString& p_title, Item* p_parent); // 0x00414d70
        ~Page(); // deletes its items, and through them the pages they open
        void AddItem(Item* p_item); // name guessed
        bool Read(class MEScriptReader& p_reader); // 0x00415070, name guessed
        int Count() { return m_items.size(); } // name guessed
        void SetTitle(const CString& p_title) { m_unk0x04 = p_title; } // name guessed
        Item* Get(int p_index)                 // name guessed
        {
            if (p_index >= 0 && p_index < m_items.size()) {
                return m_items[p_index];
            }
            return NULL;
        }

        Item* m_unk0x00;            // 0x00, name guessed: the item that opened this page
        CString m_unk0x04;          // 0x04
        std::vector<Item*> m_items; // 0x08, name guessed

    private:
        std::vector<Item*>& Items() { return m_items; } // name guessed
    };

    // Shows the menu at once when it has all three. names guessed
    CMenuModuleUnk0x18(undefined4 p_unk0x08, MEPivotFocusCam* p_camera, Page* p_page);
    // The main menu's: reads the pages from a .mnu file. name guessed
    CMenuModuleUnk0x18(undefined4 p_unk0x08, MEPivotFocusCam* p_camera, const char* p_file); // 0x004146c0
    ~CMenuModuleUnk0x18();
    void FUN_00414ce0();   // CMenuModule::UpdateMusic runs it every frame; tilts the camera's zoom with its angle
    void GoBack();         // name guessed: back to the page that holds the item that opened this one; CMainMenu runs it for item 702
    void Previous();       // name guessed: the item before, or the last one
    void Next();           // name guessed: the item after, or the first one
    void Select();         // name guessed: picks the item and opens its page, if it has one
    Item* GetCurrentItem(); // 0x00414c40, name guessed
    inline Item* CurrentItem(); // GetCurrentItem inlined, in game/3dmenucontrol.cpp
    Page* GetPage();        // 0x00414c70, name guessed
    virtual void VTable0x00(Item* p_item, bool p_unk); // vtable+0x00
    // Slots 0x04 to 0x0c are the linker's one copy of an empty function
    // (0x004b0ef0, annotated in engine/medialog.h).
    virtual void VTable0x04(Item*) {} // vtable+0x04
    virtual void VTable0x08(Item*) {} // vtable+0x08, the argument type is a guess
    virtual void VTable0x0c(Item*) {} // vtable+0x0c
    void SetUnk0x10(MEVector3 p_value); // 0x00416760, name guessed
    Page* GetUnk0x1c() const { return m_unk0x1c; } // name guessed

    bool m_unk0x04;            // 0x04, name guessed: the menu is shown
    undefined m_unk0x05[0x03]; // 0x05
    undefined4 m_unk0x08;      // 0x08
    MEPivotFocusCam* m_unk0x0c; // 0x0c, name guessed: the camera
    MEVector3 m_unk0x10;       // 0x10
    Page* m_unk0x1c;           // 0x1c, name guessed: the first page; the destructor deletes it
    Page* m_unk0x20;           // 0x20, name guessed: the current page
    int m_unk0x24;             // 0x24, name guessed: the current item on it
    float m_unk0x28;           // 0x28, 1.0 at first; passed to the camera's VTable0x54
    bool m_unk0x2c;            // 0x2c, when set the angle does not change that value
    undefined m_unk0x2d[0x03]; // 0x2d
    Item* m_unk0x30;           // 0x30
};

// One 16-byte entry of the table CSimpleMenu keeps at 0x90. The destructor
// of ~CSimpleMenu runs ~CString on every entry, so the string is at the
// front. name guessed
struct CSimpleMenuEntry {
    CSimpleMenuEntry(const char* p_text, bool p_unk0x04, const char* p_model, int p_value)
        : m_unk0x00(p_text), m_unk0x04(p_unk0x04), m_model(p_model), m_value(p_value)
    {
    }
    CSimpleMenuEntry(const CString& p_text, bool p_unk0x04, const char* p_model, int p_value)
        : m_unk0x00(p_text), m_unk0x04(p_unk0x04), m_model(p_model), m_value(p_value)
    {
    }

    CString m_unk0x00;   // 0x00, the text
    bool m_unk0x04;      // 0x04
    const char* m_model; // 0x08, name guessed: the .meo file shown for it
    int m_value;         // 0x0c
};

// The slot at CMenuModule+0x30 holds a control pointer that is read through
// an out-of-line getter (0x0042bc20) which just returns it. Class name
// guessed.
class CMenuControlHolder { // SIZE 0x04, name guessed
public:
    // CMenuModule's constructor and destructor show both inlined.
    CMenuControlHolder() : m_unk0x00(NULL) {}
    ~CMenuControlHolder()
    {
        if (m_unk0x00) {
            m_unk0x00->Release();
            m_unk0x00 = NULL;
        }
    }

    void Clear() // name guessed
    {
        if (m_unk0x00) {
            m_unk0x00->Release();
            m_unk0x00 = NULL;
        }
    }

    void* Get();            // 0x0042bc20, name guessed
    MEPivotFocusCam* m_unk0x00;  // 0x00, name guessed: the menu's camera
};

// VTABLE: GRACHTEN 0x004ecbd0
class CMenuModule : public CModule {
public:
    CMenuModule();
    // FUNCTION: GRACHTEN 0x0041a1b0
    // CMenuModule::`scalar deleting destructor'
    virtual ~CMenuModule();
    void VTable0x10();              // vtable+0x10, frees 0x18 and 0x30
    virtual void VTable0x0c();      // vtable+0x0c, builds the menu's world
    int UpdateMusic();              // vtable+0x14, also reads the input and runs the menu
    virtual int VTable0x20();       // vtable+0x20, the result goes to 0x48; moves through the menu with the keys
    virtual int VTable0x24() = 0;   // vtable+0x24
    virtual int VTable0x28();       // vtable+0x28
    virtual void VTable0x2c();      // vtable+0x2c

    void SetState(int p_state);    // name guessed: what leaving the old state and entering the new one takes
    void FUN_0041b400();           // 0x0041b400
    void FUN_0041b4c0();           // 0x0041b4c0
    void FUN_0041ae20();           // 0x0041ae20
    void ShowPage();               // 0x0041a6c0, name guessed

    CMenuModuleUnk0x18* m_unk0x18;      // 0x18
    undefined4 m_unk0x1c;               // 0x1c
    CMenuModuleUnk0x18::Page* m_unk0x20; // 0x20, the page ShowPage last showed
    MERefPtr<MEControl> m_unk0x24;      // 0x24, name guessed: the help text (a CHelpTextControl) in state 2
    MERefPtr<CTextBoxControl> m_unk0x28; // 0x28, the current page's text box
    MERefPtr<CShutterControl> m_unk0x2c; // 0x2c, name guessed
    CMenuControlHolder m_unk0x30;       // 0x30, name guessed: the menu's camera
    MERefPtr<MEReferencable> m_unk0x34; // 0x34
    MERefPtr<MEReferencable> m_unk0x38; // 0x38
    MEContainerControl* m_unk0x3c;      // 0x3c, name guessed: what the menu pages hang in
    float m_unk0x40;                    // 0x40, 200 at first
    float m_unk0x44;                    // 0x44, pi / 2 at first
    int m_unk0x48;                      // 0x48, slot 0x14 returns it in state 7
    METransform m_unk0x4c;              // 0x4c, slot 0x2c copies 0x30's matrix here
    int m_unk0x7c;                      // 0x7c, a state: 2, 3 and 7 are known
    undefined4 m_unk0x80;               // 0x80
    float m_unk0x84;                    // 0x84, name guessed: seconds until a held arrow key repeats
    bool m_unk0x88;                     // 0x88, name guessed: right or down is held
    bool m_unk0x89;                     // 0x89, name guessed: left or up is held
    bool m_unk0x8a;                     // 0x8a, name guessed: return or space is held
    bool m_unk0x8b;                     // 0x8b, name guessed: escape is held
};

// VTABLE: GRACHTEN 0x004ecca0
class CSimpleMenu : public CMenuModule {
public:
    CSimpleMenu();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0041d730
    // CSimpleMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0041d750
    // CSimpleMenu::~CSimpleMenu

    void VTable0x0c(); // vtable+0x0c, puts the menu's model on the camera
    void SetEntries(int p_title, const std::vector<CSimpleMenuEntry>& p_entries); // 0x0041d8b0, name guessed
    int VTable0x28();  // vtable+0x28
    void VTable0x10(); // vtable+0x10
    void VTable0x2c(); // vtable+0x2c

    // The menu items. A VC6 vector keeps its first pointer four bytes into
    // the object, so _First/_Last/_End land at 0x90, 0x94 and 0x98.
    // name guessed
    std::vector<CSimpleMenuEntry> m_unk0x8c; // 0x8c
};

// The entry vector's code, kept from the first menu file that fills one.

// TEMPLATE: GRACHTEN 0x00417510
// std::vector<CSimpleMenuEntry,std::allocator<CSimpleMenuEntry> >::~vector<CSimpleMenuEntry,std::allocator<CSimpleMenuEntry> >

// The decorated names, because the two overloads share one name.
// TEMPLATE: GRACHTEN 0x00417550
// ?insert@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@QAEXPAUCSimpleMenuEntry@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0041e0e0
// ?insert@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@QAEPAUCSimpleMenuEntry@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x00417830
// ?_Construct@std@@YAXPAUCSimpleMenuEntry@@ABU2@@Z

// The single-entry insert calls these helpers.
// TEMPLATE: GRACHTEN 0x0041d430
// ?_Ucopy@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@IAEPAUCSimpleMenuEntry@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0041d400
// ?_Destroy@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@IAEXPAUCSimpleMenuEntry@@0@Z

// The capacity, which SetEntries (0x0041d8b0) calls; see the holder in
// simplemenu.cpp.
// TEMPLATE: GRACHTEN 0x0041dd30
// ?capacity@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x00485f60
// ?size@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0041d470
// ?_Ufill@?$vector@UCSimpleMenuEntry@@V?$allocator@UCSimpleMenuEntry@@@std@@@std@@IAEXPAUCSimpleMenuEntry@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0041d4a0
// ?fill@std@@YAXPAUCSimpleMenuEntry@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0041d4e0
// ?copy_backward@std@@YAPAUCSimpleMenuEntry@@PAU2@00@Z

// GLOBAL: GRACHTEN 0x0050a3a8
// ??_R0?AVCChampionshipMenu@@@8
// VTABLE: GRACHTEN 0x004eca60
class CChampionshipMenu : public CMenuModule {
public:
    CChampionshipMenu();
    // FUNCTION: GRACHTEN 0x00415b40
    // CChampionshipMenu::`scalar deleting destructor'
    virtual ~CChampionshipMenu();
    void VTable0x0c();       // vtable+0x0c, builds the menu's world
    CString VTable0x18();    // vtable+0x18
    void VTable0x10();       // vtable+0x10
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
    int VTable0x28();        // vtable+0x28
    void VTable0x2c();       // vtable+0x2c

    CGameInfoStrings* GetSelected(); // name guessed: the championship the menu points at
};

// One track of the track menu: its model's file, its transform and a text.
// name guessed
struct CTrackListEntry { // SIZE 0x3c
    CString m_unk0x00;         // 0x00, name guessed: the model's file
    METransform m_unk0x04;     // 0x04, name guessed
    undefined4 m_unk0x34;      // 0x34
    CString m_unk0x38;         // 0x38, name guessed
};

// GLOBAL: GRACHTEN 0x0050a3c8
// ??_R0?AVCTrackMenu@@@8
// VTABLE: GRACHTEN 0x004ecce0
class CTrackMenu : public CMenuModule {
public:
    CTrackMenu();
    void VTable0x0c();       // vtable+0x0c, builds the menu's world
    CString VTable0x18();    // vtable+0x18
    void VTable0x10();       // vtable+0x10
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
    int VTable0x28();        // vtable+0x28, starts the chosen track
    void VTable0x2c();       // vtable+0x2c
    CTrackListEntry* GetSelected(); // 0x0041e720, name guessed: the track the menu points at

    undefined4 m_unk0x8c; // 0x8c
};

// The compiler's destructor for CMainMenu: it only runs the base's, so it is
// a jump to CMenuModule::~CMenuModule. CTrackMenu's is the same code and the
// linker kept this copy for both.
// SYNTHETIC: GRACHTEN 0x00417e20
// CMainMenu::~CMainMenu

// The compiler's `scalar deleting destructor' for CTrackMenu, the copy
// CMainMenu's vtable shares: both classes' destructor is the base's, the
// calls go through the thunk at 0x00417e20 and the linker kept this one
// copy. name guessed
// SYNTHETIC: GRACHTEN 0x0041e380
// CTrackMenu::`scalar deleting destructor'

class CGameInfoWide;

// The first two slots of the selected game info block hold the tracks and
// the character links read by the loader. Names guessed.
struct CTrackList { // SIZE 0x5c, prefix only
    undefined m_unk0x00[0x3c];                 // 0x00
    std::vector<CTrackListEntry*> m_entries;   // 0x3c, name guessed
    std::vector<CGameInfoWide*> m_characters; // 0x4c, name guessed
};

// One of the seven items of the main menu: its number, its turn and place on
// the circle, and its model (Media\\Menu\\Main\\champion.meo and so on).
// The start-up code in menuitems.cpp (0x00417a60) fills the table at
// 0x005208c0. Names guessed.
struct CMainMenuItem { // SIZE 0x20
    // The place comes in as a CThreeDwords: the constructor copies it one value
    // at a time and the table's initializer builds it in place through 0x00413490.
    CMainMenuItem(int p_id, struct CMainMenuRotation p_rotation, CThreeDwords p_position, const char* p_file);

    int m_id;               // 0x00
    MEVector3 m_rotation;   // 0x04
    MEVector3 m_position;   // 0x10
    const char* m_file;     // 0x1c
};

// SIZE 0xa4
// VTABLE: GRACHTEN 0x004ecb04
class CMainMenu : public CMenuModule {
public:
    CMainMenu();
    CString VTable0x18();    // vtable+0x18
    void VTable0x0c();       // vtable+0x0c, builds the menu's world and names its pages
    void VTable0x10();       // vtable+0x10
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
    int VTable0x20();        // vtable+0x20, just calls CMenuModule::VTable0x20
    int VTable0x28();        // vtable+0x28, picks the next module from the chosen item
    void VTable0x2c();       // vtable+0x2c, animates the models before drawing the menu
    int GetItemId(const CString& p_name); // 0x00418ee0, name guessed

    float m_unk0x8c;           // 0x8c, starts at 3.5
    float m_unk0x90;           // 0x90, starts at 0.5
    float m_unk0x94;           // 0x94, name guessed: angular velocity of the credits model's first layer
    float m_unk0x98;           // 0x98, starts at pi / 5
    MEParticleSystem* m_unk0x9c; // 0x9c, name guessed: the champagne at the high scores; none without a 3D API
    float m_unk0xa0;           // 0xa0, name guessed: seconds without input; the demo starts after 120
};

// The page queue's destructor, out of line in the exe as in our build.
// TEMPLATE: GRACHTEN 0x00418e80
// ??1?$queue@PAVPage@CMenuModuleUnk0x18@@V?$deque@PAVPage@CMenuModuleUnk0x18@@V?$allocator@PAVPage@CMenuModuleUnk0x18@@@std@@@std@@@std@@QAE@XZ

// GLOBAL: GRACHTEN 0x0050a388
// ??_R0?AVCCharacterMenu@@@8
// VTABLE: GRACHTEN 0x004eca98
class CCharacterMenu : public CMenuModule {
public:
    CCharacterMenu();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00415fe0
    // CCharacterMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00416000
    // CCharacterMenu::~CCharacterMenu

    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
    int VTable0x28();        // vtable+0x28
    void VTable0x2c();       // vtable+0x2c, bobs the camera up and down
    CGameInfoStrings* GetSelectedEntry(); // 0x004160a0, name guessed

    void VTable0x0c();       // vtable+0x0c, builds the quay with the boats to choose from
    void VTable0x10();       // vtable+0x10, hands the chosen item source and character to g_objectList

    void FUN_00416820(); // 0x00416820
    void FUN_00416c00(); // 0x00416c00
    CString GetText(int p_index); // name guessed: texts 10072 to 10074

    MERefPtr<CTextBoxControl> m_unk0x8c; // 0x8c, name guessed: the box with the boat's three values (0x00416820)
    CItemSource* m_unk0x90;             // 0x90, becomes g_objectList's item source
    MERefPtr<MELightControl> m_unk0x94; // 0x94, becomes the stage's directional light (0x00416790)
};

// VTABLE: GRACHTEN 0x004ec6f0
class CProfileMenu : public CSimpleMenu {
public:
    CProfileMenu(); // name guessed
    // FUNCTION: GRACHTEN 0x00406ca0
    // CProfileMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00406d90
    // CProfileMenu::~CProfileMenu
    void VTable0x0c();         // vtable+0x0c, "new profile" and the saved profiles
    CString VTable0x18();      // vtable+0x18
    undefined4 VTable0x1c();   // vtable+0x1c
    int VTable0x24();          // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ec724
class COptionsMenu : public CSimpleMenu {
public:
    // The original has no separate constructor: 0x004060b0 (grachtenapp.cpp)
    // inlines the base constructor and the vtable store.
    COptionsMenu(); // name guessed
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00406c80
    // COptionsMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00406d00
    // COptionsMenu::~COptionsMenu
    void VTable0x0c();       // vtable+0x0c, the nine options with their current settings
    CString VTable0x18();    // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ec6bc
class CDifficultyMenu : public CSimpleMenu {
public:
    CDifficultyMenu(); // name guessed
    // FUNCTION: GRACHTEN 0x00406cc0
    // CDifficultyMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00406e20
    // CDifficultyMenu::~CDifficultyMenu
    void VTable0x0c();          // vtable+0x0c, the three difficulties
    CString VTable0x18();       // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ec688
class CControlsMenu : public CSimpleMenu {
public:
    CControlsMenu(); // name guessed
    // FUNCTION: GRACHTEN 0x00406ce0
    // CControlsMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00406eb0
    // CControlsMenu::~CControlsMenu
    void VTable0x0c();            // vtable+0x0c, keyboard and joystick
    CString VTable0x18();     // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ec654
class CSoundVolumeMenu : public CSimpleMenu {
public:
    CSoundVolumeMenu(bool p_cdMusic); // name guessed
    // FUNCTION: GRACHTEN 0x00406bd0
    // CSoundVolumeMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00406bf0
    // CSoundVolumeMenu::~CSoundVolumeMenu
    void VTable0x0c();           // vtable+0x0c, five volumes, the current one chosen
    CString VTable0x18();        // vtable+0x18
    undefined4 VTable0x1c(); // vtable+0x1c
    int VTable0x24();        // vtable+0x24

    bool m_unk0x9c; // 0x9c, name guessed: set for the CD music, clear for the sound effects
};

// Both CChampionshipMenu and CTrackMenu choose their slot 0x1c value from
// CGrachtenApp's member at 0xc0 (2 to 5, and 6 to 9).
inline bool IsUnk0x51ff70(int p_a, int p_b, int p_c, int p_d) // name guessed
{
    return theApp.m_unk0xc0 == p_a || theApp.m_unk0xc0 == p_b || theApp.m_unk0xc0 == p_c || theApp.m_unk0xc0 == p_d;
}

// The members of CMenuHistory::s_items in menumodule.cpp. Names guessed.
// VC6 registers the guarded cleanup of CMenuHistory::s_items with atexit.
// TEMPLATE: GRACHTEN 0x00419f50
// $E30

// GLOBAL: GRACHTEN 0x005209a0
// $S31

// The destructor follows the guarded exit code at 0x00419f50.
// TEMPLATE: GRACHTEN 0x00419f70
// ??1?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@std@@QAE@XZ

// _Tree::insert
// TEMPLATE: GRACHTEN 0x0041b730
// ?insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@3@U?$less@VCString@@@3@V?$allocator@H@3@@std@@QAE?AU?$pair@Viterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map1af03554

// erase(iterator)
// TEMPLATE: GRACHTEN 0x0041b970
// ?erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@3@U?$less@VCString@@@3@V?$allocator@H@3@@std@@QAE?AViterator@12@V312@@Z

// _Erase
// TEMPLATE: GRACHTEN 0x0041bd50
// ?_Erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@3@U?$less@VCString@@@3@V?$allocator@H@3@@std@@IAEXPAU_Node@12@@Z

// _Insert
// TEMPLATE: GRACHTEN 0x0041c010
// ?_Insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@3@U?$less@VCString@@@3@V?$allocator@H@3@@std@@IAE?AViterator@12@PAU_Node@12@0ABU?$pair@$$CBVCString@@H@2@@Z

// _Lbound
// TEMPLATE: GRACHTEN 0x0041c250
// ?_Lbound@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@3@U?$less@VCString@@@3@V?$allocator@H@3@@std@@IBEPAU_Node@12@ABVCString@@@Z

// _Buynode
// TEMPLATE: GRACHTEN 0x0041c350
// ?_Buynode@?$_Tree@VCString@@U?$pair@$$CBVCString@@H@std@@U_Kfn@?$map@VCString@@HU?$less@VCString@@@std@@V?$allocator@H@3@@3@U?$less@VCString@@@3@V?$allocator@H@3@@std@@IAEPAU_Node@12@PAU312@D@Z

// _Construct of a value
// TEMPLATE: GRACHTEN 0x0041c3d0
// ?_Construct@std@@YAXPAU?$pair@$$CBVCString@@H@1@ABU21@@Z

#endif // MENU_H
