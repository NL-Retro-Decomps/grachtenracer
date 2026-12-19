#include "awardmodule.h"
#include "hudstyle.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "textboxcontrol.h"
#include "unknowns.h"
#include "torpedocontrol.h"
#include "watercontrol.h"
#include "engine/me3dapi.h"
#include "engine/mematerial.h"
#include "engine/mesplinenavigator.h"
#include "engine/meutil.h"
#include "engine/audio/meaudio.h"
#include "game.h"
#include "helptextcontrol.h"
#include "shuttercontrol.h"
#include "engine/meinput.h"
#include <string>
#include <vector>

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520cb8
static MESize2 g_unk0x520cb8 = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520cb0
static MESize2 g_unk0x520cb0 = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520cac
static MEColor g_unk0x520cac = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520ca8
static MEColor g_unk0x520ca8 = MEColor(0xb1, 0xcd, 0xff);

// The space between the result box's lines. name guessed
// GLOBAL: GRACHTEN 0x004ed0d4
static const float g_lineSpace = -0.003f;

// name guessed
// GLOBAL: GRACHTEN 0x004ed0d8
static const float g_border = 0.00625f;

// FUNCTION: GRACHTEN 0x0042dbf0
CAwardModule::CAwardModule()
    : m_unk0x20(150.0f), m_unk0x24(1.5707964f), m_unk0x28(0), m_unk0x5c(0), m_unk0x64(NULL), m_unk0x70(false)
{
}

// FUNCTION: GRACHTEN 0x0042dc70
CString CAwardModule::VTable0x18()
{
    return "Award";
}

// FUNCTION: GRACHTEN 0x0042dca0
undefined4 CAwardModule::VTable0x1c()
{
    return 0x2737;
}

