/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "racemodule.h"
#include "hudstyle.h"
#include "grachtenapp.h"
#include "profilelist.h"
#include "unknowns.h"
#include "helptextcontrol.h"
#include "textboxcontrol.h"
#include "shuttercontrol.h"
#include "ingameinfocontrol.h"
#include "sound.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "chasecamera.h"
#include "objectlist.h"
#include "missiletrail.h"
#include "missilecontrol.h"
#include "torpedocontrol.h"
#include "minecontrol.h"
#include "boatcontrol.h"
#include "boxlayout.h"
#include "menu.h"
#include "screens.h"
#include "engine/meround.h"

// As in the canal reader, walking the allocator directly changes how
// much VC6 can inline in the enclosing destructor. These are non-owning
// pointers during destruction. Close already deletes the sounds.
namespace std {
template <>
inline vector<MEAudioSource*>::~vector()
{
    for (iterator it = _First; it != _Last; ++it) {
        allocator.destroy(it);
    }
    allocator.deallocate(_First, _First ? _End - _First : 0);
    _End = _Last = _First = NULL;
}
}

// This file's copies of the text sizes and colours. names guessed

// GLOBAL: GRACHTEN 0x00520a20
static MESize2 g_textSizeSmall = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520a18
static MESize2 g_textSizeLarge = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520a14
static MEColor g_textColor = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520a10
static MEColor g_textColorLight = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x004ece08
static const float g_border = 0.009375f; // name guessed

// GLOBAL: GRACHTEN 0x004ece04
static const float g_lineSpace = -0.003f; // name guessed

// GLOBAL: GRACHTEN 0x004ece14
static const float g_viewDistanceNear = 100.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ece10
static const float g_viewDistanceMedium = 150.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ece0c
static const float g_viewDistanceFar = 200.0f; // name guessed

// The members at 0x20 to 0x4c are MERefPtr members (the exception states 0
// to 8). names guessed
// FUNCTION: GRACHTEN 0x0041f860
CGameModule::CGameModule()
    : m_paused(false), m_canPause(true), m_showsHelp(false), m_showsQuestion(false), m_asksToQuit(true), m_debugText(),
      m_help(), m_resultsBox(), m_messageBox(), m_questionBox(), m_info(), m_choice(0),
      m_camera(), m_state(5), m_shutter()
{
    switch (theApp.m_config.GetViewDistance()) {
    case 1:
        m_viewDistance = g_viewDistanceMedium;
        break;
    case 2:
        m_viewDistance = g_viewDistanceFar;
        break;
    default:
        m_viewDistance = g_viewDistanceNear;
        break;
    }
}

// FUNCTION: GRACHTEN 0x0041f940
CString CGameModule::GetName()
{
    return "SightGame";
}

// FUNCTION: GRACHTEN 0x0041f970
undefined4 CGameModule::GetHelpTextId()
{
    return 0x2731;
}

// The members' own destructors drop the references; nothing else is left
// to do. names guessed
// FUNCTION: GRACHTEN 0x0041f9a0
CGameModule::~CGameModule()
{
}

// Takes the race down again: deletes the power-ups' sounds, switches the
// level's ambient sounds off, takes the corner text, the info display, the
// camera and the shutter out of the world, drops the boats and the world.
// names guessed
// FUNCTION: GRACHTEN 0x0041faf0
void CGameModule::Close()
{
    for (unsigned long i = 0; i < m_sounds.size(); i++) {
        delete m_sounds[i];
        m_sounds[i] = NULL;
    }
    if (g_objectList.m_scenery) {
        g_objectList.m_scenery->EnableAmbientSounds(false);
    }
    if (m_debugText.m_ptr) {
        m_debugText.m_ptr->Kill();
        if (m_debugText.m_ptr) {
            m_debugText.m_ptr->ReleaseCount();
            m_debugText.m_ptr = NULL;
            ((CRefHolder*) &m_debugText)->AddRefHolder();
        }
    }
    if (m_info.m_ptr) {
        m_info.m_ptr->Kill();
        if (m_info.m_ptr) {
            m_info.m_ptr->ReleaseCount();
            m_info.m_ptr = NULL;
        }
    }
    if (m_camera.m_ptr) {
        m_camera.m_ptr->Kill();
        if (m_camera.m_ptr) {
            m_camera.m_ptr->ReleaseCount();
            m_camera.m_ptr = NULL;
        }
    }
    if (m_shutter.m_ptr) {
        m_shutter.m_ptr->Kill();
        MERelease(m_shutter.m_ptr);
    }
    g_objectList.ReleaseEntries();
    MERelease(g_world);
}

