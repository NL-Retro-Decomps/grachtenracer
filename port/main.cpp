// The port's program: it runs the game, or shows a track to fly through or the
// boats.

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdio.h>
#include <string>

#include "engine/audio/menullaudio.h"
#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "engine/mematerial.h"
#include "engine/memodellist.h"
#include "engine/metextureinfo.h"
#include "compare/racelog.h"
#include "files.h"
#include "game/game.h"
#include "game/gameinfo.h"
#include "game/objectlist.h"
#include "game/sound.h"
#include "mesdlaudio.h"
#include "mesdlgpu.h"
#include "mesdlinput.h"
#include "show.h"
#include "text.h"

static void PrintGameInfo(CGameInfo* p_info)
{
    for (CChampionshipInfo* championship : p_info->GetChampionships()) {
        printf("%s\n", ToUtf8(championship->m_info.m_name).c_str());
        for (CTrackInfo* track : championship->GetTracks()) {
            printf("    %s (%s)\n", ToUtf8(track->m_name).c_str(), ToUtf8(track->m_stageFile).c_str());
        }
    }
    printf("Characters\n");
    for (CCharacterInfo* character : p_info->GetCharacters()) {
        printf("    %s: speed %lu, acceleration %lu, steering %lu\n", ToUtf8(character->m_name).c_str(),
               character->m_speed, character->m_acceleration, character->m_steering);
    }
    fflush(stdout);
}

// With --list or --frames nobody may be there to close a message box.
static bool g_showErrors = true;

static bool Fail(const char* p_text)
{
    fprintf(stderr, "%s\n", p_text);
    if (g_showErrors) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Grachten Racer", p_text, NULL);
    }
    return false;
}

void SetGameStrings(); // src/game/gamestrings.cpp

