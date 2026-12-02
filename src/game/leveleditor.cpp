#include "leveleditor.h"

#include "engine/audio/meaudio.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "game.h"

// The level editor's file names and file-dialog filters. The exe builds
// these at start-up and registers the CString destructor with _atexit
// (thunks 0x00423ae0 up to 0x00423de0). Every name here is a guess.

// GLOBAL: GRACHTEN 0x00520a7c
static CString g_mediaLocations = "\\Media\\Locations"; // name guessed

// GLOBAL: GRACHTEN 0x00520a78
static CString g_levelFileName = "level.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a74
static CString g_boundsFileName = "bounds.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a70
static CString g_boundsTxtFileName = "bounds.txt"; // name guessed

// GLOBAL: GRACHTEN 0x00520a6c
static CString g_waterLowFileName = "water_low.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a68
static CString g_waterMediumFileName = "water_medium.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a64
static CString g_waterHighFileName = "water_high.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a60
static CString g_sceneryFileName = "scenery.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a5c
static CString g_sceneryFilter = "Scenery files (scenery.iff)|scenery.iff|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a58
static CString g_stagesDir = "Stages\\"; // name guessed

// GLOBAL: GRACHTEN 0x00520a54
static CString g_stageFilter = "Stage files (stage.iff)|stage.iff|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a50
static CString g_mediaBoats = "\\Media\\Boats"; // name guessed

// GLOBAL: GRACHTEN 0x00520a4c
static CString g_boatFilter = "Boat files (*.bct)|*.bct|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a48
static CString g_bitmapFilter = "Bitmap files (*.bmp)|*.bmp|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a44
static CString g_meoFilter = "MEO files (*.meo)|*.meo|WAV files (*.wav)|*.wav|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a40
static CString g_mesFilter = "MES files (*.mes)|*.mes|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a3c
static CString g_editorSoundFile = "Media\\Editor\\Sound.meo"; // name guessed

// STUB: GRACHTEN 0x00423df0
CLevelEditor::CLevelEditor()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0042b860
void CLevelEditor::Suspend() // name guessed
{
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
}

// FUNCTION: GRACHTEN 0x0042b890
void CLevelEditor::Resume() // name guessed
{
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
}

// The exe keeps one out-of-line copy of this getter of the audio manager
// global; this file's camera code calls it three times. name guessed
// FUNCTION: GRACHTEN 0x0042c9b0
MEAudioManager* GetAudioManager() // name guessed
{
    return g_audioManager;
}
