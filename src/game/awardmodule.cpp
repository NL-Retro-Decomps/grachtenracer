/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
#include "library/newxstring.h"
#include <vector>
#include "pointsort.h"
#include "boxlayout.h"
#include "screens.h"

// The text sizes and colours of the result boxes.

// GLOBAL: GRACHTEN 0x00520cb8
static MESize2 g_awardTextSize = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520cb0
static MESize2 g_awardTitleSize = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520cac
static MEColor g_awardRowColor = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520ca8
static MEColor g_awardTitleColor = MEColor(0xb1, 0xcd, 0xff);

// The space between the result box's lines. name guessed
// GLOBAL: GRACHTEN 0x004ed0d4
static const float g_lineSpace = -0.003f;

// name guessed
// GLOBAL: GRACHTEN 0x004ed0d8
static const float g_border = 0.00625f;

// FUNCTION: GRACHTEN 0x0042dbf0
CAwardModule::CAwardModule()
    : m_farPlane(150.0f), m_fieldOfView(1.5707964f), m_choice(0), m_state(0), m_savedScenery(NULL), m_keyHeld(false)
{
}

// FUNCTION: GRACHTEN 0x0042dc70
CString CAwardModule::GetName()
{
    return "Award";
}

// FUNCTION: GRACHTEN 0x0042dca0
undefined4 CAwardModule::GetHelpTextId()
{
    return 0x2737;
}

// Collect pointers so sorting the standings leaves the race order intact. names guessed
static inline void CollectEntries(std::vector<CObjectEntry*>& p_entries)
{
    for (unsigned long i = 0; i < g_objectList.GetEntryCount(); i++) {
        p_entries.push_back(&g_objectList.m_block.m_first[i]);
    }
}

// The award scene: the victory stand in front of a sky box, water around it,
// a camera on a spline, and the first three boats with their drivers on the
// stand, sorted by their points the way ShowResults sorts them. names guessed
// FUNCTION: GRACHTEN 0x0042ddd0
void CAwardModule::Open()
{
    m_state = 1;
    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->ReleaseCount();
        }
        g_world = world;
        ((CRefHolder*) &g_world)->AddRefHolder();
    }
    m_fieldOfView = 1.0471976f;
    CShutterControl* shutter = new CShutterControl(); // name guessed
    if (m_shutter.m_ptr != shutter) {
        if (m_shutter.m_ptr) {
            m_shutter.m_ptr->ReleaseCount();
            m_shutter.m_ptr = NULL;
        }
        m_shutter.m_ptr = shutter;
        ((CRefHolder*) &m_shutter)->AddRefHolder();
    }
    g_world->AddChild((MEControl*) (MEReferencable*) m_shutter);

    CString sky("MEDIA\\AWARDSCREEN\\FRONT.BMP"); // name guessed
    sky = MENormalizeName(sky);
    MEMaterial::s_textureFolder = (const char*) MEGetFolder(sky);
    g_world->AddChild(new MESkyBoxControl(MEGetFileName(sky), false));
    g_world->AddChild(new MEAmbientLightControl(g_colorWhite, 0.8f, NULL));
    g_world->AddChild(new MEDirectionalLightControl(g_colorWhite, 0.5f, MEVector3(0.510305f, 0.518743f, -0.685926f), NULL));
    g_world->AddChild(new MEModelControl(METransform(MEVector3(0.0f, 0.0f, 0.0f)), "Media/AwardScreen/victorystand.meo"));

    MECameraControl* camera = new MECameraControl(NULL); // name guessed
    if (m_camera.m_ptr != camera) {
        if (m_camera.m_ptr) {
            m_camera.m_ptr->ReleaseCount();
            m_camera.m_ptr = NULL;
        }
        m_camera.m_ptr = camera;
        ((CRefHolder*) &m_camera)->AddRefHolder();
    }
    CString motion("Media/AwardScreen/Camvictorymotion.mes"); // name guessed
    motion = MENormalizeName(motion);
    m_cameraNavigator = new MESplineNavigator((MEControl*) (MEReferencable*) m_camera, (const char*) motion);
    m_cameraNavigator->m_loop = false;
    MESplineNavigator* navigator = m_cameraNavigator;
    navigator->m_active = true;
    g_world->AddChild((MEControl*) (MEReferencable*) m_camera);

    m_savedScenery = g_objectList.m_scenery;
    g_objectList.m_scenery = new CScenery();
    CWaterControl* water = new CWaterControl(); // name guessed
    MERefPtr<CWaterControl>& slot = g_objectList.m_scenery->m_water;
    if (slot.m_ptr != water) {
        if (slot.m_ptr) {
            slot.m_ptr->ReleaseCount();
            slot.m_ptr = NULL;
        }
        slot.m_ptr = water;
        ((CRefHolder*) &slot)->AddRefHolder();
    }
    if (CWaterControl* current = g_objectList.m_scenery->m_water) { // name guessed
        current->SetQuality(1);
        g_objectList.m_scenery->m_water->m_gridSize = 256;
        g_objectList.m_scenery->m_water->m_detailedCount = 40;
        g_objectList.m_scenery->m_water->m_cellCount = 40;
        g_objectList.m_scenery->m_water->FillDampingTable();
        MEVector2 corner(m_farPlane, m_farPlane); // name guessed
        g_objectList.m_scenery->m_water->Create(MEVector2(-m_farPlane, -m_farPlane), corner);
        g_world->AddChild(g_objectList.m_scenery->m_water);
    }

    if (g_objectList.GetEntryCount() != 0) {
        std::vector<CObjectEntry*> entries; // name guessed
        CollectEntries(entries);
        SortByPoints(entries.begin(), entries.end());

        // The winner in the middle, the second on the left, the third on the
        // right, each a driver over a boat. names guessed
        g_world->AddChild(new MEModelControl(
            METransform(MEVector3(0.0f, 2.68f, 2.8f)), entries[0]->m_character->m_characterModel
        ));
        g_world->AddChild(new CFakeFloatingControl(
            METransform(MEVector3(0.0f, 0.0f, -2.0f)), entries[0]->m_character->m_model
        ));
        g_world->AddChild(new MEModelControl(
            METransform(MEVector3(-1.07f, 2.187f, 2.8f)), entries[1]->m_character->m_characterModel
        ));
        g_world->AddChild(new CFakeFloatingControl(
            METransform(MEVector3(0.43633232f, 0.0f, 0.0f), MEVector3(-3.0f, 0.0f, -2.0f)),
            entries[1]->m_character->m_model
        ));
        g_world->AddChild(new MEModelControl(
            METransform(MEVector3(0.99f, 2.19f, 2.81f)), entries[2]->m_character->m_characterModel
        ));
        g_world->AddChild(new CFakeFloatingControl(
            METransform(MEVector3(-0.43633232f, 0.0f, 0.0f), MEVector3(3.0f, 0.0f, -2.0f)),
            entries[2]->m_character->m_model
        ));
    }
    ShowResults();
}