static HWND GetWindowHandle(SDL_Window* p_window)
{
#ifdef _WIN32
    return (HWND) SDL_GetPointerProperty(SDL_GetWindowProperties(p_window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#else
    return (HWND) p_window; // compat/linux/windows.cpp takes it as that
#endif
}

struct Options {
    int m_frames;             // stop after so many; 0 runs until the window closes
    int m_track;              // race here without the menus; -1 for the menus
    int m_character;          // who the player is in that race
    bool m_autopilot;         // the computer steers the player's boat
    bool m_fly;               // no race, a camera to fly through the track
    int m_boat;               // show the boats, starting with this one; -1 for a track
    std::string m_raceLog;    // write down a race in this file (compare/README.md)
    bool m_keys;              // in that race a fixed list of keys steers
    std::string m_screenshot; // the last picture goes here
    int m_width;              // of the window
    int m_height;
    bool m_window;            // asked for with --window, so don't start in full screen
};

// Whether the player left the game in full screen. Not in GrachtenRacer.cfg: that has a
// switch for it, but the original's files all say full screen.
static const char* g_windowFile = "\\port.cfg";

static bool LoadFullScreen()
{
    int fullScreen = 0;
    if (PortHasSaveFolder()) {
        if (FILE* file = PortOpenFile(g_windowFile, "r")) {
            if (fscanf(file, "fullscreen %d", &fullScreen) != 1) {
                fullScreen = 0;
            }
            fclose(file);
        }
    }
    return fullScreen == 1;
}

static void SaveFullScreen(bool p_fullScreen)
{
    if (!PortHasSaveFolder()) {
        return;
    }
    FILE* file = PortOpenFile(g_windowFile, "w");
    if (!file) {
        fprintf(stderr, "Full screen will not be remembered.\n");
        return;
    }
    fprintf(file, "fullscreen %d\n", p_fullScreen ? 1 : 0);
    fclose(file);
}

// Alt+Enter switches full screen on and off. True for a key the game must not get: that
// Enter would choose something in a menu, and so would its repeats after Alt is up again.
static bool HandleFullScreenKey(SDL_Window* p_window, const SDL_Event& p_event)
{
    static bool s_held = false;
    if (p_event.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN) {
        SDL_HideCursor();
    }
    else if (p_event.type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN) {
        SDL_ShowCursor();
    }
    if ((p_event.type != SDL_EVENT_KEY_DOWN && p_event.type != SDL_EVENT_KEY_UP)
        || (p_event.key.key != SDLK_RETURN && p_event.key.key != SDLK_KP_ENTER)) {
        return false;
    }
    if (p_event.type == SDL_EVENT_KEY_UP) {
        s_held = false;
        return false;
    }
    if ((p_event.key.mod & SDL_KMOD_ALT) && !p_event.key.repeat) {
        s_held = true;
        bool fullScreen = !(SDL_GetWindowFlags(p_window) & SDL_WINDOW_FULLSCREEN);
        if (SDL_SetWindowFullscreen(p_window, fullScreen)) {
            SaveFullScreen(fullScreen);
        }
        else {
            fprintf(stderr, "No full screen: %s\n", SDL_GetError());
        }
    }
    return s_held;
}

static bool RunWindow(CGameInfo* p_info, const Options& p_options)
{
    bool fullScreen = !p_options.m_window && p_options.m_frames == 0 && LoadFullScreen();
    SDL_Window* window = SDL_CreateWindow("Grachten Racer", p_options.m_width, p_options.m_height,
                                          SDL_WINDOW_RESIZABLE | (fullScreen ? SDL_WINDOW_FULLSCREEN : 0));
    if (!window) {
        return Fail(SDL_GetError());
    }
    if (fullScreen) {
        SDL_HideCursor();
    }
    MESDLGPU* api = new MESDLGPU(window, GetWindowHandle(window)); // becomes g_3dAPI
    bool ok = api->m_ok;
    if (!ok) {
        Fail(SDL_GetError());
    }
    else {
        // As CGrachtenApp::InitInstance does it.
        g_textureCache.m_rootFolder = GetModulePath() + "\\";
        g_textureCache.LoadIndex("Media\\TextureDB.idx", "Media\\TextureDB.dat");
        MEInitialize();
        // Either one becomes g_audioManager. A race that is written down has no sound.
        if (!p_options.m_raceLog.empty() || !(new MESDLAudioManager("Media\\audioinfo.iff"))->m_ready) {
            new MENullAudioManager(GetWindowHandle(window), "Media\\audioinfo.iff");
        }
        new MESDLKeyboard; // these become g_keyboard and g_mouse
        new MESDLMouse(window);
        g_activeInput = g_mouse;

        SetGameStrings();
        g_stringTable.Load("\\media\\language.iff");

        RaceLogOptions raceLog = {p_options.m_raceLog.c_str(), SDL_max(p_options.m_track, 0), p_options.m_character,
                                  20, p_options.m_frames, p_options.m_keys, 0.0f};
        Show* show;
        if (p_options.m_boat >= 0) {
            show = MakeBoatShow(p_info, p_options.m_boat);
        }
        else if (p_options.m_fly) {
            show = MakeTrackShow(p_info, SDL_max(p_options.m_track, 0));
        }
        else {
            show = MakeGameShow(window, p_info, p_options.m_track, p_options.m_character, p_options.m_autopilot,
                                p_options.m_raceLog.empty() ? NULL : &raceLog);
        }
        bool running = show->Open();
        if (!running) {
            ok = Fail("Can't load it. The messages before this one say why.");
        }
        if (show->WantsMouse() && p_options.m_frames == 0) {
            g_mouse->SetActive(true);
        }
        Uint64 last = SDL_GetTicks();
        for (int frame = 0; running && (p_options.m_frames == 0 || frame < p_options.m_frames); frame++) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (HandleFullScreenKey(window, event)) {
                    continue;
                }
                MEHandleSDLEvent(event);
                if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                    api->UpdateSize();
                }
                if (running && !show->HandleEvent(event)) {
                    running = false;
                }
            }
            if (!running) {
                break;
            }
            Uint64 now = SDL_GetTicks();
            // A test has to give the same picture every time.
            if (!show->Draw(p_options.m_frames ? 0.0125f : (now - last) * 0.001f)) {
                running = false;
            }
            last = now;
            if (!api->m_ok) {
                ok = Fail(SDL_GetError());
                running = false;
            }
        }
        if (ok && !p_options.m_screenshot.empty() && !api->SaveScreenshot(p_options.m_screenshot.c_str())) {
            ok = Fail(SDL_GetError());
        }
        delete show;
    }
    // The model list has to go before the lists of the engine that its models
    // are in; in the original the order of the files took care of that.
    g_models.Vec().clear();
    // The stage first: it takes its things out of the scenery.
    delete g_objectList.m_unk0x04;
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;
    g_objectList.m_unk0x04 = NULL;
    MEShutdown(); // also deletes api
    SDL_DestroyWindow(window);
    return ok;
}