// Pauses the game, makes a new world and puts the level, the boats, the
// shutter, the chase camera, the info display and a red text in it, sets the
// level's fog (or a default without fog) and starts the clock again.
// names guessed
// FUNCTION: GRACHTEN 0x0041fbf0
void CGameModule::Open()
{
    g_game->SetPaused(true);
    m_state = 0;
    m_choice = 0;

    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->ReleaseCount();
        }
        g_world = world;
        ((CRefHolder*) &g_world)->AddRefHolder();
    }
    g_objectList.m_scenery->AddToWorld();
    g_objectList.m_stage->AddToWorld();
    g_objectList.MakeBoats();
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_allocator).size(); i++) {
        g_world->AddChild((MEControl*) g_objectList.m_block.m_first[i].m_boat);
    }

    CShutterControl* shutter = new CShutterControl(); // name guessed
    if (m_shutter.m_ptr != shutter) {
        if (m_shutter.m_ptr) {
            m_shutter.m_ptr->ReleaseCount();
            m_shutter.m_ptr = NULL;
        }
        m_shutter.m_ptr = shutter;
        ((CRefHolder*) &m_shutter)->AddRefHolder();
    }
    MEControl* p_shutter = m_shutter.m_ptr;
    g_world->AddChild(p_shutter);
    m_shutter.m_ptr->ShowTexts(true);

    MECameraControl* camera = new CChaseCamera(); // name guessed
    if (m_camera.m_ptr != camera) {
        if (m_camera.m_ptr) {
            m_camera.m_ptr->ReleaseCount();
            m_camera.m_ptr = NULL;
        }
        m_camera.m_ptr = camera;
        ((CRefHolder*) &m_camera)->AddRefHolder();
    }
    MEControl* p_camera = m_camera.m_ptr;
    g_world->AddChild(p_camera);

    CInGameInfoControl* info = new CInGameInfoControl(); // name guessed
    if (m_info.m_ptr != info) {
        if (m_info.m_ptr) {
            m_info.m_ptr->ReleaseCount();
            m_info.m_ptr = NULL;
        }
        m_info.m_ptr = info;
        if (info) {
            info->AddRef();
        }
    }
    MEControl* p_info = m_info.m_ptr;
    g_world->AddChild(p_info);

    PreloadSounds();
    PreloadModels();

    MEControl* text = new METextControl(
        0.001f,
        0.001f,
        0.03f,
        0.03f,
        0.005f,
        "",
        g_colorRed,
        "Media\\Textures\\Font_Normal.bmp",
        true,
        true,
        0
    ); // name guessed
    if (m_debugText.m_ptr != text) {
        if (m_debugText.m_ptr) {
            m_debugText.m_ptr->ReleaseCount();
            m_debugText.m_ptr = NULL;
        }
        m_debugText.m_ptr = text;
        if (text) {
            text->AddRef();
        }
    }
    m_debugText.m_ptr->m_visible = false;

    g_3dAPI->SetViewport(NULL);
    g_world->SetFog(!g_objectList.m_stage ? MEFog(0) : g_objectList.m_stage->m_fog);
    MEReadInput();
    g_game->SetPaused(false);
    g_game->Update();
    g_game->Update();
}

// A zeroed CThreeDwords with an inline constructor: the original builds the
// splash's zero offset inline instead of calling 0x00413490. names guessed
struct CZeroThreeDwords { // SIZE 0x0c, name guessed
    CZeroThreeDwords() : m_x(0.0f), m_y(0.0f), m_z(0.0f) {}
    float m_x;
    float m_y;
    float m_z;
};

