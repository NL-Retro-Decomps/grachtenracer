#include "moviemodule.h"

#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "gameconfig.h"
#include "grachtenapp.h"
#include "mainwindow.h"

DECOMP_SIZE_ASSERT(CMovieModule, 0x54)

// FUNCTION: GRACHTEN 0x0042d800
CMovieModule::CMovieModule(CString p_file) : m_file(p_file), m_unk0x50(false)
{
}

// FUNCTION: GRACHTEN 0x0042d8a0
CMovieModule::~CMovieModule()
{
}

// Starts the movie: makes sure the 3D API is a Direct3D one that can show
// it, then looks for the file on the CD-ROM drives and plays it from the
// first drive that has it. 96.64%: for MED3D's constructor the original
// loads the main window before the old API's flag; ours loads the flag
// first, and a local for the window makes it worse. names guessed
// FUNCTION: GRACHTEN 0x0042d910
void CMovieModule::VTable0x0c()
{
    if (theApp.m_config.GetUnk0x58Byte()) {
        return;
    }
    MED3D* api = dynamic_cast<MED3D*>(g_unk0x522e6c); // name guessed
    if (!api || !api->m_unk0x42c) {
        bool unk = g_unk0x522e6c->m_unk0x18; // name guessed
        delete g_unk0x522e6c;
        g_unk0x522e6c = NULL;
        new MED3D(theApp.m_pMainWnd->m_hWnd, 640, 480, unk, 16, 0, 0);
        m_unk0x50 = true;
    }
    DWORD drives = GetLogicalDrives(); // name guessed
    for (int i = 0; i < 26; i++) {
        if ((drives >> i) & 1) {
            char root[] = "X:\\"; // name guessed
            root[0] = 'A' + i;
            if (GetDriveType(root) == DRIVE_CDROM) {
                CString path = root + m_file; // name guessed
                if (MEFileExists(path)) {
                    m_file = path;
                    break;
                }
            }
        }
    }
    m_movie.Open(m_file);
    m_movie.Play();
}

// The video is over when the settings say so, when the stream is gone or
// when a key is pressed. Member and return values name guessed
// FUNCTION: GRACHTEN 0x0042da90
void CMovieModule::VTable0x10()
{
    if (!theApp.m_config.GetUnk0x58Byte()) {
        m_movie.Close();
        if (m_unk0x50) {
            delete g_unk0x522e6c;
            g_unk0x522e6c = NULL;
            theApp.m_config.m_display.CreateAPI(theApp.m_pMainWnd->m_hWnd);
        }
    }
}

// FUNCTION: GRACHTEN 0x0042dae0
int CMovieModule::UpdateMusic()
{
    if (theApp.m_config.GetUnk0x58Byte()) {
        return 0x19;
    }
    m_movie.Update();
    if (m_movie.m_playing == 0) {
        return 0x19;
    }
    MEReadInput();
    if (g_keyboard && (g_keyboard->IsKeyDown(0x20) || g_keyboard->IsKeyDown(0x1b) || g_keyboard->IsKeyDown(0x0d))) {
        return 0x19;
    }
    return 0;
}
