#include "advanceddlg.h"
#include "grachtenapp.h" // theApp.m_config

#include "detaildlg.h"
#include "engine/medialog.h"
#include "gameconfig.h"
#include "sound.h"
#include "troubledlg.h"

DECOMP_SIZE_ASSERT(CAdvancedDlg, 0x188)

// The dialog's message map: four ON_COMMAND entries (0x3f5 up to 0x3f8),
// stored at 0x004edc70.
BEGIN_MESSAGE_MAP(CAdvancedDlg, CDialog)
    ON_COMMAND(0x3f5, OnCmd1013)
    ON_COMMAND(0x3f6, OnCmd1014)
    ON_COMMAND(0x3f7, OnCmd1015)
    ON_COMMAND(0x3f8, OnCmd1016)
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x004608f0
CAdvancedDlg::CAdvancedDlg(CWnd* p_parent) : CDialog(0x81, p_parent)
{
}

// FUNCTION: GRACHTEN 0x004609d0
void CAdvancedDlg::DoDataExchange(CDataExchange* p_dx)
{
    DDX_Control(p_dx, IDOK, m_unk0x5c);
    DDX_Control(p_dx, 0x3f5, m_unk0x98);
    DDX_Control(p_dx, 0x3f8, m_unk0xd4);
    DDX_Control(p_dx, 0x3f6, m_unk0x110);
    DDX_Control(p_dx, 0x3f7, m_unk0x14c);
}

// FUNCTION: GRACHTEN 0x00460a40
BOOL CAdvancedDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(g_stringTable.GetString(10145));
    m_unk0x98.SetWindowText(g_stringTable.GetString(100));
    m_unk0xd4.SetWindowText(g_stringTable.GetString(10167));
    m_unk0x110.SetWindowText(g_stringTable.GetString(200));
    m_unk0x14c.SetWindowText(g_stringTable.GetString(10166));
    m_unk0x5c.SetWindowText(g_stringTable.GetString(10168));
    return TRUE;
}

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
