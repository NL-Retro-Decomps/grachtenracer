// The port's program. For now it reads the list of championships, tracks and
// characters with the game's own code, prints it, and shows the boats.

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdio.h>
#include <string>

#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/memodellist.h"
#include "engine/metextureinfo.h"
#include "files.h"
#include "game/gameinfo.h"
#include "mesdlgpu.h"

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

// The boats of the characters, one at a time, in the engine's own world with
// the lights of the game's menus. Until the game itself runs, this shows that
// the models, the textures and the renderer work.
class BoatShow {
public:
    BoatShow(CGameInfo* p_info) : m_info(p_info), m_current(0), m_control(NULL), m_angle(0.6f)
    {
        MEWorld* world = new MEWorld; // becomes g_world
        world->SetFog(MEFog(0));
        m_ambient = new MEAmbientLightControl(g_colorWhite, 0.5f, NULL);
        m_directional = new MEDirectionalLightControl(g_colorWhite, 0.4f, MEVector3(0.0f, 0.0f, 1.0f), NULL);
        world->AddChild(m_ambient);
        world->AddChild(m_directional);
    }

    ~BoatShow() { MERelease(g_world); }

    bool Show(int p_index)
    {
        int count = (int) m_info->GetCharacters().size();
        m_current = (p_index % count + count) % count;
        CCharacterInfo* character = m_info->GetCharacters()[m_current];
        if (m_control) {
            g_world->RemoveChild(m_control);
        }
        m_control = new MEModelControl(METransform(), character->m_model);
        g_world->AddChild(m_control);
        m_box = m_control->m_model->m_box;
        printf("%s: %s, %d triangles\n", ToUtf8(character->m_name).c_str(), (const char*) character->m_model,
               m_control->m_model->FUN_00482630());
        fflush(stdout);
        return m_control->m_model->FUN_00482630() > 0;
    }

    void Next(int p_step) { Show(m_current + p_step); }
    void Turn(float p_angle) { m_angle += p_angle; }

    void Draw()
    {
        // The camera goes around the middle of the boat and looks down a little.
        const float fov = 1.0f;
        MEVector3 low(m_box.m_minX, m_box.m_minY, m_box.m_minZ);
        MEVector3 high(m_box.m_maxX, m_box.m_maxY, m_box.m_maxZ);
        MEVector3 centre = (low + high) * 0.5f;
        float radius = (high - low).Length() * 0.5f;
        float distance = radius * 2.2f;
        const float down = 0.35f;
        MEVector3 forward(sin(m_angle) * cos(down), -sin(down), cos(m_angle) * cos(down));
        MEVector3 right(cos(m_angle), 0.0f, -sin(m_angle));
        MEVector3 up = forward.Cross(right);
        MEVector3 eye = centre - forward * distance;
        METransform view;
        const MEVector3* rows[3] = {&right, &up, &forward};
        for (int i = 0; i < 3; i++) {
            view.m_unk0x00[i * 4 + 0] = rows[i]->m_x;
            view.m_unk0x00[i * 4 + 1] = rows[i]->m_y;
            view.m_unk0x00[i * 4 + 2] = rows[i]->m_z;
            view.m_unk0x00[i * 4 + 3] = -rows[i]->Dot(eye);
        }
        // As the menus do it: the light is behind the camera, to the left and
        // below. The direction is the one towards the light.
        MEVector3 light = right * -0.5f + up * -0.25f - forward;
        m_directional->SetDirection(light * (1.0f / light.Length()));

        g_world->VTable0x08();
        g_3dAPI->BeginScene();
        g_3dAPI->SetViewport(NULL);
        g_3dAPI->Clear(MEColor(23, 69, 92));
        g_3dAPI->SetPerspective(radius * 0.05f, distance + radius * 4.0f, fov);
        g_3dAPI->SetViewTransform(view);
        g_world->VTable0x0c();
        g_3dAPI->EndScene();
        g_3dAPI->Flip();
    }

private:
    CGameInfo* m_info;
    int m_current;
    MEAmbientLightControl* m_ambient;
    MEDirectionalLightControl* m_directional;
    MEModelControl* m_control; // the world has the reference
    MEBoundingBox m_box;
    float m_angle;
};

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
    int m_boat;               // the first to show
    std::string m_screenshot; // the last picture goes here
};

static bool RunWindow(CGameInfo* p_info, const Options& p_options)
{
    SDL_Window* window = SDL_CreateWindow("Grachten Racer", 1024, 768, SDL_WINDOW_RESIZABLE);
    if (!window) {
        return Fail(SDL_GetError());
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
        BoatShow show(p_info);
        show.Show(p_options.m_boat);
        bool running = true;
        Uint64 last = SDL_GetTicks();
        for (int frame = 0; running && (p_options.m_frames == 0 || frame < p_options.m_frames); frame++) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }
                else if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                    api->UpdateSize();
                }
                else if (event.type == SDL_EVENT_KEY_DOWN) {
                    switch (event.key.key) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                    case SDLK_LEFT:
                        show.Next(-1);
                        break;
                    case SDLK_RIGHT:
                        show.Next(1);
                        break;
                    }
                }
            }
            Uint64 now = SDL_GetTicks();
            // A test has to give the same picture every time.
            show.Turn(p_options.m_frames ? 0.01f : (now - last) * 0.0008f);
            last = now;
            show.Draw();
            if (!api->m_ok) {
                ok = Fail(SDL_GetError());
                running = false;
            }
        }
        if (ok && !p_options.m_screenshot.empty() && !api->SaveScreenshot(p_options.m_screenshot.c_str())) {
            ok = Fail(SDL_GetError());
        }
    }
    // The model list has to go before the lists of the engine that its models
    // are in; in the original the order of the files took care of that.
    g_models.Vec().clear();
    MEClearMaterials();
    delete api;
    SDL_DestroyWindow(window);
    return ok;
}

static int Usage()
{
    fprintf(stderr, "Usage: grachtenracer [--game FOLDER] [--list] [--boat N]\n"
                    "                    [--frames N] [--screenshot FILE]\n"
                    "  --game FOLDER  the installed game, the folder with Media in it\n"
                    "                 (without it: the folder of this program)\n"
                    "  --list         print the tracks and characters, without a window\n"
                    "  --boat N       start with this boat, 1 to 10; the arrow keys show the others\n"
                    "  --frames N     close the window after N frames\n"
                    "  --screenshot FILE  save the last picture as a .bmp file\n");
    return 2;
}

int main(int argc, char* argv[])
{
    const char* base = SDL_GetBasePath();
    std::string folder = base ? base : ".";
    bool list = false;
    Options options = {0, 0, ""};
    for (int i = 1; i < argc; i++) {
        std::string argument = argv[i];
        if (argument == "--game" && i + 1 < argc) {
            folder = argv[++i];
        }
        else if (argument == "--list") {
            list = true;
        }
        else if (argument == "--frames" && i + 1 < argc) {
            options.m_frames = atoi(argv[++i]);
        }
        else if (argument == "--boat" && i + 1 < argc) {
            options.m_boat = atoi(argv[++i]) - 1;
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
