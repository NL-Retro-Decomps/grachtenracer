/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "moviemodule.h"

#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "gameconfig.h"
#include "grachtenapp.h"
#include "mainwindow.h"
#include "screens.h"

DECOMP_SIZE_ASSERT(CMovieModule, 0x54)

// FUNCTION: GRACHTEN 0x0042d800
CMovieModule::CMovieModule(CString p_file) : m_file(p_file), m_replacedAPI(false)
{
}

// FUNCTION: GRACHTEN 0x0042d8a0
CMovieModule::~CMovieModule()
{
}

// Starts the movie: makes sure the 3D API is a Direct3D one that can show
// it, then looks for the file on the CD-ROM drives and plays it from the
// first drive that has it. names guessed
// FUNCTION: GRACHTEN 0x0042d910
void CMovieModule::Open()
{
    if (theApp.m_config.GetSkipVideosByte()) {
        return;
    }
    MED3D* api = dynamic_cast<MED3D*>(g_3dAPI); // name guessed
    if (!api || !api->m_primaryDriver) {
        bool unk = g_3dAPI->m_windowed; // name guessed
        delete g_3dAPI;
        g_3dAPI = NULL;
        new MED3D(theApp.GetMainWindow()->m_hWnd, 640, 480, unk, 16, 0, 0);
        m_replacedAPI = true;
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
void CMovieModule::Close()
{
    if (!theApp.m_config.GetSkipVideosByte()) {
        m_movie.Close();
        if (m_replacedAPI) {
            delete g_3dAPI;
            g_3dAPI = NULL;
            theApp.m_config.m_display.CreateAPI(theApp.m_pMainWnd->m_hWnd);
        }
    }
}

// FUNCTION: GRACHTEN 0x0042dae0
int CMovieModule::Update()
{
    if (theApp.m_config.GetSkipVideosByte()) {
        return CHOICE_MOVIE_DONE;
    }
    m_movie.Update();
    if (m_movie.m_playing == 0) {
        return CHOICE_MOVIE_DONE;
    }
    MEReadInput();
    if (g_keyboard && (g_keyboard->IsKeyDown(0x20) || g_keyboard->IsKeyDown(0x1b) || g_keyboard->IsKeyDown(0x0d))) {
        return CHOICE_MOVIE_DONE;
    }
    return 0;
}