// Makes and deletes again the effects and the power-up models of a race, so
// that their files are loaded before the race starts. names guessed
// FUNCTION: GRACHTEN 0x0041ff40
void CGameModule::PreloadModels()
{
    LoadMissileTrailTexture();
    delete CMissileControl::CreateExplosion(METransform());
    delete CTorpedoControl::CreateExplosion(METransform());
    delete CMineControl::CreateExplosion(METransform());
    delete CFloatingControl::CreateSplash(METransform(), (const CThreeDwords&) (const CZeroThreeDwords&) CZeroThreeDwords());
    delete new MEModelControl(METransform(), "Media\\Powerups\\w_mine.meo");
    delete new MEModelControl(METransform(), "Media\\Powerups\\w_missile.meo");
    delete new MEModelControl(METransform(), "Media\\Powerups\\w_torpedo.meo");
}

// The game's audio manager. name guessed
static inline MEAudioManager* AudioManager()
{
    return g_audioManager;
}

// Loads the power-ups' sounds and keeps them, so that their files are loaded
// before the race starts. The original calls insert(it, x) for the first
// four push_backs, insert(it, n, x) for the next seven and inlines the last
// one whole: VC6's inline budget, shared out over the AudioManager sites.
// names guessed
// FUNCTION: GRACHTEN 0x00420130
void CGameModule::PreloadSounds()
{
    if (!g_audioManager) {
        return;
    }
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\Jump.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\MineExplo.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\GoMineBoat.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HomingMisLoop.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HitHMissileBoat.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\GoHMissileBoat.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", NULL));
    m_sounds.push_back(AudioManager()->Get3DSource("Media\\Powerups\\GoTorpedoBoat.wav", NULL));
    m_sounds.push_back(AudioManager()->GetStereoSource("Media\\Powerups\\PickUpUp.wav", NULL, false));
}

// Moves p_matrix over p_distance along p_axis. Names guessed.
static inline void MoveAlong(METransform& p_matrix, const CThreeDwords& p_axis, float p_distance)
{
    CThreeDwords offset(p_axis.m_x * p_distance, p_axis.m_y * p_distance, p_axis.m_z * p_distance); // name guessed
    p_matrix.Translate((const MEVector3&) offset);
}

// Advances the race by one frame: reads input, updates music, logic, world,
// 3D audio listener and renders the scene plus optional debug overlay.
// names guessed
// FUNCTION: GRACHTEN 0x00420470
int CGameModule::Update()
{
    g_game->Update();
    MEReadInput();
    if (m_showsHelp) {
        if (g_activeInput && g_keyboard && (g_keyboard->m_keysPressed[0x20] || g_keyboard->m_keysPressed[0x0d])) {
            ShowHelp(false);
        }
    }
    else if (m_showsQuestion) {
        HandleQuestionKeys();
    }
    else {
        HandleKeys();
    }

    m_choice = 0;
    CModule::Update();
    if (!m_showsHelp) {
        UpdateState();
    }

    g_world->Update();
    g_3dAPI->Flip();

    METransform listenerMatrix = m_camera->m_matrix; // name guessed
    CThreeDwords zAxis(listenerMatrix.m_values[2], listenerMatrix.m_values[6], listenerMatrix.m_values[10]);
    MoveAlong(listenerMatrix, zAxis, -3.0f);
    g_audioManager->GetListener()->UpdateFromTransform(listenerMatrix);

    MEVector3* velocity = m_camera->GetTarget() ? m_camera->GetTarget()->GetVelocityPtr() : m_camera->GetVelocityPtr();
    g_audioManager->GetListener()->SetVelocity(velocity->m_x, velocity->m_y, velocity->m_z);
    g_audioManager->Update();

    if (!g_3dAPI->BeginScene()) {
        return CHOICE_QUIT;
    }

    g_3dAPI->ClearDepth();
    g_3dAPI->SetPerspective(0.1f, m_viewDistance, m_camera->GetFieldOfView());
    m_camera->SetView();
    g_world->Draw();

    if (m_debugText->m_visible) {
        CString debugText; // name guessed
        GetDebugText(debugText);
        CObjectEntry* active = g_objectList.FindPlayer(); // name guessed
        MEVector3 pos = m_camera->m_matrix.GetPosition(); // name guessed
        if (active && active->m_boat) {
            pos = ((MEControl*) active->m_boat)->m_matrix.GetPosition();
        }
        CString line; // name guessed
        line.Format("%s, pos (%d, %d)", (const char*) debugText, MERound(pos.m_x), MERound(pos.m_z));
        ((METextControl*) ((CMenuControlHolder&) m_debugText).Get())->SetText(line);
        m_debugText->Draw();
    }

    g_3dAPI->EndScene();
    g_game->SetPaused(m_paused);
    return m_choice;
}