// FUNCTION: GRACHTEN 0x0042e840
void CAwardModule::Close()
{
    if (m_resultsBox) {
        m_resultsBox->Kill();
        m_resultsBox.Clear();
    }
    if (m_messageBox) {
        m_messageBox->Kill();
        m_messageBox.Clear();
    }
    delete g_objectList.m_scenery;
    g_objectList.m_scenery = NULL;
    g_objectList.m_scenery = m_savedScenery;
}

// The shutter at 0x18. name guessed
static inline CShutterControl* ShutterOf(CAwardModule* p_module)
{
    return (CShutterControl*) (MEReferencable*) p_module->m_shutter;
}

// Shows or hides the result box and the line under it. names guessed
static inline void ShowResultBoxes(CAwardModule* p_module, bool p_show)
{
    p_module->m_messageBox->m_visible = p_show;
    p_module->m_resultsBox->m_visible = p_show;
}

// Goes to another state; state 7 ends the module. names guessed
inline void CAwardModule::SetState(int p_state)
{
    if (m_state != p_state) {
        m_state = p_state;
        if (p_state == 7) {
            m_choice = CHOICE_AWARD_DONE;
        }
    }
}

// Runs the award scene's state, like the menu module's: 1 starts, 4 waits
// for the shutter to open, 3 shows the results until a key is pressed
// (escape, space or return; F1 brings up the help text, state 2, which
// space or return closes again), 6 waits for the shutter to close and 7
// leaves. names guessed
// FUNCTION: GRACHTEN 0x0042e8e0
void CAwardModule::UpdateState()
{
    if (g_activeInput && g_keyboard) {
        MEReadInput();
    }
    switch (m_state) {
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
                ShutterOf(this)->Raise();
            }
        }
        break;
    case 2:
        if (g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_RETURN)) {
            m_keyHeld = true;
            if (m_help) {
                ((MEControl*) (MEReferencable*) m_help)->Kill();
                // The exe calls the pointer's helpers here.
#pragma inline_depth(0)
                if (m_help.m_ptr != NULL) {
                    m_help.Clear();
                    m_help.m_ptr = NULL;
                    ((CRefHolder*) &m_help)->AddRefHolder();
                }
#pragma inline_depth()
            }
            ShowResultBoxes(this, true);
            SetState(3);
            m_cameraNavigator->m_active = true;
        }
        break;
    case 3:
        if (g_keyboard->IsKeyDown(VK_ESCAPE) || g_keyboard->IsKeyDown(VK_SPACE) || g_keyboard->IsKeyDown(VK_RETURN)) {
            if (!m_keyHeld) {
                ShowResultBoxes(this, false);
                SetState(6);
            }
        }
        else {
            m_keyHeld = false;
        }
        if (g_keyboard->IsKeyDown(VK_F1) && !GetName().IsEmpty()) {
            ShowResultBoxes(this, false);
            CHelpTextControl* help = new CHelpTextControl(GetHelpTextId()); // name guessed
            if (m_help.m_ptr != help) {
                if (m_help.m_ptr) {
                    m_help.m_ptr->ReleaseCount();
                    m_help.m_ptr = NULL;
                }
                m_help.m_ptr = help;
                ((CRefHolder*) &m_help)->AddRefHolder();
            }
            g_world->AddChild((MEControl*) (MEReferencable*) m_help);
            SetState(2);
        }
        break;
    case 6:
        if (ShutterOf(this)->m_mode == 3) {
            SetState(7);
        }
        else if (ShutterOf(this)->m_mode == 1) {
            if (ShutterOf(this)) {
                ShutterOf(this)->Lower();
            }
        }
        break;
    }
}