// The award scene: the victory stand in front of a sky box, water around it,
// a camera on a spline, and the first three boats with their drivers on the
// stand, sorted by their points the way ShowResults sorts them. names guessed
// 97.50%: registers only. The original keeps the water slot's address in esi
// for the assignment, as a reference does, but a reference here changes the
// registers of the block after it; the permuter found only empty { } blocks.
// FUNCTION: GRACHTEN 0x0042ddd0
void CAwardModule::VTable0x0c()
{
    m_unk0x5c = 1;
    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->ReleaseCount();
        }
        g_world = world;
        ((CRefHolder*) &g_world)->AddRefHolder();
    }
    m_unk0x24 = 1.0471976f;
    CShutterControl* shutter = new CShutterControl(); // name guessed
    if (m_unk0x18.m_ptr != shutter) {
        if (m_unk0x18.m_ptr) {
            m_unk0x18.m_ptr->ReleaseCount();
            m_unk0x18.m_ptr = NULL;
        }
        m_unk0x18.m_ptr = shutter;
        ((CRefHolder*) &m_unk0x18)->AddRefHolder();
    }
    g_world->AddChild((MEControl*) (MEReferencable*) m_unk0x18);

    CString sky("MEDIA\\AWARDSCREEN\\FRONT.BMP"); // name guessed
    sky = MENormalizeName(sky);
    g_unk0x522d48 = (const char*) MEGetFolder(sky);
    g_world->AddChild(new MESkyBoxControl(MEGetFileName(sky), false));
    g_world->AddChild(new MEAmbientLightControl(g_colorWhite, 0.8f, NULL));
    g_world->AddChild(new MEDirectionalLightControl(g_colorWhite, 0.5f, MEVector3(0.510305f, 0.518743f, -0.685926f), NULL));
    g_world->AddChild(new MEModelControl(METransform(MEVector3(0.0f, 0.0f, 0.0f)), "Media/AwardScreen/victorystand.meo"));

    MECameraControl* camera = new MECameraControl(NULL); // name guessed
    if (m_unk0x1c.m_ptr != camera) {
        if (m_unk0x1c.m_ptr) {
            m_unk0x1c.m_ptr->ReleaseCount();
            m_unk0x1c.m_ptr = NULL;
        }
        m_unk0x1c.m_ptr = camera;
        ((CRefHolder*) &m_unk0x1c)->AddRefHolder();
    }
    CString motion("Media/AwardScreen/Camvictorymotion.mes"); // name guessed
    motion = MENormalizeName(motion);
    m_unk0x68 = new MESplineNavigator((MEControl*) m_unk0x1c.m_ptr, (undefined4) (const char*) motion);
    m_unk0x68->m_loop = false;
    m_unk0x68->m_active = true;
    g_world->AddChild((MEControl*) (MEReferencable*) m_unk0x1c);

    m_unk0x64 = g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = new CItemSource();
    CWaterControl* water = new CWaterControl(); // name guessed
    if (g_objectList.m_unk0x00->m_unk0x20.m_ptr != water) {
        if (g_objectList.m_unk0x00->m_unk0x20.m_ptr) {
            g_objectList.m_unk0x00->m_unk0x20.m_ptr->ReleaseCount();
            g_objectList.m_unk0x00->m_unk0x20.m_ptr = NULL;
        }
        g_objectList.m_unk0x00->m_unk0x20.m_ptr = water;
        ((CRefHolder*) &g_objectList.m_unk0x00->m_unk0x20)->AddRefHolder();
    }
    if (g_objectList.m_unk0x00->m_unk0x20) {
        g_objectList.m_unk0x00->m_unk0x20->SetQuality(1);
        g_objectList.m_unk0x00->m_unk0x20->m_unk0xa0 = 256;
        g_objectList.m_unk0x00->m_unk0x20->m_unk0xa8 = 40;
        g_objectList.m_unk0x00->m_unk0x20->m_unk0xa4 = 40;
        g_objectList.m_unk0x00->m_unk0x20->FUN_00455890();
        MEVector2 corner(m_unk0x20, m_unk0x20); // name guessed
        g_objectList.m_unk0x00->m_unk0x20->FUN_004561a0(MEVector2(-m_unk0x20, -m_unk0x20), corner);
        g_world->AddChild(g_objectList.m_unk0x00->m_unk0x20);
    }

    if (((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size() != 0) {
        std::vector<CObjectEntry*> entries; // name guessed
        unsigned long i;
        for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
            entries.push_back(&g_objectList.m_block.m_first[i]);
        }
        if (entries.end() - entries.begin() > 1) {
            CObjectEntry** low = entries.begin();   // name guessed
            CObjectEntry** last = entries.end() - 1; // name guessed
            CObjectEntry** high = entries.end() - 1; // name guessed
            while (low < high) {
                CObjectEntry** swapped = NULL; // name guessed
                CObjectEntry** p;
                for (p = low; p < high; p++) {
                    CObjectEntry* next = p[1]; // name guessed
                    CObjectEntry* entry = p[0]; // name guessed
                    if ((long) next->m_unk0x0c[7] > (long) entry->m_unk0x0c[7]) {
                        p[0] = next;
                        p[1] = entry;
                        swapped = p;
                    }
                }
                high = swapped;
                swapped = last;
                for (p = high; p > low; p--) {
                    CObjectEntry* previous = p[-1]; // name guessed
                    CObjectEntry* entry = p[0]; // name guessed
                    if ((long) entry->m_unk0x0c[7] > (long) previous->m_unk0x0c[7]) {
                        p[-1] = entry;
                        p[0] = previous;
                        swapped = p;
                    }
                }
                low = swapped;
            }
        }

        // The winner in the middle, the second on the left, the third on the
        // right, each a driver over a boat. names guessed
        g_world->AddChild(new MEModelControl(
            METransform(MEVector3(0.0f, 2.68f, 2.8f)), ((CGameInfoWide*) entries[0]->m_unk0x04)->m_unk0x4c
        ));
        g_world->AddChild(new CFakeFloatingControl(
            METransform(MEVector3(0.0f, 0.0f, -2.0f)), ((CGameInfoWide*) entries[0]->m_unk0x04)->m_unk0x00
        ));
        g_world->AddChild(new MEModelControl(
            METransform(MEVector3(-1.07f, 2.187f, 2.8f)), ((CGameInfoWide*) entries[1]->m_unk0x04)->m_unk0x4c
        ));
        g_world->AddChild(new CFakeFloatingControl(
            METransform(MEVector3(0.43633232f, 0.0f, 0.0f), MEVector3(-3.0f, 0.0f, -2.0f)),
            ((CGameInfoWide*) entries[1]->m_unk0x04)->m_unk0x00
        ));
        g_world->AddChild(new MEModelControl(
            METransform(MEVector3(0.99f, 2.19f, 2.81f)), ((CGameInfoWide*) entries[2]->m_unk0x04)->m_unk0x4c
        ));
        g_world->AddChild(new CFakeFloatingControl(
            METransform(MEVector3(-0.43633232f, 0.0f, 0.0f), MEVector3(3.0f, 0.0f, -2.0f)),
            ((CGameInfoWide*) entries[2]->m_unk0x04)->m_unk0x00
        ));
    }
    ShowResults();
}

