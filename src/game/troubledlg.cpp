#include "troubledlg.h"

#include "gameconfig.h"
#include "sound.h"

DECOMP_SIZE_ASSERT(CTroubleDlg, 0x200)

// The message map at 0x004ee108 has no entries.
BEGIN_MESSAGE_MAP(CTroubleDlg, CDialog)
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x00462520
CTroubleDlg::CTroubleDlg(CWnd* p_parent) : CDialog(0x70, p_parent)
{
}

// FUNCTION: GRACHTEN 0x00462630
void CTroubleDlg::DoDataExchange(CDataExchange* p_dx)
{
    DDX_Control(p_dx, IDOK, m_unk0x5c);
    DDX_Control(p_dx, IDCANCEL, m_unk0x98);
    DDX_Control(p_dx, 0x3fc, m_unk0xd4);
    DDX_Control(p_dx, 0x3f8, m_unk0x110);
    DDX_Control(p_dx, 0x3f7, m_unk0x14c);
    DDX_Control(p_dx, 0x3f6, m_unk0x188);
    DDX_Control(p_dx, 0x3f5, m_unk0x1c4);
}

// FUNCTION: GRACHTEN 0x004626c0
BOOL CTroubleDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(g_stringTable.GetString(10167));
    m_unk0xd4.SetWindowText(g_stringTable.GetString(10190));
    m_unk0x188.SetWindowText(g_stringTable.GetString(10191));
    m_unk0x1c4.SetWindowText(g_stringTable.GetString(10192));
    m_unk0x14c.SetWindowText(g_stringTable.GetString(10193));
    m_unk0x110.SetWindowText(g_stringTable.GetString(10194));

    m_unk0x188.SetCheck(!g_gameConfig.GetUnk0x58Byte());
    m_unk0x1c4.SetCheck(!g_gameConfig.m_display.m_unk0x28);
    m_unk0x14c.SetCheck(!g_gameConfig.m_display.m_unk0x29);
    m_unk0x110.SetCheck(!g_gameConfig.m_unk0x40);

    m_unk0x5c.SetWindowText(g_stringTable.GetString(0));
    m_unk0x98.SetWindowText(g_stringTable.GetString(1));
    return TRUE;
}

// FUNCTION: GRACHTEN 0x00462820
void CTroubleDlg::OnOK()
{
    g_gameConfig.SetUnk0x58(m_unk0x188.GetCheck() == 0);
    g_gameConfig.m_display.m_unk0x28 = m_unk0x1c4.GetCheck() == 0;
    g_gameConfig.m_display.m_unk0x29 = m_unk0x14c.GetCheck() == 0;
    g_gameConfig.m_unk0x40 = m_unk0x110.GetCheck() == 0;
    CDialog::OnOK();
}
