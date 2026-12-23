#include <afx.h>
#include <map>

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The menu items' map
// builds its tree with it; the exe folded its constructor into the dialog
// map's (0x0041b690).
template<>
inline void _Tree<CString, pair<const CString, int>, map<CString, int, less<CString>, allocator<int> >::_Kfn,
    less<CString>, allocator<int> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// The menu selection table is shared by the menus and the application
// cleanup. A class static gives it the guarded exit path at 0x00419f50.
// Names guessed.
struct CMenuHistory {
    typedef std::map<CString, int> Items; // name guessed
    static Items s_items; // name guessed
};

// The item each menu was on, by the menu's name. names guessed
// GLOBAL: GRACHTEN 0x005209a8
CMenuHistory::Items CMenuHistory::s_items; // name guessed

// Parse the selection table before the game headers to keep the separate
// VC6 exit routine for its map.
#include "engine/meinput.h"
#include "engine/audio/meaudio.h"
#include "menu.h"
#include "hudstyle.h"
#include "game.h"
#include "helptextcontrol.h"
#include "unknowns.h"
#include "profilelist.h"

// The menu page's textures, font, sizes and colours. Names guessed.

// GLOBAL: GRACHTEN 0x0050c944
static const char* g_boxTexture = "textbox.bmp";

// GLOBAL: GRACHTEN 0x0050c948
static const char* g_boxAlpha = "textbox_alpha.bmp";

// GLOBAL: GRACHTEN 0x0050c94c
static const char* g_boxFont = "Media\\textures\\Font_Shadow.bmp";

// GLOBAL: GRACHTEN 0x004ecbb8
static const float g_lineSpace = -0.003f;

// GLOBAL: GRACHTEN 0x004ecbbc
static const float g_border = 0.009375f;

// GLOBAL: GRACHTEN 0x004ecbc0
static const float g_columnWidth = 0.25f;

// The first and subsequent delays when a key stays down. Keeping both
// beside the page constants also preserves the alignment of the shared
// 3.0 after the missile control vtable. Names guessed.
// GLOBAL: GRACHTEN 0x004ecbc4
static const float g_initialKeyDelay = 0.5f;

// GLOBAL: GRACHTEN 0x004ecbc8
static const float g_repeatKeyDelay = 0.2f; // name guessed

// GLOBAL: GRACHTEN 0x005209d8
static MESize2 g_pageTextSize = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x005209d0
static MESize2 g_pageTitleSize = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x005209c8
static MESize2 g_pageOffset = MESize2(-0.025f, 0.025f);

// GLOBAL: GRACHTEN 0x005209c4
static MEColor g_itemColor = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x005209c0
static MEColor g_disabledColor = MEColor(0x00, 0x00, 0x00);

// GLOBAL: GRACHTEN 0x005209bc
static MEColor g_titleColor = MEColor(0xb1, 0xcd, 0xff);

// The struct the colour callback below writes: two unknown dwords and three
// colours. The real size is not known, only that it reaches 0x14. names guessed
struct MEColorCallbackData { // name guessed
    int m_unk0x00;     // name guessed
    int m_unk0x04;     // name guessed
    MEColor m_unk0x08; // name guessed
    MEColor m_unk0x0c; // name guessed
    MEColor m_unk0x10; // name guessed
};

// The championship and character menus register this through slot 0x34 of the
// object's vtable (0x00415cfb and 0x004165ac); what the object is and when the
// callback runs is not known yet. name guessed
// FUNCTION: GRACHTEN 0x0041a040
void FUN_0041a040(MEColorCallbackData* p_data)
{
    p_data->m_unk0x08 = MEColor(0x1f, 0x1f, 0x1f);
    p_data->m_unk0x0c = MEColor(0x1f, 0x1f, 0x1f);
    p_data->m_unk0x10 = MEColor(0x00, 0x00, 0x00);
}

// Our build emits the vtable and the scalar deleting destructor only for a
// class with a constructor in the source.
// FUNCTION: GRACHTEN 0x0041a0a0
CMenuModule::CMenuModule() :
    m_unk0x18(NULL), m_unk0x1c(0), m_unk0x20(0), m_unk0x3c(0), m_unk0x40(200.0f), m_unk0x44(1.5707964f),
    m_unk0x48(0), m_unk0x7c(0), m_unk0x80(0), m_unk0x84(0.0f), m_unk0x88(false), m_unk0x89(false),
    m_unk0x8a(false), m_unk0x8b(false)
{
}

