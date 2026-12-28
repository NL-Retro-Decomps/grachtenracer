/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The port's program: it runs the game, or shows a track to fly through or the
// boats.

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include <stdio.h>
#include <string.h>
#include <string>

#include "engine/audio/menullaudio.h"
#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "engine/mematerial.h"
#include "engine/memodellist.h"
#include "engine/metextureinfo.h"
#include "chooser.h"
#include "compare/racelog.h"
#include "files.h"
#include "game/game.h"
#include "game/gameinfo.h"
#include "game/objectlist.h"
#include "game/sound.h"
#include "mesdlaudio.h"
#include "meframe.h"
#include "mesdlinput.h"
#include "mesdljoystick.h"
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

#ifdef __EMSCRIPTEN__
// For MEWebGL, and as large as the page, whatever happens to that. web/game.js does full screen.
static const SDL_WindowFlags WINDOW_FLAGS = SDL_WINDOW_OPENGL | SDL_WINDOW_FILL_DOCUMENT | SDL_WINDOW_HIGH_PIXEL_DENSITY;
#else
static const SDL_WindowFlags WINDOW_FLAGS = 0;
#endif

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
    bool m_enhanced;          // the enhanced game, whatever the settings say
};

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
            // Not in GrachtenRacer.cfg: that has a switch for it, but the original's files all
            // say full screen.
            g_portSettings.m_fullScreen = fullScreen;
            PortSaveSettings();
        }
        else {
            fprintf(stderr, "No full screen: %s\n", SDL_GetError());
        }
    }
    return s_held;
}

// Whether this is a Steam Deck, or another system in Steam's Gaming Mode. That shows one program
// at a time and stretches its window, and there is no keyboard for Alt+Enter.
static bool IsGamingMode()
{
    const char* deck = SDL_getenv("SteamDeck");
    const char* desktop = SDL_getenv("XDG_CURRENT_DESKTOP");
    return (deck && !strcmp(deck, "1")) || (desktop && !strcmp(desktop, "gamescope"));
}

// The window with the game in it, from the start to the end.
class Player {
public:
    Player(CGameInfo* p_info, const Options& p_options)
        : m_info(p_info), m_options(p_options), m_window(NULL), m_api(NULL), m_show(NULL), m_ok(true), m_frame(0), m_last(0)
    {
    }

    // False when there is nothing to play. End has to be called either way.
    bool Begin()
    {
        bool fullScreen = !m_options.m_window && m_options.m_frames == 0 && (g_portSettings.m_fullScreen || IsGamingMode());
        m_window = SDL_CreateWindow("Grachten Racer", m_options.m_width, m_options.m_height,
                                    SDL_WINDOW_RESIZABLE | WINDOW_FLAGS | (fullScreen ? SDL_WINDOW_FULLSCREEN : 0));
        if (!m_window) {
            return m_ok = Fail(SDL_GetError());
        }
        if (fullScreen) {
            SDL_HideCursor();
        }
        m_api = MakeRenderer(m_window, GetWindowHandle(m_window));
        if (!m_api->m_ok) {
            return m_ok = Fail(SDL_GetError());
        }
        // As CGrachtenApp::InitInstance does it.
        g_textureCache.m_rootFolder = GetModulePath() + "\\";
        g_textureCache.LoadIndex("Media\\TextureDB.idx", "Media\\TextureDB.dat");
        MEInitialize();
        // Either one becomes g_audioManager. A race that is written down has no sound.
        if (!m_options.m_raceLog.empty() || !(new MESDLAudioManager("Media\\audioinfo.iff"))->m_ready) {
            new MENullAudioManager(GetWindowHandle(m_window), "Media\\audioinfo.iff");
        }
        new MESDLKeyboard; // these become g_keyboard and g_mouse
        new MESDLMouse(m_window);
        if (m_options.m_raceLog.empty()) { // a race that is written down has to go the same every time
            new MESDLJoystick; // g_joystick
        }
        g_activeInput = g_mouse;

        SetGameStrings();
        g_stringTable.Load("\\media\\language.iff");

        RaceLogOptions raceLog = {m_options.m_raceLog.c_str(), SDL_max(m_options.m_track, 0), m_options.m_character,
                                  20, m_options.m_frames, m_options.m_keys, 0.0f};
        m_raceLog = raceLog;
        if (m_options.m_boat >= 0) {
            m_show = MakeBoatShow(m_info, m_options.m_boat);
        }
        else if (m_options.m_fly) {
            m_show = MakeTrackShow(m_info, SDL_max(m_options.m_track, 0));
        }
        else {
            m_show = MakeGameShow(m_window, m_info, m_options.m_track, m_options.m_character, m_options.m_autopilot,
                                  m_options.m_raceLog.empty() ? NULL : &m_raceLog);
        }
        if (!m_show->Open()) {
            return m_ok = Fail("Can't load it. The messages before this one say why.");
        }
        if (m_show->WantsMouse() && m_options.m_frames == 0) {
            g_mouse->SetActive(true);
        }
        m_last = SDL_GetTicks();
        return true;
    }