// FUNCTION: GRACHTEN 0x0042e840
void CAwardModule::VTable0x10()
{
    if (m_unk0x74) {
        m_unk0x74->VTable0x04();
        m_unk0x74.Clear();
    }
    if (m_unk0x78) {
        m_unk0x78->VTable0x04();
        m_unk0x78.Clear();
    }
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;
    g_objectList.m_unk0x00 = m_unk0x64;
}

// The shutter at 0x18. name guessed
static inline CShutterControl* ShutterOf(CAwardModule* p_module)
{
    return (CShutterControl*) (MEReferencable*) p_module->m_unk0x18;
}

// Shows or hides the result box and the line under it. names guessed
static inline void ShowResultBoxes(CAwardModule* p_module, bool p_show)
{
    p_module->m_unk0x78->m_unk0x19 = p_show;
    p_module->m_unk0x74->m_unk0x19 = p_show;
}

// Goes to another state; state 7 ends the module (0x28 is what UpdateMusic
// returns). names guessed
inline void CAwardModule::SetState(int p_state)
{
    if (m_unk0x5c != p_state) {
        m_unk0x5c = p_state;
        if (p_state == 7) {
            m_unk0x28 = 0x18;
        }
    }
}

// Runs the award scene's state, like the menu module's: 1 starts, 4 waits
// for the shutter to open, 3 shows the results until a key is pressed
// (escape, space or return; F1 brings up the help text, state 2, which
// space or return closes again), 6 waits for the shutter to close and 7
// leaves. names guessed
// FUNCTION: GRACHTEN 0x0042e8e0
void CAwardModule::FUN_0042e8e0()
{
    if (g_unk0x5226d4 && g_keyboard) {
        MEReadInput();
    }
    switch (m_unk0x5c) {
    case 1:
        g_game->Update();
        g_game->Update();
        SetState(4);
        break;
    case 4:
        if (ShutterOf(this)->m_mode == 1) {
            ShowResultBoxes(this, true);
            SetState(3);
        }
        else if (ShutterOf(this)->m_mode == 3) {
            if (ShutterOf(this)) {
                ShutterOf(this)->FUN_0044f290();
            }
        }
        break;
    case 2:
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_RETURN)) {
            m_unk0x70 = true;
            if (m_unk0x6c) {
                ((MEControl*) (MEReferencable*) m_unk0x6c)->VTable0x04();
                // The exe calls the pointer's helpers here.
#pragma inline_depth(0)
                if (m_unk0x6c.m_ptr != NULL) {
                    m_unk0x6c.Clear();
                    m_unk0x6c.m_ptr = NULL;
                    ((CRefHolder*) &m_unk0x6c)->AddRefHolder();
                }
#pragma inline_depth()
            }
            ShowResultBoxes(this, true);
            SetState(3);
            m_unk0x68->m_active = true;
        }
        break;
    case 3:
        if (g_keyboard->IsKeyDown(VK_ESCAPE) || g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (!m_unk0x70) {
                ShowResultBoxes(this, false);
                SetState(6);
            }
        }
        else {
            m_unk0x70 = false;
        }
        if (g_keyboard->IsKeyDown(VK_F1) && !VTable0x18().IsEmpty()) {
            ShowResultBoxes(this, false);
            CHelpTextControl* help = new CHelpTextControl(VTable0x1c()); // name guessed
            if (m_unk0x6c.m_ptr != help) {
                if (m_unk0x6c.m_ptr) {
                    m_unk0x6c.m_ptr->ReleaseCount();
                    m_unk0x6c.m_ptr = NULL;
                }
                m_unk0x6c.m_ptr = help;
                ((CRefHolder*) &m_unk0x6c)->AddRefHolder();
            }
            g_world->AddChild((MEControl*) (MEReferencable*) m_unk0x6c);
            SetState(2);
        }
        break;
    case 6:
        if (ShutterOf(this)->m_mode == 3) {
            SetState(7);
        }
        else if (ShutterOf(this)->m_mode == 1) {
            if (ShutterOf(this)) {
                ShutterOf(this)->FUN_0044f2b0();
            }
        }
        break;
    }
}

// In game/charactermenu.cpp: the double the boats rock by.
extern const double g_unk0x4ecac8;

