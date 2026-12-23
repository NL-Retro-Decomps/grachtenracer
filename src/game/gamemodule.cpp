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
#include "engine/meround.h"

// As in the canal reader, walking the allocator directly changes how
// much VC6 can inline in the enclosing destructor. These are non-owning
// pointers during destruction. VTable0x10 already deletes the sounds.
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
static const float g_unk0x4ece14 = 100.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ece10
static const float g_unk0x4ece10 = 150.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ece0c
static const float g_unk0x4ece0c = 200.0f; // name guessed

// The members at 0x20 to 0x4c are MERefPtr members (the exception states 0
// to 8). names guessed
// FUNCTION: GRACHTEN 0x0041f860
CGameModule::CGameModule()
    : m_unk0x18(false), m_unk0x19(true), m_unk0x1a(false), m_unk0x1b(false), m_unk0x1c(true), m_unk0x20(),
      m_unk0x24(), m_unk0x28(), m_unk0x2c(), m_unk0x30(), m_unk0x34(), m_unk0x38(0),
      m_unk0x3c(), m_unk0x44(5), m_unk0x4c()
{
    switch (theApp.m_config.GetViewDistance()) {
    case 1:
        m_unk0x40 = g_unk0x4ece10;
        break;
    case 2:
        m_unk0x40 = g_unk0x4ece0c;
        break;
    default:
        m_unk0x40 = g_unk0x4ece14;
        break;
    }
}

// FUNCTION: GRACHTEN 0x0041f940
CString CGameModule::VTable0x18()
{
    return "SightGame";
}

// FUNCTION: GRACHTEN 0x0041f970
undefined4 CGameModule::VTable0x1c()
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
void CGameModule::VTable0x10()
{
    for (unsigned long i = 0; i < m_unk0x50.size(); i++) {
        delete m_unk0x50[i];
        m_unk0x50[i] = NULL;
    }
    if (g_objectList.m_unk0x00) {
        g_objectList.m_unk0x00->EnableAmbientSounds(false);
    }
    if (m_unk0x20.m_ptr) {
        m_unk0x20.m_ptr->VTable0x04();
        if (m_unk0x20.m_ptr) {
            m_unk0x20.m_ptr->ReleaseCount();
            m_unk0x20.m_ptr = NULL;
            ((CRefHolder*) &m_unk0x20)->AddRefHolder();
        }
    }
    if (m_unk0x34.m_ptr) {
        m_unk0x34.m_ptr->VTable0x04();
        if (m_unk0x34.m_ptr) {
            m_unk0x34.m_ptr->ReleaseCount();
            m_unk0x34.m_ptr = NULL;
        }
    }
    if (m_unk0x3c.m_ptr) {
        m_unk0x3c.m_ptr->VTable0x04();
        if (m_unk0x3c.m_ptr) {
            m_unk0x3c.m_ptr->ReleaseCount();
            m_unk0x3c.m_ptr = NULL;
        }
    }
    if (m_unk0x4c.m_ptr) {
        m_unk0x4c.m_ptr->VTable0x04();
        MERelease(m_unk0x4c.m_ptr);
    }
    g_objectList.ReleaseEntries();
    MERelease(g_world);
}