    // One frame. False when it was the last one.
    bool Step()
    {
        if (m_options.m_frames != 0 && m_frame >= m_options.m_frames) {
            return false;
        }
        m_frame++;
        bool running = true;
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (HandleFullScreenKey(m_window, event)) {
                continue;
            }
            MEHandleSDLEvent(event);
            if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                m_api->UpdateSize();
            }
            if (running && !m_show->HandleEvent(event)) {
                running = false;
            }
        }
        if (!running) {
            return false;
        }
        Uint64 now = SDL_GetTicks();
        // A test has to give the same picture every time.
        if (!m_show->Draw(m_options.m_frames ? 0.0125f : (now - m_last) * 0.001f)) {
            running = false;
        }
        m_last = now;
        if (!m_api->m_ok) {
            m_ok = Fail(SDL_GetError());
            running = false;
        }
        return running;
    }

    // Cleans up; false when something went wrong on the way.
    bool End()
    {
        if (m_ok && !m_options.m_screenshot.empty() && !m_api->SaveScreenshot(m_options.m_screenshot.c_str())) {
            m_ok = Fail(SDL_GetError());
        }
        delete m_show;
        // The model list has to go before the lists of the engine that its models
        // are in; in the original the order of the files took care of that.
        g_models.Vec().clear();
        // The stage first: it takes its things out of the scenery.
        delete g_objectList.m_stage;
        delete g_objectList.m_scenery;
        g_objectList.m_scenery = NULL;
        g_objectList.m_stage = NULL;
        if (m_window) {
            MEShutdown(); // also deletes m_api
            SDL_DestroyWindow(m_window);
        }
        DeleteGameInfo();
        SDL_Quit();
        return m_ok;
    }

private:
    CGameInfo* m_info;
    Options m_options;
    RaceLogOptions m_raceLog;
    SDL_Window* m_window;
    MEFrameAPI* m_api;
    Show* m_show;
    bool m_ok;
    int m_frame;
    Uint64 m_last;
};

#ifdef __EMSCRIPTEN__
// A browser draws the page between two frames, so it calls for each one.
static void StepInBrowser(void* p_player)
{
    Player* player = (Player*) p_player;
    if (!player->Step()) {
        emscripten_cancel_main_loop();
        bool ok = player->End();
        delete player;
        emscripten_force_exit(ok ? 0 : 1);
    }
}
#endif

static bool Run(CGameInfo* p_info, const Options& p_options)
{
    Player* player = new Player(p_info, p_options);
    if (player->Begin()) {
#ifdef __EMSCRIPTEN__
        emscripten_set_main_loop_arg(StepInBrowser, player, 0, true); // doesn't come back
#else
        while (player->Step()) {
        }
#endif
    }
    bool ok = player->End();
    delete player;
    return ok;
}

static int Usage()
{
    fprintf(stderr, "Usage: grachtenracer [--game FOLDER] [--saves FOLDER] [--list]\n"
                    "                    [--track N [--character N]]\n"
                    "                    [--fly | --boat N | --autopilot] [--window WxH] [--frames N] [--screenshot FILE]\n"
                    "                    [--race-log FILE [--keys]] [--enhanced]\n"
                    "  --game FOLDER  the installed game, the folder with Media in it\n"
                    "                 (without it: the folder of this program, or else the copy\n"
                    "                 that it makes of the game you choose)\n"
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
                    "  --enhanced       play the enhanced game, also with --race-log\n"
                    "  --race-log FILE  write down where the boats are in each frame of a race,\n"
                    "                 with --track, --character and --frames; for compare/README.md\n"
                    "  --keys         in that race a fixed list of keys steers\n");
    return 2;
}

#ifdef _WIN32
// Windows gives a program without a console window nowhere to print. Started from a
// console, without its output going to a file, it prints there.
static void UseConsoleOfCaller()
{
    if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) == FILE_TYPE_UNKNOWN && AttachConsole(ATTACH_PARENT_PROCESS)) {
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    }
}
#endif

int main(int argc, char* argv[])
{
#ifdef _WIN32
    UseConsoleOfCaller();
#endif
    const char* base = SDL_GetBasePath();
    std::string folder = base ? base : ".";
    std::string saves;
    bool list = false;
    bool given = false; // --game
    Options options = {0, -1, 0, false, false, -1, "", false, "", 1024, 768, false, false};
    for (int i = 1; i < argc; i++) {
        std::string argument = argv[i];
        if (argument == "--game" && i + 1 < argc) {
            folder = argv[++i];
            given = true;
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
        else if (argument == "--enhanced") {
            options.m_enhanced = true;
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
#ifndef __EMSCRIPTEN__
    if (!given && !PortHasGame(folder)) {
        if (char* own = SDL_GetPrefPath(NULL, "Grachten Racer")) { // also makes it
            std::string copy = std::string(own) + "Game";
            SDL_free(own);
            ChooserResult result = PortHasGame(copy) ? CHOOSER_DONE : g_showErrors ? ChooseGame(copy) : CHOOSER_FAILED;
            if (result == CHOOSER_STOPPED) {
                SDL_Quit();
                return 0;
            }
            if (result == CHOOSER_DONE) {
                folder = copy;
            }
        }
    }
#endif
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
    PortLoadSettings();
    if (options.m_enhanced) {
        g_portSettings.m_enhanced = true;
    }
    if (!options.m_raceLog.empty()) {
        g_portSettings.m_enhanced = options.m_enhanced; // without, that is to compare it with the original
    }
    CGameInfo* info = GetGameInfo();
    if (!info->m_ok || info->GetChampionships().empty()) {
        std::string text = "Can't read Media/GameInfo.iff in " + folder
            + "\nPut this program in the folder of the installed game, next to the folder Media,"
              "\nor start it with --game and that folder.";
        Fail(text.c_str());
        DeleteGameInfo();
        return 1;
    }
    PrintGameInfo(info);

    if (list) {
        DeleteGameInfo();
        return 0;
    }
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        Fail(SDL_GetError());
        DeleteGameInfo();
        return 1;
    }
    return Run(info, options) ? 0 : 1;
}