// Start the race with the camera and display following the active boat,
// or the first boat if none is active. The shutter separates the start,
// the race itself (slot 0x24), a restart and leaving the race. Names guessed.
// FUNCTION: GRACHTEN 0x00420770
void CGameModule::UpdateState()
{
    switch (m_state) {
    case 0:
        if (m_paused) {
            TogglePause();
        }
        g_objectList.StartRace();
        if (g_objectList.FindPlayer()) {
            MEControl* target = (MEControl*) g_objectList.FindPlayer()->m_boat; // name guessed
            m_camera.m_ptr->SetTarget(target);
            if (m_info.m_ptr) {
                m_info.m_ptr->SetTarget(m_camera.m_ptr->m_target);
            }
        }
        else {
            m_camera.m_ptr->SetTarget((MEControl*) g_objectList.m_block.m_first->m_boat);
            if (m_info.m_ptr) {
                m_info.m_ptr->SetTarget((MEControl*) g_objectList.m_block.m_first->m_boat);
            }
        }
        if (m_resultsBox.m_ptr) {
            m_resultsBox.m_ptr->Close();
            if (m_resultsBox.m_ptr) {
                m_resultsBox.m_ptr->ReleaseCount();
                m_resultsBox.m_ptr = NULL;
                ((CRefHolder*) &m_resultsBox)->AddRefHolder();
            }
        }
        if (m_info.m_ptr) {
            m_info.m_ptr->m_shown = false;
        }
        m_shutter.m_ptr->ShowTexts(true);
        g_game->Update();
        g_game->Update();
        m_shutter.m_ptr->Raise();
        m_state = 1;
        PlayRandomTrack();
        break;
    case 1:
        if (m_paused) {
            TogglePause();
        }
        if (m_shutter.m_ptr->m_mode == 1) {
            m_shutter.m_ptr->ShowTexts(false);
            g_objectList.SwitchOnBoats();
            if (m_info.m_ptr) {
                m_info.m_ptr->m_shown = true;
            }
            m_state = 2;
        }
        break;
    case 2:
        UpdateRace();
        break;
    case 3:
        if (m_paused) {
            TogglePause();
        }
        if (m_shutter.m_ptr->m_mode == 3) {
            m_state = 0;
        }
        break;
    case 4:
        if (m_paused) {
            TogglePause();
        }
        if (m_shutter.m_ptr->m_mode == 3) {
            m_choice = CHOICE_QUIT;
            m_state = 5;
        }
        break;
    }
}

// The pause box. name guessed
static inline CTextBoxControl* PauseBoxOf(CGameModule* p_module)
{
    return p_module->m_messageBox;
}

// Puts string p_id of the string table in a cell. names guessed
static inline void SetCellText(const MERefPtr<CTextBoxControl>& p_box, int p_column, int p_row, int p_id)
{
    p_box->SetCell(p_column, p_row, std::string(g_stringTable.GetString(p_id)));
}

// names guessed
static inline void PlacePauseBox(const MERefPtr<CTextBoxControl>& p_box, float p_room, float p_top)
{
    MEVector2 position;
    position.m_x = (p_room * 0.5f);
    position.m_y = p_top;
    PlaceBox(p_box.m_ptr, position);
}

// Builds two text boxes: the empty m_resultsBox for the caller to fill, opened
// at once when p_open is set, and m_messageBox with a single line of text.
// names guessed
// FUNCTION: GRACHTEN 0x00420b90
void CGameModule::MakeResultsBox(bool p_open)
{
    if (m_resultsBox.m_ptr) {
        m_resultsBox.m_ptr->Kill();
        ((CRefHolder*) &m_resultsBox)->SetRef(NULL);
    }
    if (m_messageBox.m_ptr) {
        PauseBoxOf(this)->Kill();
        ((CRefHolder*) &m_messageBox)->SetRef(NULL);
    }
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        // STRING: GRACHTEN 0x004ecdbc
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
        g_textSizeLarge
    );