// A frame of the award scene: the music, the camera bobbing gently on the
// boat at 0x1c, the world drawn in the default fog, and the audio listener
// moved with the camera. names guessed
// FUNCTION: GRACHTEN 0x0042ebe0
int CAwardModule::UpdateMusic()
{
    CModule::UpdateMusic();
    m_unk0x28 = 0;
    FUN_0042e8e0();
    unsigned int time = g_game->m_time; // name guessed
    if (m_unk0x1c) {
        m_unk0x2c = ((MEControl*) m_unk0x1c.m_ptr)->m_matrix;
        m_unk0x2c.Translate(MEVector3(0.0f, cos((time * 0.001f) * 0.25) * g_unk0x4ecac8, 0.0f));
    }
    g_game->Update();
    g_world->VTable0x08();
    g_unk0x522e6c->VTable0x20(g_unk0x522e6c->m_unk0x3a4.m_color);
    g_unk0x522e6c->VTable0x0c(0.1f, m_unk0x20, m_unk0x24);
    g_world->VTable0x48(MEWorldUnk0xb0(1));
    g_unk0x522e6c->VTable0x08(NULL);
    const METransform& camera = m_unk0x2c; // name guessed
    METransform view = camera;             // name guessed
    view.FUN_0046a9b0();
    g_unk0x522e6c->VTable0x14(view);
    if (g_unk0x522e6c->VTable0x38()) {
        g_world->VTable0x0c();
        g_unk0x522e6c->VTable0x3c();
    }
    g_unk0x522e6c->VTable0x40();
    MEVector3 position = camera.GetPosition();
    MEVector3 axisZ = camera.GetAxisZ();
    MEVector3 axisY(camera.m_unk0x00[1], camera.m_unk0x00[5], camera.m_unk0x00[9]);
    MEListener* listener = g_audioManager->GetListener();
    listener->SetPosition(position.m_x, position.m_y, position.m_z);
    listener->VTable0x08(axisZ.m_x, axisZ.m_y, axisZ.m_z, axisY.m_x, axisY.m_y, axisY.m_z);
    listener->SetVelocity(0.0f, 0.0f, 0.0f);
    g_audioManager->Update();
    return m_unk0x28;
}

