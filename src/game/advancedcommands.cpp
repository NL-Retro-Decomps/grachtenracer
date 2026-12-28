/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "advanceddlg.h"
#include "grachtenapp.h" // theApp.m_config

#include <istream> // VC6 ctype initialization for the dialog commands
#include "detaildlg.h"
#include "engine/medialog.h"
#include "gameconfig.h"
#include "troubledlg.h"

// The dialog's message map: four ON_COMMAND entries (0x3f5 up to 0x3f8),
// stored at 0x004edc70.
BEGIN_MESSAGE_MAP(CAdvancedDlg, CDialog)
    ON_COMMAND(0x3f5, OnVideo)
    ON_COMMAND(0x3f6, OnAudio)
    ON_COMMAND(0x3f7, OnDetails)
    ON_COMMAND(0x3f8, OnTrouble)
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x00460af0
void CAdvancedDlg::OnVideo()
{
    EnableWindow(FALSE);
    MEVideoDialog dialog(m_hWnd, 0x17);
    dialog.m_config = theApp.m_config.m_display;
    if (dialog.Run()) {
        theApp.m_config.m_display = dialog.m_config;
    }
    EnableWindow(TRUE);
}

// FUNCTION: GRACHTEN 0x00460c60
void CAdvancedDlg::OnAudio()
{
    EnableWindow(FALSE);
    MEAudioDialog dialog(2, "Media\\AudioTest.wav", m_hWnd, 3);
    dialog.m_config = theApp.m_config.m_audio;
    if (dialog.Run()) {
        theApp.m_config.m_audio = dialog.m_config;
    }
    EnableWindow(TRUE);
}

// FUNCTION: GRACHTEN 0x00460d30
void CAdvancedDlg::OnDetails()
{
    CDetailDlg dialog;
    dialog.DoModal();
}

// FUNCTION: GRACHTEN 0x00460f90
void CAdvancedDlg::OnTrouble()
{
    CTroubleDlg dialog;
    dialog.DoModal();
}