#pragma inline_depth(0)
    if (m_resultsBox.m_ptr != box) {
        ((MERefPtr<MEReferencable>*) &m_resultsBox)->Clear();
        m_resultsBox.m_ptr = box;
        ((CRefHolder*) &m_resultsBox)->AddRefHolder();
    }
#pragma inline_depth()
    CTextBoxControl* title = m_resultsBox.m_ptr; // name guessed
    title->m_titleTopColor = g_textColorLight;
    title->m_titleBottomColor = g_textColorLight;
    SetLineSpace(m_resultsBox.m_ptr, g_lineSpace);
    SetBoxBorder(m_resultsBox.m_ptr, g_3dAPI->m_viewport, g_border);
    if (p_open) {
        m_resultsBox.m_ptr->Open();
    }
    MEControl* child = m_resultsBox.m_ptr; // name guessed
    g_world->AddChild(child);

    box = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
        g_textSizeSmall
    );
    if (m_messageBox.m_ptr != box) {
#pragma inline_depth(0)
        ((MERefPtr<MEReferencable>*) &m_messageBox)->Clear();
#pragma inline_depth()
        m_messageBox.m_ptr = box;
        if (m_messageBox.m_ptr) {
            PauseBoxOf(this)->AddRef();
        }
    }
    SetBoxBorder(PauseBoxOf(this), g_3dAPI->m_viewport, g_border);
    PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
    PauseBoxOf(this)->AddColumn(0.1f, 2, true);
    PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
    PauseBoxOf(this)->AddRow(g_textColor, g_textColor, true);
    SetCellText(m_messageBox, 1, 0, 0x2715);
    PauseBoxOf(this)->SetHighlight(0);
    float top = 1.0f - m_messageBox.m_ptr->GetSize().m_y - g_textSizeSmall.m_y;
    PlacePauseBox(m_messageBox, RoomBeside(PauseBoxOf(this)), top);
    g_world->AddChild(PauseBoxOf(this));
}