// FUNCTION: GRACHTEN 0x0041a1d0
CMenuModule::~CMenuModule()
{
    if (g_world) {
        g_world->ReleaseCount();
        g_world = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0041a310
void CMenuModule::VTable0x10()
{
    delete m_unk0x18;
    m_unk0x18 = NULL;
    m_unk0x30.Clear();
}

// name guessed
static inline MEPivotFocusCam* MenuCameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_unk0x00;
}

// FUNCTION: GRACHTEN 0x0041a360
void CMenuModule::VTable0x0c()
{
    m_unk0x7c = 1;
    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->ReleaseCount();
            g_world = NULL;
        }
        g_world = world;
        ((CRefHolder*) &g_world)->AddRefHolder();
    }
    CShutterControl* shutter = new CShutterControl(); // name guessed
    if (m_unk0x2c != shutter) {
        if (m_unk0x2c) {
            m_unk0x2c->ReleaseCount();
            m_unk0x2c.m_ptr = NULL;
        }
        m_unk0x2c.m_ptr = shutter;
        ((CRefHolder*) &m_unk0x2c)->AddRefHolder();
    }
    g_world->AddChild(m_unk0x2c);
    m_unk0x3c = new MEContainerControl(METransform(), MEVector3(0.0f, 0.0f, 0.0f));
    g_world->AddChild(m_unk0x3c);
    g_world->AddChild(new MEBackground(g_colorWhite, "Background.bmp"));
    MEPivotFocusCam* camera = new MEPivotFocusCam(CThreeDwords(), CThreeDwords(), 0.0f); // name guessed
    if (m_unk0x30.m_unk0x00 != camera) {
        if (m_unk0x30.m_unk0x00) {
            m_unk0x30.m_unk0x00->ReleaseCount();
            m_unk0x30.m_unk0x00 = NULL;
        }
        m_unk0x30.m_unk0x00 = camera;
        ((CRefHolder*) &m_unk0x30)->AddRefHolder();
    }
    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->VTable0x5c(0.003f);
    }
    g_world->AddChild(MenuCameraOf(m_unk0x30));
    m_unk0x34 = new MEAmbientLightControl(g_colorWhite, 0.5f, NULL);
    m_unk0x38 = new MEDirectionalLightControl(g_colorWhite, 0.4f, MEVector3(0.0f, 0.0f, 1.0f), NULL);
}

// name guessed
static inline void SetPageBorder(CTextBoxControl* p_box, const RECT& p_viewport)
{
    MEVector2 border;
    border.m_y = g_border / ((float) (p_viewport.bottom - p_viewport.top) / (p_viewport.right - p_viewport.left));
    border.m_x = g_border;
    p_box->m_unk0xcc = border;
}

// name guessed
static inline const MERefPtr<CTextBoxControl>& PageBox(CMenuModule* p_module)
{
    return p_module->m_unk0x28;
}

// name guessed
static inline void SetLineSpace(CTextBoxControl* p_box, float p_space)
{
    p_box->m_unk0x124 = p_space;
}

// name guessed
static inline const char* PageTitle(CMenuModuleUnk0x18::Page* p_page)
{
    return p_page->m_unk0x04;
}

// Align the page with the top right before applying the inset. name guessed
static inline MEVector2 PageOrigin(CTextBoxControl* p_box)
{
    return MEVector2(1.0f - p_box->GetSize().m_x, 0.0f);
}

// name guessed
static inline void PlacePage(const MERefPtr<CTextBoxControl>& p_box, const MEVector2& p_origin)
{
    MEVector2 position(p_origin.m_x + g_pageOffset.m_x, p_origin.m_y + g_pageOffset.m_y); // name guessed
    CTextBoxControl* box = p_box; // name guessed
    box->m_unk0xb0 = true;
    box->m_position = position;
}

