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
    ON_COMMAND(0x3f5, OnCmd1013)
    ON_COMMAND(0x3f6, OnCmd1014)
    ON_COMMAND(0x3f7, OnCmd1015)
    ON_COMMAND(0x3f8, OnCmd1016)
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x00460af0
void CAdvancedDlg::OnCmd1013() // name guessed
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
void CAdvancedDlg::OnCmd1014() // name guessed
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
void CAdvancedDlg::OnCmd1015() // name guessed
{
    CDetailDlg dialog;
    dialog.DoModal();
}

// FUNCTION: GRACHTEN 0x00460f90
void CAdvancedDlg::OnCmd1016() // name guessed
{
    CTroubleDlg dialog;
    dialog.DoModal();
}
