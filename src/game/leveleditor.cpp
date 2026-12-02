#include "leveleditor.h"

#include "engine/audio/meaudio.h"
#include "engine/me3dapi.h"
#include "engine/memath.h"
#include "engine/meinput.h"
#include "game.h"
#include "grachtenapp.h"
#include "mainwindow.h"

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

// Every message box in this file reads the text and then the window before
// it calls GetEditorTitle, the order of an inline function's arguments.
// name guessed
inline bool AskYesNo(CWnd* p_window, const char* p_text)
{
    return p_window->MessageBox(p_text, GetEditorTitle(), MB_YESNO | MB_ICONQUESTION) == IDYES;
}

// FUNCTION: GRACHTEN 0x00423f70
bool CLevelEditor::VTable0x08()
{
    CString text("Quit this excellent editor?"); // name guessed
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
    bool quit = AskYesNo(theApp.m_pMainWnd, text); // name guessed
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
    return quit;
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

// The caption of the editor's message boxes: one of these jokes at random.
// FUNCTION: GRACHTEN 0x0042b8d0
const char* GetEditorTitle() // name guessed
{
    const char* titles[] = { // name guessed
        "29A, the hexadecimal of the Beast.",
        "A bug in the code is worth two in the documentation.",
        "A)bort, R)etry or S)elf-destruct?",
        "A)bort, R)etry, I)nfluence with large hammer.",
        "APATHY ERROR:  Don't bother striking any key.",
        "Artificial Intelligence: Making computers behave like they do in the movies.",
        "Beware of programmers who carry screwdrivers.",
        "God is REAL, unless explicitly declared INTEGER.",
        "How do I set my laser printer on stun?",
        "I just found the last bug.",
        "If it was easy, the hardware people would take care of it.",
        "It works better when you turn the brightness up.",
        "f u cn rd ths, u cn gt a gd jb n cmptr prgmmng",
        "Feet smell? Nose runs? Hey, you're upside down!",
        "Goalie for the dart team.",
        "Twisted mind? No, just bent in several strategic places.",
        "Nothing is so smiple that it can't be screwed up",
        "How complicated can it be? A loop's a loop isn't it?",
        "Black holes are where God divided by zero.",
        "Vote anarchist",
        "I'm a Lumberjack and I'm Okay...",
        "I can see clearly now, the brain is gone...",
        "Perhaps a sedative?",
        "May fortune favor the foolish.",
        "What you get when you don't get what you want.",
        "#define struct union /* great space saver */",
        "It'll be in v1.2....I promise!",
        "(c) 2000 Elmer Fudd.  All wights weserwved. Hehehehe.",
        NULL
    };
    int count = 1; // name guessed
    while (titles[count]) {
        count++;
    }
    return titles[MERandom(count)];
}

// The exe keeps one out-of-line copy of this getter of the audio manager
// global; this file's camera code calls it three times. name guessed
// FUNCTION: GRACHTEN 0x0042c9b0
MEAudioManager* GetAudioManager() // name guessed
{
    return g_audioManager;
}
