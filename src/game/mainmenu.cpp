#include "menu.h"
#include "game.h"
#include "grachtenapp.h" // theApp.m_config
#include "gameconfig.h"
#include "sound.h"
#include "engine/methreedwords.h"
#include "engine/mevector3.h"
#include "library/queue.h"

#include <string.h>

extern undefined4 g_unk0x522d4c; // engine/mematerial.cpp

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005208b0
static MEVector3 g_unk0x5208b0 = MEVector3(-0.4f, 0.24f, -2.34f);

// Parentheses on the first square make VC6 store z and square y first. Name guessed.
static inline MEVector3 Unit(const MEVector3& p_vector)
{
    float length = sqrt((p_vector.m_y * p_vector.m_y) + p_vector.m_z * p_vector.m_z + p_vector.m_x * p_vector.m_x); // name guessed
    return p_vector * (1.0f / length);
}

// The direction from a point to g_unk0x5208b0.
// GLOBAL: GRACHTEN 0x005208a0
static MEVector3 g_unk0x5208a0 = Unit(g_unk0x5208b0 - MEVector3(0.04f, -2.14f, -1.72f));

// The starting values, also put back by VTable0x2c.
// GLOBAL: GRACHTEN 0x004ecae4
static const float g_unk0x4ecae4 = 3.5f;

// GLOBAL: GRACHTEN 0x004ecae8
static const float g_unk0x4ecae8 = 0.5f;

// GLOBAL: GRACHTEN 0x004ecaec
static const float g_unk0x4ecaec = 0.628318548f;

// GLOBAL: GRACHTEN 0x004ecaf0
static const float g_creditsAcceleration = -7.5f; // name guessed

// GLOBAL: GRACHTEN 0x004ecb88
static const double g_menuPeriod = 3600.0; // name guessed: seconds before the animation clock wraps