// Pauses the game, makes a new world and puts the level, the boats, the
// shutter, the chase camera, the info display and a red text in it, sets the
// level's fog (or a default without fog) and starts the clock again.
// names guessed
// FUNCTION: GRACHTEN 0x0041fbf0
void CGameModule::VTable0x0c()
{
    g_game->SetPaused(true);
    m_unk0x44 = 0;
    m_unk0x38 = 0;

    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->ReleaseCount();
        }
        g_world = world;
        ((CRefHolder*) &g_world)->AddRefHolder();
    }
    g_objectList.m_unk0x00->FUN_0040eae0();
    g_objectList.m_unk0x04->FUN_004119e0();
    g_objectList.MakeBoats();
    for (unsigned long i = 0; i < ((std::vector<CObjectEntry>&) g_objectList.m_unk0x08).size(); i++) {
        g_world->AddChild((MEControl*) g_objectList.m_block.m_first[i].m_unk0x08);
    }

    CShutterControl* shutter = new CShutterControl(); // name guessed
    if (m_unk0x4c.m_ptr != shutter) {
        if (m_unk0x4c.m_ptr) {
            m_unk0x4c.m_ptr->ReleaseCount();
            m_unk0x4c.m_ptr = NULL;
        }
        m_unk0x4c.m_ptr = shutter;
        ((CRefHolder*) &m_unk0x4c)->AddRefHolder();
    }
    MEControl* p_shutter = m_unk0x4c.m_ptr;
    g_world->AddChild(p_shutter);
    m_unk0x4c.m_ptr->FUN_0044f330(true);

    MECameraControl* camera = new CChaseCamera(); // name guessed
    if (m_unk0x3c.m_ptr != camera) {
        if (m_unk0x3c.m_ptr) {
            m_unk0x3c.m_ptr->ReleaseCount();
            m_unk0x3c.m_ptr = NULL;
        }
        m_unk0x3c.m_ptr = camera;
        ((CRefHolder*) &m_unk0x3c)->AddRefHolder();
    }
    MEControl* p_camera = m_unk0x3c.m_ptr;
    g_world->AddChild(p_camera);

    CInGameInfoControl* info = new CInGameInfoControl(); // name guessed
    if (m_unk0x34.m_ptr != info) {
        if (m_unk0x34.m_ptr) {
            m_unk0x34.m_ptr->ReleaseCount();
            m_unk0x34.m_ptr = NULL;
        }
        m_unk0x34.m_ptr = info;
        if (info) {
            info->AddRef();
        }
    }
    MEControl* p_info = m_unk0x34.m_ptr;
    g_world->AddChild(p_info);

    FUN_00420130();
    FUN_0041ff40();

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
    if (m_unk0x20.m_ptr != text) {
        if (m_unk0x20.m_ptr) {
            m_unk0x20.m_ptr->ReleaseCount();
            m_unk0x20.m_ptr = NULL;
        }
        m_unk0x20.m_ptr = text;
        if (text) {
            text->AddRef();
        }
    }
    m_unk0x20.m_ptr->m_unk0x19 = false;

    g_unk0x522e6c->VTable0x08(NULL);
    g_world->VTable0x48(!g_objectList.m_unk0x04 ? MEWorldUnk0xb0(0) : g_objectList.m_unk0x04->m_fog);
    MEReadInput();
    g_game->SetPaused(false);
    g_game->Update();
    g_game->Update();
}

// A zeroed CThreeDwords with an inline constructor: the original builds the
// splash's zero offset inline instead of calling 0x00413490. names guessed
struct CZeroThreeDwords { // SIZE 0x0c, name guessed
    CZeroThreeDwords() : m_unk0x00(0.0f), m_unk0x04(0.0f), m_unk0x08(0.0f) {}
    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
};