// Replace the text box at the top right with the current page. Disabled
// items keep their black text even when highlighted. Clear and AddRefHolder
// stay out of line for both changes of the box pointer. Names guessed.
// FUNCTION: GRACHTEN 0x0041a6c0
void CMenuModule::ShowPage()
{
    MERefPtr<CTextBoxControl>& box = m_unk0x28; // name guessed
    if (box) {
        box->FUN_00450080();
#pragma inline_depth(0)
        if (box.m_ptr != NULL) {
            box.Clear();
            box.m_ptr = NULL;
            box.AddRefHolder();
        }
#pragma inline_depth()
    }
    CTextBoxControl* created = new CTextBoxControl( // name guessed
        g_boxTexture, g_boxAlpha, g_boxFont, g_pageTextSize, g_pageTitleSize
    );
#pragma inline_depth(0)
    if (box.m_ptr != created) {
        box.Clear();
        box.m_ptr = created;
        box.AddRefHolder();
    }
#pragma inline_depth()
    CTextBoxControl* title = box; // name guessed
    title->m_unk0x139 = g_titleColor;
    title->m_unk0x13d = g_titleColor;
    CTextBoxControl* highlight = box; // name guessed
    highlight->m_unk0x160 = true;
    highlight->m_unk0x161 = g_titleColor;
    SetLineSpace(box, g_lineSpace);
    SetPageBorder(box, g_unk0x522e6c->m_viewport);
    box->AddColumn(g_columnWidth, 2, true);
    box->SetTitle(std::string(PageTitle(m_unk0x18->GetPage())), true);
    for (int i = 0; i < m_unk0x18->GetPage()->Count(); i++) {
        if (m_unk0x18->GetPage()->Get(i)->m_active) {
            box->AddRow(g_itemColor, g_itemColor, true);
        }
        else {
            box->AddRow(g_disabledColor, g_disabledColor, false);
        }
        PageBox(this)->SetCell(0, i, std::string(m_unk0x18->GetPage()->Get(i)->m_unk0x08));
    }
    PlacePage(PageBox(this), PageOrigin(PageBox(this)));
    PageBox(this)->FUN_00450070();
    g_world->AddChild(PageBox(this));
    m_unk0x20 = m_unk0x18->GetPage();
}

// Leaves one state and enters another: state 2 puts the shutter away and shows
// the help text, state 3 hides the help text and shows the menu page again,
// state 5 records the time. names guessed
// FUNCTION: GRACHTEN 0x0041a9e0
void CMenuModule::SetState(int p_state) // name guessed
{
    if (p_state == m_unk0x7c) {
        return;
    }
    switch (p_state) {
    case 2:
        if (m_unk0x28) {
            m_unk0x28->VTable0x04();
            if (m_unk0x28) {
                m_unk0x28->ReleaseCount();
                m_unk0x28.m_ptr = NULL;
            }
        }
        if (!VTable0x18().IsEmpty() && m_unk0x24 == NULL) {
            CHelpTextControl* help = new CHelpTextControl(VTable0x1c()); // name guessed
            if (m_unk0x24 != help) {
                if (m_unk0x24) {
                    m_unk0x24->ReleaseCount();
                    m_unk0x24.m_ptr = NULL;
                }
                m_unk0x24.m_ptr = help;
                if (help) {
                    help->AddRef();
                }
            }
            g_world->AddChild(m_unk0x24);
        }
        break;
    case 3:
        if (m_unk0x24) {
            m_unk0x24->VTable0x04();
            m_unk0x24.Clear();
        }
        ShowPage();
        break;
    case 5:
        m_unk0x80 = g_game->m_time;
        break;
    }
    m_unk0x7c = p_state;
}

// FUNCTION: GRACHTEN 0x0041ab50
int CMenuModule::UpdateMusic()
{
    CModule::UpdateMusic();
    if (m_unk0x7c == 3) {
        m_unk0x48 = VTable0x20();
    }
    if (m_unk0x7c == 2 && g_activeInput && g_keyboard && m_unk0x18) {
        MEReadInput();
        if (g_keyboard->IsKeyDown(0x20) || g_keyboard->IsKeyDown(0x0d)) {
            m_unk0x8a = true;
            SetState(3);
        }
        else {
            m_unk0x8a = false;
        }
    }
    FUN_0041ae20();
    m_unk0x18->FUN_00414ce0();
    if (m_unk0x7c == 3) {
        m_unk0x48 = VTable0x28();
    }
    VTable0x2c();
    if (m_unk0x7c == 7) {
        return m_unk0x48;
    }
    return 0;
}

