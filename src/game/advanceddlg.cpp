#include "advanceddlg.h"
#include "sound.h" // g_stringTable

DECOMP_SIZE_ASSERT(CAdvancedDlg, 0x188)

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