// In game/charactermenu.cpp: the double the boats rock by.
extern const double g_cameraBob;

// A frame of the award scene: the music, the camera bobbing gently on the
// boat at 0x1c, the world drawn in the default fog, and the audio listener
// moved with the camera. names guessed
// FUNCTION: GRACHTEN 0x0042ebe0
int CAwardModule::Update()
{
    CModule::Update();
    m_choice = 0;
    UpdateState();
    unsigned int time = g_game->m_time; // name guessed
    if (m_camera) {
        m_cameraMatrix = ((MEControl*) m_camera.m_ptr)->m_matrix;
        m_cameraMatrix.Translate(MEVector3(0.0f, cos((time * 0.001f) * 0.25) * g_cameraBob, 0.0f));
    }
    g_game->Update();
    g_world->Update();
    g_3dAPI->Clear(g_3dAPI->m_fog.m_color);
    g_3dAPI->SetPerspective(0.1f, m_farPlane, m_fieldOfView);
    g_world->SetFog(MEFog(1));
    g_3dAPI->SetViewport(NULL);
    const METransform& camera = m_cameraMatrix;
    METransform view = camera;             // name guessed
    view.Invert();
    g_3dAPI->SetViewTransform(view);
    if (g_3dAPI->BeginScene()) {
        g_world->Draw();
        g_3dAPI->EndScene();
    }
    g_3dAPI->Flip();
    MEVector3 position = camera.GetPosition();
    MEVector3 axisZ = camera.GetAxisZ();
    MEVector3 axisY(camera.m_values[1], camera.m_values[5], camera.m_values[9]);
    MEListener* listener = g_audioManager->GetListener();
    listener->SetPosition(position.m_x, position.m_y, position.m_z);
    listener->SetOrientation(axisZ.m_x, axisZ.m_y, axisZ.m_z, axisY.m_x, axisY.m_y, axisY.m_z);
    listener->SetVelocity(0.0f, 0.0f, 0.0f);
    g_audioManager->Update();
    return m_choice;
}

// Number of championships in the first list in CGameInfo. names guessed
static inline unsigned int ChampionshipCount(const CKeyDef& p_list)
{
    return p_list.m_first == NULL ? 0 : p_list.m_last - p_list.m_first;
}

// Text for winning the last championship or one of the earlier ones. name guessed
static inline int ChampionshipText()
{
    CChampionshipInfo* championship = theApp.m_championship; // name guessed
    const CKeyDef& championships = GetGameInfo()->m_championships; // name guessed
    return GetGameInfo()->FindChampionship(championship) == ChampionshipCount(championships) - 1 ? 0x278e : 0x2778;
}

// The boats sorted by their points (0x28 of the entry), most first, with the
// same sort as CChampionshipRaceModule::ShowStandings: the first three with
// their name and points, and for each row a line of text that says whether
// the player won, and whether that was the last championship. Under it a
// box with one line. names guessed
// FUNCTION: GRACHTEN 0x0042ee00
void CAwardModule::ShowResults()
{
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_awardTextSize, g_awardTitleSize
    );