// Most points first, with a sort that runs up and down the list. name guessed
static inline void SortByPoints(std::vector<CObjectEntry*>& p_entries)
{
    if (p_entries.end() - p_entries.begin() > 1) {
        CObjectEntry** low = p_entries.begin();   // name guessed
        CObjectEntry** last = p_entries.end() - 1; // name guessed
        CObjectEntry** high = p_entries.end() - 1; // name guessed
        while (low < high) {
            CObjectEntry** swapped = NULL; // name guessed
            CObjectEntry** p;
            for (p = low; p < high; p++) {
                if ((long) p[1]->m_unk0x0c[7] > (long) p[0]->m_unk0x0c[7]) {
                    CObjectEntry* swap = p[0];
                    p[0] = p[1];
                    p[1] = swap;
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if ((long) p[0]->m_unk0x0c[7] > (long) p[-1]->m_unk0x0c[7]) {
                    CObjectEntry* swap = p[-1];
                    p[-1] = p[0];
                    p[0] = swap;
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
}

// Whether the player has the most points, maybe shared. name guessed
static inline bool PlayerWon(std::vector<CObjectEntry*>& p_entries)
{
    bool won = false; // name guessed
    for (unsigned long i = 0; i < p_entries.size(); i++) {
        if (p_entries[i]->m_unk0x00 == 1 && p_entries[i]->m_unk0x0c[7] == p_entries[0]->m_unk0x0c[7]) {
            won = true;
        }
    }
    return won;
}

// Whether the championship that was played is the last one. name guessed
static inline bool IsLastChampionship()
{
    unsigned long championship = (unsigned long) theApp.m_unk0xc4; // name guessed
    std::vector<CGameInfoStrings*>& championships = // name guessed
        *(std::vector<CGameInfoStrings*>*) &GetGameInfo()->m_unk0x00;
    return GetGameInfo()->FindValue(championship) == championships.size() - 1;
}

// The boats sorted by their points (0x28 of the entry), most first, with the
// same sort as CChampionshipRaceModule::ShowStandings: the first three with
// their name and points, and for each row a line of text that says whether
// the player won, and whether that was the last championship. Under it a
// box with one line. names guessed
// 74.24%. SortByPoints, PlayerWon and IsLastChampionship spend VC6's inline
// budget as the exe does, so each std::string temporary calls the exe's mix
// of _Tidy, assign, _Grow and _Eos. (Only SortByPoints scored 74.87%, with
// the names' strings inlined.) Still different: registers and stack slots
// around the out-of-line insert, which the linker folded under
// CCanalBoundsNode*'s name; g_lineSpace goes through the FPU in the exe, as
// in CGameModule::FUN_00420b90.
// FUNCTION: GRACHTEN 0x0042ee00
void CAwardModule::ShowResults()
{
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x520cb8, g_unk0x520cb0
    );
#pragma inline_depth(0)
    if (m_unk0x74.m_ptr != box) {
        ((MERefPtr<MEReferencable>*) &m_unk0x74)->Clear();
        m_unk0x74.m_ptr = box;
        ((CRefHolder*) &m_unk0x74)->AddRefHolder();
    }
#pragma inline_depth()
    m_unk0x74->m_unk0x139 = g_unk0x520ca8;
    m_unk0x74->m_unk0x13d = g_unk0x520ca8;
    m_unk0x74->m_unk0x124 = g_lineSpace;
    MEVector2 border( // name guessed
        g_border,
        g_border / ((float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                    (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left))
    );
    m_unk0x74->m_unk0xcc = border;
    m_unk0x74->SetTitle(std::string(g_stringTable.GetString(0x2776)), false);
    m_unk0x74->AddColumn(0.01f, 0, false);
    m_unk0x74->AddColumn(0.18f, 0, false);
    m_unk0x74->AddColumn(0.02f, 0, false);
    m_unk0x74->AddColumn(0.035f, 1, false);
    m_unk0x74->AddColumn(0.005f, 0, false);
    m_unk0x74->AddColumn(0.1f, 0, false);
    m_unk0x74->AddColumn(0.02f, 0, false);
    m_unk0x74->AddColumn(0.57f, 2, false);
    m_unk0x74->AddColumn(0.01f, 0, false);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x74->AddRow(g_unk0x520cac, g_unk0x520cac, true);

    std::vector<CObjectEntry*> entries; // name guessed
    unsigned long i;
    for (i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        // The exe calls this insert here, out of line.
        CObjectEntry** end = entries.end();
#pragma inline_depth(0)
        entries.insert(end, &g_objectList.m_block.m_first[i]);
#pragma inline_depth()
    }
    SortByPoints(entries);

    int text; // name guessed: the first of the four lines
    if (PlayerWon(entries)) {
        text = IsLastChampionship() ? 0x278e : 0x2778;
    }
    else {
        text = 0x2783;
    }

    int row; // name guessed
    for (row = 0; row < 4; row++) {
        if (row < 3) {
            CString name; // name guessed
            if (entries[row]->m_unk0x00 == 1) {
                if (theApp.FUN_00405cc0()) {
                    name.Format("%d. %s", row + 1, (const char*) theApp.FUN_00405cc0()->m_unk0x04);
                }
            }
            else {
                name.Format("%d. %s", row + 1, (const char*) ((CGameInfoRecord*) entries[row]->m_unk0x04)->m_unk0x38);
            }
            CString points; // name guessed
            points.Format("%d", entries[row]->m_unk0x0c[7]);
            m_unk0x74->SetCell(1, row, std::string(name));
            m_unk0x74->SetCell(3, row, std::string(points));
            m_unk0x74->SetCell(5, row, std::string(g_stringTable.GetString(0x2777)));
        }
        m_unk0x74->SetCell(7, row, std::string(g_stringTable.GetString(text + row)));
    }
    m_unk0x74->FUN_00450070();
    m_unk0x74->SetPosition(MEVector2(
        (1.0f - m_unk0x74->GetSize().m_x) * 0.5f,
        1.0f - m_unk0x74->GetSize().m_y - g_unk0x520cb8.m_y * 0.5f
    ));
    m_unk0x74->m_unk0x19 = false;
    g_world->AddChild(m_unk0x74);

    m_unk0x78 = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_unk0x520cb8, g_unk0x520cb8
    );
    m_unk0x78->m_unk0xcc = MEVector2(
        g_border,
        g_border / ((float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                    (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left))
    );
    m_unk0x78->AddColumn(g_unk0x520cb8.m_x, 0, false);
    m_unk0x78->AddColumn(0.5f, 2, true);
    m_unk0x78->AddColumn(g_unk0x520cb8.m_x, 0, false);
    m_unk0x78->AddRow(g_unk0x520cac, g_unk0x520cac, true);
    m_unk0x78->SetCell(1, 0, std::string(g_stringTable.GetString(0x2715)));
    m_unk0x78->SetHighlight(0);
    m_unk0x78->SetPosition(
        MEVector2((1.0f - m_unk0x78->GetSize().m_x) * 0.5f, 0.05f)
    );
    m_unk0x78->m_unk0x19 = false;
    g_world->AddChild(m_unk0x78);
}