// The menu builds the rotation as a temporary and copies it into the
// argument slot. The position is built directly in its slot. Name guessed.
struct CMainMenuRotation { // SIZE 0x0c
    CMainMenuRotation(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

DECOMP_SIZE_ASSERT(MEVector3, 0x0c)
DECOMP_SIZE_ASSERT(CMainMenuRotation, 0x0c)
DECOMP_SIZE_ASSERT(CMainMenuItem, 0x20)
DECOMP_SIZE_ASSERT(CMainMenu, 0xa4)

// FUNCTION: GRACHTEN 0x00417ca0
CMainMenuItem::CMainMenuItem(int p_id, CMainMenuRotation p_rotation, CThreeDwords p_position, const char* p_file) :
    m_id(p_id)
{
    // The two vectors are copied differently in the original: the turn as a
    // whole, the place one value at a time.
    memcpy(&m_rotation, &p_rotation, sizeof(m_rotation));
    m_position.m_x = p_position.m_unk0x00;
    m_position.m_y = p_position.m_unk0x04;
    m_position.m_z = p_position.m_unk0x08;
    m_file = p_file;
}

// The seven items of the main menu, around a circle a seventh of a turn apart.
// name guessed
// GLOBAL: GRACHTEN 0x005208c0
static CMainMenuItem g_mainMenuItems[] = {
    CMainMenuItem(101, CMainMenuRotation(-1.5707964f, 0.0f, 0.0f), CThreeDwords(-14.0f, 0.0f, 1.6f), "Media\\Menu\\Main\\champion.meo"),
    CMainMenuItem(102, CMainMenuRotation(-0.67319846f, 0.0f, 0.0f), CThreeDwords(-7.6f, 0.0f, 12.0f), "Media\\Menu\\Main\\timetrial.meo"),
    CMainMenuItem(201, CMainMenuRotation(0.22439948f, 0.0f, 0.0f), CThreeDwords(4.6f, 0.0f, 13.4f), "Media\\Menu\\Main\\sights.meo"),
    CMainMenuItem(401, CMainMenuRotation(1.1219974f, 0.0f, 0.0f), CThreeDwords(13.4f, 0.0f, 4.8f), "Media\\Menu\\Main\\hiscore.meo"),
    CMainMenuItem(501, CMainMenuRotation(2.9171932f, 0.0f, 0.0f), CThreeDwords(12.0f, 0.0f, -7.6f), "Media\\Menu\\Main\\options.meo"),
    CMainMenuItem(801, CMainMenuRotation(2.0195954f, 0.0f, 0.0f), CThreeDwords(1.6f, 0.0f, -14.0f), "Media\\Menu\\Main\\credits.meo"),
    CMainMenuItem(701, CMainMenuRotation(3.8147912f, 0.0f, 0.0f), CThreeDwords(-10.0f, 0.0f, -10.0f), "Media\\Menu\\Main\\exit.meo")
};

// FUNCTION: GRACHTEN 0x00417d80
CMainMenu::CMainMenu() :
    m_unk0x8c(g_unk0x4ecae4), m_unk0x90(g_unk0x4ecae8), m_unk0x94(0.0f), m_unk0x98(g_unk0x4ecaec), m_unk0x9c(0),
    m_unk0xa0(0.0f)
{
}

// FUNCTION: GRACHTEN 0x00417dd0
CString CMainMenu::VTable0x18()
{
    return "MainMenu";
}

// FUNCTION: GRACHTEN 0x00417e00
undefined4 CMainMenu::VTable0x1c()
{
    return 0x272b;
}

// FUNCTION: GRACHTEN 0x00417e10
int CMainMenu::VTable0x24()
{
    return 9;
}

// FUNCTION: GRACHTEN 0x00417e30
int CMainMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    if (m_unk0xa0 > 120.0f) {
        SetState(5);
        return 8;
    }
    if (m_unk0x18 && m_unk0x18->m_unk0x30) {
        switch (m_unk0x18->m_unk0x30->m_index) {
        case 101:
            SetState(6);
            return 1;
        case 102:
            SetState(6);
            return 2;
        case 201:
            SetState(6);
            return 3;
        case 401:
            SetState(6);
            return 5;
        case 501:
            SetState(6);
            return 4;
        case 801:
            SetState(6);
            return 7;
        case 701:
            SetState(5);
            return 9;
        case 702:
            m_unk0x18->GoBack();
            break;
        }
    }
    return 0;
}

// The four middle models call the three-float constructor here. name guessed
#pragma inline_depth(0)
static inline MEVector3 MenuPosition(const METransform& p_matrix)
{
    return MEVector3(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}
#pragma inline_depth()

// name guessed
static inline MEModelControl* FindMenuModel(MEContainerControl* p_parent, const CString& p_name)
{
    return (MEModelControl*) p_parent->FindByName(p_name);
}

// name guessed
static inline void SetMenuTransform(MEControl* p_control, const METransform& p_matrix)
{
    p_control->m_matrix = p_matrix;
}

// Replace a layer's key frames with just its current transform. names guessed
static inline void SetLayerTransform(MEModelPart* p_part, const METransform& p_transform)
{
    p_part->m_unk0x3c.clear();
    p_part->m_unk0x3c.push_back(MEModelPartUnk0x3c(0.0f, p_transform));
}

// Animates the seven models around the menu and counts idle seconds for
// the demo. The credits and options use each other's base rotations.
// names guessed
// FUNCTION: GRACHTEN 0x00417f20
void CMainMenu::VTable0x2c()
{
    float time = fmod(g_game->GetTime() * 0.001f, g_menuPeriod); // name guessed
    int frameTime = g_game->m_frameTime; // name guessed
    float dt = min(0.5f, frameTime * 0.001f); // name guessed
    if (m_unk0x18 && m_unk0x18->m_unk0x0c) {
        if (m_unk0x18->m_unk0x0c->FUN_0041ecc0() || m_unk0x18->m_unk0x0c->FUN_0041ec80()) {
            m_unk0xa0 = 0.0f;
        }
        else {
            m_unk0xa0 += dt;
        }
    }

    MEVector3 turn(sin(3.0f * time) * (3.1415927f * 0.2f), 0.0f, 0.0f); // name guessed
    MEModelControl* control = FindMenuModel(m_unk0x3c, "Model \"champion.meo\""); // name guessed
    if (control) {
        static const float spinRate = 2.3561945f; // name guessed: radians per second
        MEVector3 position = control->m_matrix.GetTranslation(); // name guessed
        float angle = time; // name guessed
        angle *= spinRate;
        SetMenuTransform(control, METransform(MEVector3(angle, 0.0f, 0.0f), position));
    }

    control = FindMenuModel(m_unk0x3c, "Model \"timetrial.meo\"");
    if (control) {
        MEModelPart* part = control->GetModel()->FindPart("Layer 1.0"); // name guessed
        if (part) {
            SetLayerTransform(part, METransform(MEVector3(0.0f, 0.0f, -6.2831855f * time), MEVector3(0.0f, -0.55f, 0.0f))
                * METransform(MEVector3(0.0f, 0.6f, -0.7f)));
        }
        SetMenuTransform(control, METransform(g_mainMenuItems[1].m_rotation + turn, MenuPosition(control->m_matrix)));
    }

    control = FindMenuModel(m_unk0x3c, "Model \"sights.meo\"");
    if (control) {
        SetMenuTransform(control, METransform(g_mainMenuItems[2].m_rotation
            + MEVector3(sin(2.0f * time) * (3.1415927f * 0.1f) - 0.5, sin(3.0f * time) * (3.1415927f * 0.05f), 0.0f),
            MenuPosition(control->m_matrix)));
    }

    control = FindMenuModel(m_unk0x3c, "Model \"hiscore.meo\"");
    if (control) {
        SetMenuTransform(control, METransform(g_mainMenuItems[3].m_rotation
            + MEVector3(sin(3.0f * time) * (3.1415927f * 0.1f), 0.0f, 0.0f), MenuPosition(control->m_matrix)));
    }
    // The game assumes the high score model exists when the champagne is enabled.
    if (m_unk0x9c) {
        SetMenuTransform(m_unk0x9c, control->m_matrix * METransform(g_unk0x5208b0));
        m_unk0x9c->m_unk0x114 = MEVector3(0.0f, 2.0 * sin(4.0f * time) + 1.0, 0.0f);
    }

    control = FindMenuModel(m_unk0x3c, "Model \"credits.meo\"");
    if (control) {
        MEModelPart* part = control->GetModel()->FindPart("Layer 1.0"); // name guessed
        if (part) {
            if (m_unk0x90 > 0.0f) {
                m_unk0x90 -= dt;
            }
            else {
                m_unk0x8c -= dt;
                m_unk0x98 += (m_unk0x94 + g_creditsAcceleration * dt * 0.5f) * dt;
                m_unk0x94 += g_creditsAcceleration * dt;
                if (m_unk0x98 <= 0.0f) {
                    m_unk0x98 = 0.0f;
                    m_unk0x94 *= -0.5f;
                }
                if (m_unk0x8c <= 0.0f) {
                    m_unk0x8c = g_unk0x4ecae4;
                    m_unk0x90 = g_unk0x4ecae8;
                    m_unk0x98 = g_unk0x4ecaec;
                    m_unk0x94 = 0.0f;
                }
            }
            SetLayerTransform(part, METransform(MEVector3(0.0f, 0.0f, m_unk0x98), MEVector3(-2.28f, 0.626f, 0.0f)));
        }
        SetMenuTransform(control, METransform(g_mainMenuItems[4].m_rotation + turn, MenuPosition(control->m_matrix)));
    }

    control = FindMenuModel(m_unk0x3c, "Model \"options.meo\"");
    if (control) {
        MEModelPart* part = control->GetModel()->FindPart("Layer 1.0"); // name guessed
        if (part) {
            SetLayerTransform(part, METransform(MEVector3(0.0f, 0.0f, time * 1.5707964f), MEVector3(-0.45f, 0.8f, 0.55f)));
        }
        part = control->GetModel()->FindPart("Layer 2.0");
        if (part) {
            SetLayerTransform(part, METransform(MEVector3(0.0f, 0.0f, time * 3.1415927f), MEVector3(-1.75f, -0.05f, 0.15f)));
        }
        SetMenuTransform(control, METransform(g_mainMenuItems[5].m_rotation + turn + MEVector3(0.0f, -0.3f, 0.0f),
            control->m_matrix.GetPosition()));
    }

    control = FindMenuModel(m_unk0x3c, "Model \"exit.meo\"");
    if (control) {
        SetMenuTransform(control, METransform(g_mainMenuItems[6].m_rotation + turn,
            control->m_matrix.GetPosition()));
    }
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    CMenuModule::VTable0x2c();
}

// name guessed
static inline MEPivotFocusCam* MenuCameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_unk0x00;
}

// Builds the main menu's world: the model of every item, the champagne at the
// high scores when there is a 3D API, the camera and the menu from main.mnu.
// Then it walks the menu's pages and gives every page and item whose name
// GetItemId knows the text of that string. names guessed
// FUNCTION: GRACHTEN 0x004189b0
void CMainMenu::VTable0x0c()
{
    CMenuModule::VTable0x0c();
    m_unk0x44 = 0.7853982f; // pi / 4
    undefined4 saved = g_unk0x522d4c; // name guessed
    g_unk0x522d4c = 0;
    for (int n = 0; n < sizeof(g_mainMenuItems) / sizeof(g_mainMenuItems[0]); n++) {
        CMainMenuItem& item = g_mainMenuItems[n]; // name guessed
        m_unk0x3c->AddChild(new MEModelControl(METransform(item.m_rotation, item.m_position), item.m_file));
    }
    if (!theApp.m_config.m_display.HasNoAPI()) {
        m_unk0x9c = MECreateEffect(
            METransform(g_mainMenuItems[3].m_rotation, g_mainMenuItems[3].m_position), (const CThreeDwords&) g_unk0x5208a0,
            "Media\\Menu\\Main\\Champagne.iff"
        );
        m_unk0x3c->AddChild(m_unk0x9c);
    }
    g_unk0x522d4c = saved;

    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->VTable0x5c(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_unk0x30.Get();
        p_control->VTable0x50(CThreeDwords(0.0f, 0.0f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_unk0x30.Get();
        p_control->VTable0x58(CThreeDwords(), 1);
        m_unk0x30.m_unk0x00->VTable0x54(0.0f, true);
    }
    m_unk0x18 = new CMenuModuleUnk0x18((undefined4) m_unk0x3c, MenuCameraOf(m_unk0x30), "Media\\Menu\\Main\\main.mnu");
    if (m_unk0x18) {
        FUN_0041b400();
        m_unk0x18->SetUnk0x10(MEVector3(0.0f, 0.0f, 0.0f));
        std::queue<CMenuModuleUnk0x18::Page*> pages; // name guessed: the pages still to visit
        if (m_unk0x18->GetUnk0x1c()) {
            pages.push(m_unk0x18->GetUnk0x1c());
            while (!pages.empty()) {
                int id = GetItemId(pages.front()->m_unk0x04); // name guessed
                if (id != 1) {
                    pages.front()->SetTitle(g_stringTable.GetString(id));
                }
                for (int i = 0; i < pages.front()->Count(); i++) {
                    id = GetItemId(pages.front()->Get(i)->m_unk0x08);
                    if (id != 1) {
                        pages.front()->Get(i)->m_unk0x08 = g_stringTable.GetString(id);
                    }
                    if (pages.front()->Get(i)->m_unk0x18) {
                        pages.push(pages.front()->Get(i)->m_unk0x18);
                    }
                }
                pages.pop();
            }
        }
    }
}

// The text or item number of an object of the menu's scene, by its name.
// names guessed
// FUNCTION: GRACHTEN 0x00418ee0
int CMainMenu::GetItemId(const CString& p_name)
{
    if (p_name == "maintitle") {
        return 10056;
    }
    if (p_name == "championship") {
        return 10057;
    }
    if (p_name == "singlerace") {
        return 10058;
    }
    if (p_name == "practice") {
        return 10059;
    }
    if (p_name == "highscore") {
        return 10060;
    }
    if (p_name == "credits") {
        return 10061;
    }
    if (p_name == "options") {
        return 10062;
    }
    if (p_name == "exit") {
        return 10063;
    }
    if (p_name == "exittitle") {
        return 10064;
    }
    if (p_name == "exityes") {
        return 2;
    }
    if (p_name == "exitno") {
        return 3;
    }
    return 1;
}

// The original slot jumps to CMenuModule::VTable0x20 (0x0041ac00); the
// linker folded the CMainMenu copy into the base function, leaving a jump.
// Calling the base the same way makes VC6 jump there too.
// FUNCTION: GRACHTEN 0x00419030
int CMainMenu::VTable0x20()
{
    return CMenuModule::VTable0x20();
}

// The same code as CTrackMenu::VTable0x10 (0x0041e350); the linker kept that copy.
void CMainMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}