// The original loads the vtable for VTable0x24 into eax. A plain virtual call
// here makes VC6 load it into edx, so name the table in a local to get the
// same instruction.
// FUNCTION: GRACHTEN 0x0041ac00
int CMenuModule::VTable0x20()
{
    if (g_activeInput && g_keyboard && m_unk0x18) {
        MEReadInput();
        if (m_unk0x84 > 0.0f) {
            m_unk0x84 -= g_game->m_frameTime * 0.001f;
        }
        if (g_keyboard->IsKeyDown(VK_F1) && !VTable0x18().IsEmpty()) {
            SetState(2);
        }
        if (g_keyboard->IsKeyDown(VK_RIGHT) || g_keyboard->IsKeyDown(VK_DOWN)) {
            if (!m_unk0x88 || m_unk0x84 <= 0.0f) {
                m_unk0x84 = m_unk0x88 ? g_repeatKeyDelay : g_initialKeyDelay;
                m_unk0x88 = true;
                m_unk0x18->Next();
            }
        }
        else {
            m_unk0x88 = false;
        }
        if (g_keyboard->IsKeyDown(VK_LEFT) || g_keyboard->IsKeyDown(VK_UP)) {
            if (!m_unk0x89 || m_unk0x84 <= 0.0f) {
                m_unk0x84 = m_unk0x89 ? g_repeatKeyDelay : g_initialKeyDelay;
                m_unk0x89 = true;
                m_unk0x18->Previous();
            }
        }
        else {
            m_unk0x89 = false;
        }
        if (g_keyboard->IsKeyDown(VK_RETURN) || g_keyboard->IsKeyDown(VK_SPACE)) {
            if (!m_unk0x8a) {
                m_unk0x8a = true;
                m_unk0x18->Select();
            }
        }
        else {
            m_unk0x8a = false;
        }
        if (g_keyboard->IsKeyDown(VK_ESCAPE)) {
            if (!m_unk0x8b) {
                m_unk0x8b = true;
                // On the first page escape leaves the menu.
                if (m_unk0x18->GetCurrentItem() && m_unk0x18->GetCurrentItem()->m_unk0x14
                    && !m_unk0x18->GetCurrentItem()->m_unk0x14->m_unk0x00) {
                    SetState(6);
                    void** vtable = *(void***) this; // name guessed
                    return ((int (__fastcall *)(CMenuModule*)) vtable[9])(this);
                }
                m_unk0x18->GoBack();
            }
        }
        else {
            m_unk0x8b = false;
        }
    }
    return 0;
}

// Runs the menu's state: waits for the shutter to open or close and goes on
// to the next state. The help text comes up only in the main menu, and only
// until the profile has seen it. names guessed
// FUNCTION: GRACHTEN 0x0041ae20
void CMenuModule::FUN_0041ae20()
{
    switch (m_unk0x7c) {
    case 1:
        g_game->Update();
        g_game->Update();
        if (VTable0x18().CompareNoCase("MainMenu") == 0 && theApp.FUN_00405cc0()
            && !theApp.FUN_00405cc0()->FUN_0040d5f0(VTable0x18())) {
            CHelpTextControl* help = new CHelpTextControl(VTable0x1c()); // name guessed
            if (m_unk0x24 != help) {
                if (m_unk0x24) {
                    m_unk0x24->ReleaseCount();
                    m_unk0x24.m_ptr = NULL;
                }
                m_unk0x24.m_ptr = help;
                ((CRefHolder*) &m_unk0x24)->AddRefHolder();
            }
            g_world->AddChild(m_unk0x24);
        }
        SetState(4);
        break;
    case 4:
        if (m_unk0x2c->m_mode == 1) {
            if (VTable0x18().CompareNoCase("MainMenu") == 0 && theApp.FUN_00405cc0()
            && !theApp.FUN_00405cc0()->FUN_0040d5f0(VTable0x18())) {
                AddToList(theApp.FUN_00405cc0(), VTable0x18());
                SetState(2);
            }
            else {
                SetState(3);
            }
        }
        else if (m_unk0x2c->m_mode == 3) {
            if (m_unk0x2c) {
                m_unk0x2c->FUN_0044f290();
            }
        }
        break;
    case 5:
        if (g_game->m_time > m_unk0x80) {
            SetState(6);
        }
        break;
    case 6:
        if (m_unk0x2c->m_mode == 3) {
            SetState(7);
        }
        else if (m_unk0x2c->m_mode == 1) {
            if (m_unk0x2c) {
                m_unk0x2c->FUN_0044f2b0();
            }
        }
        break;
    }
}