// Makes and deletes again the effects and the power-up models of a race, so
// that their files are loaded before the race starts. names guessed
// FUNCTION: GRACHTEN 0x0041ff40
void CGameModule::FUN_0041ff40()
{
    LoadMissileTrailTexture();
    delete CMissileControl::CreateExplosion(METransform());
    delete CTorpedoControl::CreateExplosion(METransform());
    delete CMineControl::CreateExplosion(METransform());
    delete CFloatingControl::CreateSplash(METransform(), (const CThreeDwords&) CZeroThreeDwords());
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
void CGameModule::FUN_00420130()
{
    if (!g_audioManager) {
        return;
    }
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\Jump.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\MineExplo.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\GoMineBoat.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HomingMisLoop.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HitHMissileBoat.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\GoHMissileBoat.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", NULL));
    m_unk0x50.push_back(AudioManager()->Get3DSource("Media\\Powerups\\GoTorpedoBoat.wav", NULL));
    m_unk0x50.push_back(AudioManager()->GetStereoSource("Media\\Powerups\\PickUpUp.wav", NULL, false));
}

// Moves p_matrix over p_distance along p_axis. Names guessed.
static inline void MoveAlong(METransform& p_matrix, const CThreeDwords& p_axis, float p_distance)
{
    CThreeDwords offset(p_axis.m_unk0x00 * p_distance, p_axis.m_unk0x04 * p_distance, p_axis.m_unk0x08 * p_distance); // name guessed
    p_matrix.Translate((const MEVector3&) offset);
}

// Advances the race by one frame: reads input, updates music, logic, world,
// 3D audio listener and renders the scene plus optional debug overlay.
// names guessed
// FUNCTION: GRACHTEN 0x00420470
int CGameModule::UpdateMusic()
{
    g_game->Update();
    MEReadInput();
    if (m_unk0x1a) {
        if (g_activeInput && g_keyboard && (g_keyboard->m_keysPressed[0x20] || g_keyboard->m_keysPressed[0x0d])) {
            ShowHelp(false);
        }
    }
    else if (m_unk0x1b) {
        FUN_00420920();
    }
    else {
        HandleKeys();
    }

    m_unk0x38 = 0;
    CModule::UpdateMusic();
    if (!m_unk0x1a) {
        VTable0x20();
    }

    g_world->VTable0x08();
    g_unk0x522e6c->VTable0x40();

    METransform listenerMatrix = m_unk0x3c->m_matrix; // name guessed
    CThreeDwords zAxis(listenerMatrix.m_unk0x00[2], listenerMatrix.m_unk0x00[6], listenerMatrix.m_unk0x00[10]); // name guessed
    MoveAlong(listenerMatrix, zAxis, -3.0f);
    g_audioManager->GetListener()->UpdateFromTransform(listenerMatrix);

    MEVector3* velocity = m_unk0x3c->GetUnk0xa0() ? m_unk0x3c->GetUnk0xa0()->GetUnk0x94Ptr() : m_unk0x3c->GetUnk0x94Ptr(); // name guessed
    g_audioManager->GetListener()->SetVelocity(velocity->m_x, velocity->m_y, velocity->m_z);
    g_audioManager->Update();

    if (!g_unk0x522e6c->VTable0x38()) {
        return 0x13;
    }

    g_unk0x522e6c->VTable0x28();
    g_unk0x522e6c->VTable0x0c(0.1f, m_unk0x40, m_unk0x3c->VTable0x48());
    m_unk0x3c->SetView();
    g_world->VTable0x0c();

    if (m_unk0x20->m_unk0x19) {
        CString debugText; // name guessed
        GetDebugText(debugText);
        CObjectEntry* active = g_objectList.FindActive(); // name guessed
        MEVector3 pos = m_unk0x3c->m_matrix.GetPosition(); // name guessed
        if (active && active->m_unk0x08) {
            pos = ((MEControl*) active->m_unk0x08)->m_matrix.GetPosition();
        }
        CString line; // name guessed
        line.Format("%s, pos (%d, %d)", (const char*) debugText, MERound(pos.m_x), MERound(pos.m_z));
        ((METextControl*) ((CMenuControlHolder&) m_unk0x20).Get())->SetText(line);
        m_unk0x20->VTable0x0c();
    }

    g_unk0x522e6c->VTable0x3c();
    g_game->SetPaused(m_unk0x18);
    return m_unk0x38;
}

// Start the race with the camera and display following the active boat,
// or the first boat if none is active. The shutter separates the start,
// the race itself (slot 0x24), a restart and leaving the race. Names guessed.
// FUNCTION: GRACHTEN 0x00420770
void CGameModule::VTable0x20()
{
    switch (m_unk0x44) {
    case 0:
        if (m_unk0x18) {
            TogglePause();
        }
        g_objectList.StartRace();
        if (g_objectList.FindActive()) {
            MEControl* target = (MEControl*) g_objectList.FindActive()->m_unk0x08; // name guessed
            m_unk0x3c.m_ptr->VTable0x44(target);
            if (m_unk0x34.m_ptr) {
                m_unk0x34.m_ptr->SetTarget(m_unk0x3c.m_ptr->m_unk0xa0);
            }
        }
        else {
            m_unk0x3c.m_ptr->VTable0x44((MEControl*) g_objectList.m_block.m_first->m_unk0x08);
            if (m_unk0x34.m_ptr) {
                m_unk0x34.m_ptr->SetTarget((MEControl*) g_objectList.m_block.m_first->m_unk0x08);
            }
        }
        if (m_unk0x28.m_ptr) {
            m_unk0x28.m_ptr->FUN_00450080();
            if (m_unk0x28.m_ptr) {
                m_unk0x28.m_ptr->ReleaseCount();
                m_unk0x28.m_ptr = NULL;
                ((CRefHolder*) &m_unk0x28)->AddRefHolder();
            }
        }
        if (m_unk0x34.m_ptr) {
            m_unk0x34.m_ptr->m_unk0x190 = false;
        }
        m_unk0x4c.m_ptr->FUN_0044f330(true);
        g_game->Update();
        g_game->Update();
        m_unk0x4c.m_ptr->FUN_0044f290();
        m_unk0x44 = 1;
        PlayRandomTrack();
        break;
    case 1:
        if (m_unk0x18) {
            TogglePause();
        }
        if (m_unk0x4c.m_ptr->m_mode == 1) {
            m_unk0x4c.m_ptr->FUN_0044f330(false);
            g_objectList.SwitchOnBoats();
            if (m_unk0x34.m_ptr) {
                m_unk0x34.m_ptr->m_unk0x190 = true;
            }
            m_unk0x44 = 2;
        }
        break;
    case 2:
        VTable0x24();
        break;
    case 3:
        if (m_unk0x18) {
            TogglePause();
        }
        if (m_unk0x4c.m_ptr->m_mode == 3) {
            m_unk0x44 = 0;
        }
        break;
    case 4:
        if (m_unk0x18) {
            TogglePause();
        }
        if (m_unk0x4c.m_ptr->m_mode == 3) {
            m_unk0x38 = 0x13;
            m_unk0x44 = 5;
        }
        break;
    }
}

// The pause box. name guessed
static inline CTextBoxControl* PauseBoxOf(CGameModule* p_module)
{
    return p_module->m_unk0x2c;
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

// Builds two text boxes: an empty one at 0x28 for the caller to fill, opened
// at once when p_unk is set, and one with a single line of text at 0x2c.
// names guessed
// FUNCTION: GRACHTEN 0x00420b90
void CGameModule::FUN_00420b90(bool p_unk)
{
    if (m_unk0x28.m_ptr) {
        m_unk0x28.m_ptr->VTable0x04();
        ((CRefHolder*) &m_unk0x28)->SetRef(NULL);
    }
    if (m_unk0x2c.m_ptr) {
        PauseBoxOf(this)->VTable0x04();
        ((CRefHolder*) &m_unk0x2c)->SetRef(NULL);
    }
    CTextBoxControl* box = new CTextBoxControl( // name guessed
        // STRING: GRACHTEN 0x004ecdbc
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
        g_textSizeLarge
    );
#pragma inline_depth(0)
    if (m_unk0x28.m_ptr != box) {
        ((MERefPtr<MEReferencable>*) &m_unk0x28)->Clear();
        m_unk0x28.m_ptr = box;
        ((CRefHolder*) &m_unk0x28)->AddRefHolder();
    }
#pragma inline_depth()
    CTextBoxControl* title = m_unk0x28.m_ptr; // name guessed
    title->m_unk0x139 = g_textColorLight;
    title->m_unk0x13d = g_textColorLight;
    SetLineSpace(m_unk0x28.m_ptr, g_lineSpace);
    SetBoxBorder(m_unk0x28.m_ptr, g_unk0x522e6c->m_viewport, g_border);
    if (p_unk) {
        m_unk0x28.m_ptr->FUN_00450070();
    }
    MEControl* child = m_unk0x28.m_ptr; // name guessed
    g_world->AddChild(child);

    box = new CTextBoxControl(
        "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
        g_textSizeSmall
    );
    if (m_unk0x2c.m_ptr != box) {
#pragma inline_depth(0)
        ((MERefPtr<MEReferencable>*) &m_unk0x2c)->Clear();
#pragma inline_depth()
        m_unk0x2c.m_ptr = box;
        if (m_unk0x2c.m_ptr) {
            PauseBoxOf(this)->AddRef();
        }
    }
    SetBoxBorder(PauseBoxOf(this), g_unk0x522e6c->m_viewport, g_border);
    PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
    PauseBoxOf(this)->AddColumn(0.1f, 2, true);
    PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
    PauseBoxOf(this)->AddRow(g_textColor, g_textColor, true);
    SetCellText(m_unk0x2c, 1, 0, 0x2715);
    PauseBoxOf(this)->SetHighlight(0);
    float top = 1.0f - m_unk0x2c.m_ptr->GetSize().m_y - g_textSizeSmall.m_y; // name guessed
    PlacePauseBox(m_unk0x2c, RoomBeside(PauseBoxOf(this)), top);
    g_world->AddChild(PauseBoxOf(this));
}

// Pauses the game and shows a box with the pause text, or takes it away
// again. The sound is muted while the game is paused. The box goes in and
// out through the out-of-line MERefPtr::Clear (0x0041b700) and
// CRefHolder::AddRefHolder (0x00403f20), as in helicamera.cpp. names guessed
// FUNCTION: GRACHTEN 0x00420eb0
void CGameModule::TogglePause()
{
    m_unk0x18 = !m_unk0x18;
    if (m_unk0x18) {
        if (g_audioManager) {
            g_audioManager->SetMute(true);
        }
        if (m_unk0x34.m_ptr) {
            m_unk0x34.m_ptr->m_unk0x198 = true;
        }
#pragma inline_depth(0)
        if (m_unk0x2c.m_ptr) {
            m_unk0x2c.m_ptr->VTable0x04();
            if (m_unk0x2c.m_ptr) {
                ((MERefPtr<MEReferencable>*) &m_unk0x2c)->Clear();
                m_unk0x2c.m_ptr = NULL;
            }
        }
#pragma inline_depth()
        CTextBoxControl* box = new CTextBoxControl( // name guessed
            "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
            g_textSizeSmall
        );
#pragma inline_depth(0)
        if (m_unk0x2c.m_ptr != box) {
            ((MERefPtr<MEReferencable>*) &m_unk0x2c)->Clear();
            m_unk0x2c.m_ptr = box;
            ((CRefHolder*) &m_unk0x2c)->AddRefHolder();
        }
#pragma inline_depth()
        SetBoxBorder(PauseBoxOf(this), g_unk0x522e6c->m_viewport, g_border);
        PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
        PauseBoxOf(this)->AddColumn(0.5f, 2, true);
        PauseBoxOf(this)->AddColumn(g_textSizeSmall.m_x, 0, false);
        PauseBoxOf(this)->AddRow(g_textColor, g_textColor, true);
        SetCellText(m_unk0x2c, 1, 0, 0x2717);
        PauseBoxOf(this)->SetHighlight(0);
        float top = 1.0f - m_unk0x2c.m_ptr->GetSize().m_y - g_textSizeSmall.m_y; // name guessed
        PlacePauseBox(m_unk0x2c, RoomBeside(PauseBoxOf(this)), top);
        g_world->AddChild(PauseBoxOf(this));
        return;
    }
    if (m_unk0x2c.m_ptr) {
        m_unk0x2c.m_ptr->VTable0x04();
        if (m_unk0x2c.m_ptr) {
            m_unk0x2c.m_ptr->ReleaseCount();
            m_unk0x2c.m_ptr = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    if (m_unk0x34.m_ptr) {
        m_unk0x34.m_ptr->m_unk0x198 = false;
    }
}

// Shows the module's help text, once the module has a name, and notes in the
// profile that it has been seen; or takes it away again. The sound is muted
// while it is shown. names guessed
// FUNCTION: GRACHTEN 0x00421160
void CGameModule::ShowHelp(bool p_show)
{
    if (p_show) {
        if (!VTable0x18().IsEmpty()) {
            if (theApp.FUN_00405cc0()) {
                AddToList(theApp.FUN_00405cc0(), VTable0x18());
            }
            CHelpTextControl* help = new CHelpTextControl(VTable0x1c()); // name guessed
            if (m_unk0x24.m_ptr != help) {
                if (m_unk0x24.m_ptr) {
                    m_unk0x24.m_ptr->ReleaseCount();
                    m_unk0x24.m_ptr = NULL;
                }
                m_unk0x24.m_ptr = help;
                ((CRefHolder*) &m_unk0x24)->AddRefHolder();
            }
            g_world->AddChild(m_unk0x24.m_ptr);
            if (g_audioManager) {
                g_audioManager->SetMute(true);
            }
            m_unk0x18 = true;
            m_unk0x1a = true;
            return;
        }
    }
    if (m_unk0x24.m_ptr) {
        m_unk0x24.m_ptr->VTable0x04();
        if (m_unk0x24.m_ptr) {
            m_unk0x24.m_ptr->Release();
            m_unk0x24.m_ptr = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    m_unk0x18 = false;
    m_unk0x1a = false;
}

// The text box the keys work on. name guessed
static inline CTextBoxControl* KeyBoxOf(CGameModule* p_module)
{
    return p_module->m_unk0x30;
}

// Shows a box with a question (string 0x2716) and two answers (strings 2 and
// 3) that FUN_00420920 moves between; or takes it away again. The sound is
// muted while it is shown. names guessed
// FUNCTION: GRACHTEN 0x00421300
void CGameModule::FUN_00421300(bool p_show)
{
    if (p_show) {
        CTextBoxControl* box = new CTextBoxControl( // name guessed
            "textbox_ii.bmp", "textbox_ii_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSizeSmall,
            g_textSizeLarge
        );
#pragma inline_depth(0)
        if (m_unk0x30.m_ptr != box) {
            ((MERefPtr<MEReferencable>*) &m_unk0x30)->Clear();
            m_unk0x30.m_ptr = box;
            ((CRefHolder*) &m_unk0x30)->AddRefHolder();
        }
#pragma inline_depth()
        CTextBoxControl* title = KeyBoxOf(this); // name guessed
        title->m_unk0x139 = g_textColorLight;
        title->m_unk0x13d = g_textColorLight;
        CTextBoxControl* highlight = KeyBoxOf(this); // name guessed
        highlight->m_unk0x160 = true;
        highlight->m_unk0x161 = g_textColorLight;
        SetLineSpace(KeyBoxOf(this), g_lineSpace);
        SetBoxBorder(KeyBoxOf(this), g_unk0x522e6c->m_viewport, g_border);
        KeyBoxOf(this)->SetTitle(std::string(g_stringTable.GetString(0x2716)), true);
        KeyBoxOf(this)->AddColumn(0.3f, 2, true);
        KeyBoxOf(this)->AddRow(g_textColor, g_textColor, true);
        KeyBoxOf(this)->AddRow(g_textColor, g_textColor, true);
        SetCellText(m_unk0x30, 0, 0, 2);
        SetCellText(m_unk0x30, 0, 1, 3);
        KeyBoxOf(this)->SetHighlight(1);
        PlaceBox(
            KeyBoxOf(this),
            MEVector2((1.0f - KeyBoxOf(this)->GetSize().m_x) * 0.5f, (1.0f - KeyBoxOf(this)->GetSize().m_y) * 0.5f)
        );
        KeyBoxOf(this)->SetRealTime(true);
        g_world->AddChild(m_unk0x30.m_ptr);
        if (g_audioManager) {
            g_audioManager->SetMute(true);
        }
        m_unk0x18 = true;
        m_unk0x1b = true;
        return;
    }
    if (m_unk0x30.m_ptr) {
        KeyBoxOf(this)->VTable0x04();
        if (m_unk0x30.m_ptr) {
            KeyBoxOf(this)->Release();
            m_unk0x30.m_ptr = NULL;
        }
    }
    if (g_audioManager) {
        g_audioManager->SetMute(false);
    }
    m_unk0x18 = false;
    m_unk0x1b = false;
}