static int Usage()
{
    fprintf(stderr, "Usage: grachtenracer [--game FOLDER] [--saves FOLDER] [--list]\n"
                    "                    [--track N [--character N]]\n"
                    "                    [--fly | --boat N | --autopilot] [--window WxH] [--frames N] [--screenshot FILE]\n"
                    "                    [--race-log FILE [--keys]]\n"
                    "  --game FOLDER  the installed game, the folder with Media in it\n"
                    "                 (without it: the folder of this program)\n"
                    "  --saves FOLDER where the profiles, settings and high scores are kept\n"
                    "                 (without it: a folder of your own, see the README)\n"
                    "  --list         print the tracks and characters, without a window\n"
                    "  --track N      no menus: race on this track, 1 for the first of --list\n"
                    "  --character N  and as this character, 1 for the first of --list\n"
                    "  --autopilot    the computer steers your boat too\n"
                    "  --fly          no race: fly through the track with the arrow keys and the\n"
                    "                 mouse; Page Up and Page Down go to the other tracks\n"
                    "  --boat N       start with this boat, 1 to 10; the arrow keys show the others\n"
                    "  --window WxH   start in a window of this size\n"
                    "  --frames N     close the window after N frames\n"
                    "  --screenshot FILE  save the last picture as a .bmp file\n"
                    "  --race-log FILE  write down where the boats are in each frame of a race,\n"
                    "                 with --track, --character and --frames; for compare/README.md\n"
                    "  --keys         in that race a fixed list of keys steers\n");
    return 2;
}

int main(int argc, char* argv[])
{
    const char* base = SDL_GetBasePath();
    std::string folder = base ? base : ".";
    std::string saves;
    bool list = false;
    Options options = {0, -1, 0, false, false, -1, "", false, "", 1024, 768, false};
    for (int i = 1; i < argc; i++) {
        std::string argument = argv[i];
        if (argument == "--game" && i + 1 < argc) {
            folder = argv[++i];
        }
        else if (argument == "--saves" && i + 1 < argc) {
            saves = argv[++i];
        }
        else if (argument == "--list") {
            list = true;
        }
        else if (argument == "--frames" && i + 1 < argc) {
            options.m_frames = atoi(argv[++i]);
        }
        else if (argument == "--track" && i + 1 < argc) {
            options.m_track = atoi(argv[++i]) - 1;
        }
        else if (argument == "--character" && i + 1 < argc) {
            options.m_character = atoi(argv[++i]) - 1;
        }
        else if (argument == "--autopilot") {
            options.m_autopilot = true;
        }
        else if (argument == "--fly") {
            options.m_fly = true;
        }
        else if (argument == "--boat" && i + 1 < argc) {
            options.m_boat = atoi(argv[++i]) - 1;
            if (options.m_boat < 0) {
                options.m_boat = 0;
            }
        }
        else if (argument == "--race-log" && i + 1 < argc) {
            options.m_raceLog = argv[++i];
        }
        else if (argument == "--window" && i + 1 < argc) {
            if (sscanf(argv[++i], "%dx%d", &options.m_width, &options.m_height) != 2 || options.m_width < 1 ||
                options.m_height < 1) {
                return Usage();
            }
            options.m_window = true;
        }
        else if (argument == "--keys") {
            options.m_keys = true;
        }
        else if (argument == "--screenshot" && i + 1 < argc) {
            options.m_screenshot = argv[++i];
        }
        else {
            return Usage();
        }
    }

    g_showErrors = !list && options.m_frames == 0;
    PortSetGameFolder(folder);
    // The computer's times are no records, so a test saves nothing unless it is asked to.
    if (saves.empty() && !list && !options.m_autopilot && options.m_raceLog.empty() && options.m_frames == 0) {
        if (char* own = SDL_GetPrefPath(NULL, "Grachten Racer")) { // also makes it
            saves = own;
            SDL_free(own);
        }
        else {
            fprintf(stderr, "Nothing will be saved: %s\n", SDL_GetError());
        }
    }
    PortSetSaveFolder(saves);
    CGameInfo* info = GetGameInfo();
    if (!info->m_ok || info->GetChampionships().empty()) {
        std::string text = "Can't read Media/GameInfo.iff in " + folder
            + "\nStart the program with --game and the folder of the installed game.";
        Fail(text.c_str());
        DeleteGameInfo();
        return 1;
    }
    PrintGameInfo(info);

    bool ok = true;
    if (!list) {
        ok = SDL_Init(SDL_INIT_VIDEO) ? RunWindow(info, options) : Fail(SDL_GetError());
        SDL_Quit();
    }
    DeleteGameInfo();
    return ok ? 0 : 1;
}