// Shows which item of the page is the current one in the text box.
// FUNCTION: GRACHTEN 0x0041b150
int CMenuModule::VTable0x28()
{
    if (m_unk0x18) {
        CMenuModuleUnk0x18::Item* current = m_unk0x18->GetCurrentItem(); // name guessed
        if (m_unk0x28) {
            if (m_unk0x18->GetPage() != m_unk0x20) {
                ShowPage();
            }
            if (current) {
                int i;
                for (i = m_unk0x18->GetPage()->Count() - 1; i >= 0; i--) {
                    if (m_unk0x18->GetPage()->Get(i) == current) {
                        break;
                    }
                }
                m_unk0x28->SetHighlight(i);
            }
            else {
                m_unk0x28->SetHighlight(-1);
            }
        }
    }
    return 0;
}

// Draws the menu's 3D frame: updates the game and the world, clears the
// screen and sets the projection, points the menu's light away from the
// camera, and moves the audio listener with the camera. names guessed
// FUNCTION: GRACHTEN 0x0041b200
void CMenuModule::VTable0x2c()
{
    g_game->Update();
    g_world->VTable0x08();
    g_unk0x522e6c->VTable0x20(g_colorBlack);
    g_unk0x522e6c->VTable0x0c(0.1f, m_unk0x40, m_unk0x44);
    g_world->VTable0x48(MEWorldUnk0xb0(1));
    g_unk0x522e6c->VTable0x08(NULL);
    const METransform& camera = m_unk0x4c; // name guessed
    METransform view = camera;
    view.FUN_0046a9b0();
    g_unk0x522e6c->VTable0x14(view);
    if (m_unk0x38) {
        // The exe builds the direction with the out-of-line three-float
        // constructor (0x00413490, CThreeDwords) and normalises it with
        // MEVector3::GetNormalized (0x0041c460); the two classes are the same
        // twelve bytes, so the cast is ours. SetDirection takes the point
        // TransformPoint returns straight from its own stack slot.
        ((MEDirectionalLightControl*) ((CMenuControlHolder&) m_unk0x38).Get())->SetDirection(
            camera.TransformPoint(((MEVector3*) &CThreeDwords(-0.5f, -0.25f, -1.0f))->GetNormalized()));
    }
    g_unk0x522e6c->VTable0x38();
    g_world->VTable0x0c();
    g_unk0x522e6c->VTable0x3c();
    g_unk0x522e6c->VTable0x40();
    MEVector3 position = camera.GetPosition();
    MEVector3 axisZ = camera.GetAxisZ();
    MEVector3 axisY(camera.m_unk0x00[1], camera.m_unk0x00[5], camera.m_unk0x00[9]);
    MEListener* listener = g_audioManager->GetListener();
    listener->SetPosition(position.m_x, position.m_y, position.m_z);
    listener->SetOrientation(axisZ.m_x, axisZ.m_y, axisZ.m_z, axisY.m_x, axisY.m_y, axisY.m_z);
    listener->SetVelocity(0.0f, 0.0f, 0.0f);
    g_audioManager->Update();
}

// Puts the menu back on the item it was on last time, under the menu's
// name. name guessed
// FUNCTION: GRACHTEN 0x0041b400
void CMenuModule::FUN_0041b400() // name guessed
{
    CMenuHistory::Items::iterator it = CMenuHistory::s_items.find(VTable0x18()); // name guessed
    CMenuModuleUnk0x18* menu = m_unk0x18; // name guessed
    if (menu && it != CMenuHistory::s_items.end()) {
        menu->m_unk0x24 = it->second; // name guessed
        menu->VTable0x00(menu->GetCurrentItem(), false);
    }
}

// Remembers the item the menu is on under the menu's name. name guessed
// FUNCTION: GRACHTEN 0x0041b4c0
void CMenuModule::FUN_0041b4c0()
{
    if (m_unk0x18) {
        int item = m_unk0x18->m_unk0x24; // name guessed
        CMenuHistory::s_items[VTable0x18()] = item;
    }
}

// Forgets the remembered items; the app calls it when it ends. name guessed
// FUNCTION: GRACHTEN 0x0041b560
void FUN_0041b560()
{
    CMenuHistory::s_items.erase(CMenuHistory::s_items.begin(), CMenuHistory::s_items.end());
    CMenuHistory::s_items.clear();
}