#pragma inline_depth(0)
    if (m_resultsBox.m_ptr != box) {
        m_resultsBox.Clear();
        m_resultsBox.m_ptr = box;
        m_resultsBox.AddRefHolder();
    }
#pragma inline_depth()
    CTextBoxControl* title = m_resultsBox;
    title->m_titleTopColor = g_awardTitleColor;
    title->m_titleBottomColor = g_awardTitleColor;
    SetLineSpace(m_resultsBox, g_lineSpace);
    SetBoxBorder(m_resultsBox, g_3dAPI->m_viewport, g_border);
    m_resultsBox->SetTitle(std::string(g_stringTable.GetString(0x2776)), false);
    m_resultsBox->AddColumn(0.01f, 0, false);
    m_resultsBox->AddColumn(0.18f, 0, false);
    m_resultsBox->AddColumn(0.02f, 0, false);
    m_resultsBox->AddColumn(0.035f, 1, false);
    m_resultsBox->AddColumn(0.005f, 0, false);
    m_resultsBox->AddColumn(0.1f, 0, false);
    m_resultsBox->AddColumn(0.02f, 0, false);
    m_resultsBox->AddColumn(0.57f, 2, false);
    m_resultsBox->AddColumn(0.01f, 0, false);
    m_resultsBox->AddRow(g_awardRowColor, g_awardRowColor, true);
    m_resultsBox->AddRow(g_awardRowColor, g_awardRowColor, true);
    m_resultsBox->AddRow(g_awardRowColor, g_awardRowColor, true);
    m_resultsBox->AddRow(g_awardRowColor, g_awardRowColor, true);

    std::vector<CObjectEntry*> entries; // name guessed
    CollectEntries(entries);
    SortByPoints(entries.begin(), entries.end());

    bool won = false; // name guessed, a tie for first place counts
    for (unsigned long i = 0; i < entries.size(); i++) {
        CObjectEntry* entry = entries[i]; // name guessed
        if (entry->m_kind == 1 && entry->m_raceWords[7] == entries[0]->m_raceWords[7]) {
            won = true;
        }
    }

    int text; // name guessed, the first of the four lines
    if (won) {
        text = ChampionshipText();
    }
    else {
        text = 0x2783;
    }

    int row; // name guessed
    for (row = 0; row < 4; row++) {
        if (row < 3) {
            CString name; // name guessed
            if (entries[row]->m_kind == 1) {
                if (theApp.GetProfile()) {
                    name.Format("%d. %s", row + 1, (const char*) theApp.GetProfile()->m_name);
                }
            }
            else {
                name.Format("%d. %s", row + 1, (const char*) entries[row]->m_character->m_name);
            }
            CString points; // name guessed
            points.Format("%d", entries[row]->m_raceWords[7]);
            m_resultsBox->SetCell(1, row, std::string(name));
            m_resultsBox->SetCell(3, row, std::string(points));
            m_resultsBox->SetCell(5, row, std::string(g_stringTable.GetString(0x2777)));
        }
        m_resultsBox->SetCell(7, row, std::string(g_stringTable.GetString(text + row)));
    }
    m_resultsBox->Open();
    float top = 1.0f - m_resultsBox->GetSize().m_y - g_awardTextSize.m_y * 0.5f; // name guessed
    PlaceBox(m_resultsBox, MEVector2((1.0f - m_resultsBox->GetSize().m_x) * 0.5f, top));
    m_resultsBox->m_visible = false;
    g_world->AddChild(m_resultsBox);

    m_messageBox = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_awardTextSize, g_awardTextSize
    );
    SetBoxBorder(m_messageBox, g_3dAPI->m_viewport, g_border);
    m_messageBox->AddColumn(g_awardTextSize.m_x, 0, false);
    m_messageBox->AddColumn(0.5f, 2, true);
    m_messageBox->AddColumn(g_awardTextSize.m_x, 0, false);
    m_messageBox->AddRow(g_awardRowColor, g_awardRowColor, true);
    m_messageBox->SetCell(1, 0, std::string(g_stringTable.GetString(0x2715)));
    m_messageBox->SetHighlight(0);
    PlaceBox(m_messageBox, MEVector2((1.0f - m_messageBox->GetSize().m_x) * 0.5f, 0.05f));
    m_messageBox->m_visible = false;
    g_world->AddChild(m_messageBox);
}