// Pauses the game and shows a box with the pause text, or takes it away
// again. The sound is muted while the game is paused. The box goes in and
// out through the out-of-line MERefPtr::Clear (0x0041b700) and
// CRefHolder::AddRefHolder (0x00403f20), as in helicamera.cpp. names guessed
// FUNCTION: GRACHTEN 0x00420eb0
void CGameModule::TogglePause()
{
    m_paused = !m_paused;
    if (m_paused) {
        if (g_audioManager) {
            g_audioManager->SetMute(true);
        }
        if (m_info.m_ptr) {
            m_info.m_ptr->m_fullMap = true;
        }
#pragma inline_depth(0)
        if (m_messageBox.m_ptr) {
            m_messageBox.m_ptr->Kill();
            if (m_messageBox.m_ptr) {
                ((MERefPtr<MEReferencable>*) &m_messageBox)->Clear();
                m_messageBox.m_ptr = NULL;
            }
        }
#pragma inline_depth()
        CTextBoxControl* box = new CTextBoxControl( // name guessed
            "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
            g_textSizeSmall
        );
#pragma inline_depth(0)
        if (m_messageBox.m_ptr != box) {
            ((MERefPtr<MEReferencable>*) &m_messageBox)->Clear();
            m_messageBox.m_ptr = box;
            ((CRefHolder*) &m_messageBox)->AddRefHolder();
        }
#pragma inline_depth()
        SetBoxBorder(PauseBoxOf(this), g_3dAPI->m_viewport, g_border);
        PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
        PauseBoxOf(this)->AddColumn(0.5f, 2, true);
        PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
        PauseBoxOf(this)->AddRow(g_textColor, g_textColor, true);
        SetCellText(m_messageBox, 1, 0, 0x2717);
        PauseBoxOf(this)->SetHighlight(0);
        float top = 1.0f - m_messageBox.m_ptr->GetSize().m_y - g_textSizeSmall.m_y;
        PlacePauseBox(m_messageBox, RoomBeside(PauseBoxOf(this)), top);
        g_world->AddChild(PauseBoxOf(this));
        return;
    }
    if (m_messageBox.m_ptr) {
        m_messageBox.m_ptr->Kill();
        if (m_messageBox.m_ptr) {
            m_messageBox.m_ptr->ReleaseCount();
            m_messageBox.m_ptr = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    if (m_info.m_ptr) {
        m_info.m_ptr->m_fullMap = false;
    }
}

// Shows the module's help text, once the module has a name, and notes in the
// profile that it has been seen; or takes it away again. The sound is muted
// while it is shown. names guessed
// FUNCTION: GRACHTEN 0x00421160
void CGameModule::ShowHelp(bool p_show)
{
    if (p_show) {
        if (!GetName().IsEmpty()) {
            if (theApp.GetProfile()) {
                AddToList(theApp.GetProfile(), GetName());
            }
            CHelpTextControl* help = new CHelpTextControl(GetHelpTextId()); // name guessed
            if (m_help.m_ptr != help) {
                if (m_help.m_ptr) {
                    m_help.m_ptr->ReleaseCount();
                    m_help.m_ptr = NULL;
                }
                m_help.m_ptr = help;
                ((CRefHolder*) &m_help)->AddRefHolder();
            }
            g_world->AddChild(m_help.m_ptr);
            if (g_audioManager) {
                g_audioManager->SetMute(true);
            }
            m_paused = true;
            m_showsHelp = true;
            return;
        }
    }
    if (m_help.m_ptr) {
        m_help.m_ptr->Kill();
        if (m_help.m_ptr) {
            m_help.m_ptr->Release();
            m_help.m_ptr = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    m_paused = false;
    m_showsHelp = false;
}

// The text box the keys work on. name guessed
static inline CTextBoxControl* KeyBoxOf(CGameModule* p_module)
{
    return p_module->m_questionBox;
}

// Shows a box with a question (string 0x2716) and two answers (strings 2 and
// 3) that HandleQuestionKeys moves between; or takes it away again. The sound is
// muted while it is shown. names guessed
// FUNCTION: GRACHTEN 0x00421300
void CGameModule::ShowQuestion(bool p_show)
{
    if (p_show) {
        CTextBoxControl* box = new CTextBoxControl( // name guessed
            "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
            g_textSizeLarge
        );
#pragma inline_depth(0)
        if (m_questionBox.m_ptr != box) {
            ((MERefPtr<MEReferencable>*) &m_questionBox)->Clear();
            m_questionBox.m_ptr = box;
            ((CRefHolder*) &m_questionBox)->AddRefHolder();
        }
#pragma inline_depth()
        CTextBoxControl* title = KeyBoxOf(this); // name guessed
        title->m_titleTopColor = g_textColorLight;
        title->m_titleBottomColor = g_textColorLight;
        CTextBoxControl* highlight = KeyBoxOf(this); // name guessed
        highlight->m_recolorsHighlight = true;
        highlight->m_highlightColor = g_textColorLight;
        SetLineSpace(KeyBoxOf(this), g_lineSpace);
        SetBoxBorder(KeyBoxOf(this), g_3dAPI->m_viewport, g_border);
        KeyBoxOf(this)->SetTitle(std::string(g_stringTable.GetString(0x2716)), true);
        KeyBoxOf(this)->AddColumn(0.3f, 2, true);
        KeyBoxOf(this)->AddRow(g_textColor, g_textColor, true);
        KeyBoxOf(this)->AddRow(g_textColor, g_textColor, true);
        SetCellText(m_questionBox, 0, 0, 2);
        SetCellText(m_questionBox, 0, 1, 3);
        KeyBoxOf(this)->SetHighlight(1);
        PlaceBox(
            KeyBoxOf(this),
            MEVector2((1.0f - KeyBoxOf(this)->GetSize().m_x) * 0.5f, (1.0f - KeyBoxOf(this)->GetSize().m_y) * 0.5f)
        );
        KeyBoxOf(this)->SetRealTime(true);
        g_world->AddChild(m_questionBox.m_ptr);
        if (g_audioManager) {
            g_audioManager->SetMute(true);
        }
        m_paused = true;
        m_showsQuestion = true;
        return;
    }
    if (m_questionBox.m_ptr) {
        KeyBoxOf(this)->Kill();
        if (m_questionBox.m_ptr) {
            KeyBoxOf(this)->Release();
            m_questionBox.m_ptr = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    m_paused = false;
    m_showsQuestion = false;
}
