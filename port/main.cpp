// The port's program. For now it reads the list of championships, tracks and
// characters with the game's own code, prints it, and opens a window.

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdio.h>
#include <string>

#include "files.h"
#include "game/gameinfo.h"

// The game's texts are in the Windows code page 1252.
static std::string ToUtf8(const CString& p_text)
{
    char* converted = SDL_iconv_string("UTF-8", "CP1252", p_text, p_text.GetLength() + 1);
    std::string text = converted ? converted : (const char*) p_text;
    SDL_free(converted);
    return text;
}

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

// One frame: only the colour of the background. A window that is minimized
// has no picture to draw in.
static bool DrawFrame(SDL_GPUDevice* p_device, SDL_Window* p_window)
{
    SDL_GPUCommandBuffer* commands = SDL_AcquireGPUCommandBuffer(p_device);
    if (!commands) {
        return false;
    }
    SDL_GPUTexture* screen = NULL;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(commands, p_window, &screen, NULL, NULL)) {
        SDL_CancelGPUCommandBuffer(commands);
        return false;
    }
    if (screen) {
        SDL_GPUColorTargetInfo target = {};
        target.texture = screen;
        target.clear_color = SDL_FColor{0.09f, 0.27f, 0.36f, 1.0f};
        target.load_op = SDL_GPU_LOADOP_CLEAR;
        target.store_op = SDL_GPU_STOREOP_STORE;
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(commands, &target, 1, NULL));
    }
    return SDL_SubmitGPUCommandBuffer(commands);
}

// Runs until the window closes, or for p_frames frames when that isn't 0.
static bool RunWindow(int p_frames)
{
    SDL_Window* window = SDL_CreateWindow("Grachten Racer", 640, 480, SDL_WINDOW_RESIZABLE);
    if (!window) {
        return Fail(SDL_GetError());
    }
    SDL_GPUDevice* device =
        SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL, false, NULL);
    bool ok = device && SDL_ClaimWindowForGPUDevice(device, window);
    if (!ok) {
        Fail(SDL_GetError());
    }
    else {
        printf("Drawing with %s\n", SDL_GetGPUDeviceDriver(device));
        fflush(stdout);
        bool running = true;
        for (int frame = 0; running && (p_frames == 0 || frame < p_frames); frame++) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT
                    || (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)) {
                    running = false;
                }
            }
            if (!DrawFrame(device, window)) {
                ok = Fail(SDL_GetError());
                running = false;
            }
        }
        SDL_ReleaseWindowFromGPUDevice(device, window);
    }
    SDL_DestroyGPUDevice(device);
    SDL_DestroyWindow(window);
    return ok;
}

static int Usage()
{
    fprintf(stderr, "Usage: grachtenracer [--game FOLDER] [--list] [--frames N]\n"
                    "  --game FOLDER  the installed game, the folder with Media in it\n"
                    "                 (without it: the folder of this program)\n"
                    "  --list         print the tracks and characters, without a window\n"
                    "  --frames N     close the window after N frames\n");
    return 2;
}

int main(int argc, char* argv[])
{
    const char* base = SDL_GetBasePath();
    std::string folder = base ? base : ".";
    bool list = false;
    int frames = 0;
    for (int i = 1; i < argc; i++) {
        std::string argument = argv[i];
        if (argument == "--game" && i + 1 < argc) {
            folder = argv[++i];
        }
        else if (argument == "--list") {
            list = true;
        }
        else if (argument == "--frames" && i + 1 < argc) {
            frames = atoi(argv[++i]);
        }
        else {
            return Usage();
        }
    }

    g_showErrors = !list && frames == 0;
    PortSetGameFolder(folder);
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
        ok = SDL_Init(SDL_INIT_VIDEO) ? RunWindow(frames) : Fail(SDL_GetError());
        SDL_Quit();
    }
    DeleteGameInfo();
    return ok ? 0 : 1;
}
