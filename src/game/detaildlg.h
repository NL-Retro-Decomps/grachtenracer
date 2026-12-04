#ifndef DETAILDLG_H
#define DETAILDLG_H

#include <afxwin.h>

#include "decomp.h"

// The game's "details" dialog (resource 0x68): five combo boxes with their
// labels, plus OK and Cancel. The class name comes from the RTTI; the base
// class and the member names are guesses.
// VTABLE: GRACHTEN 0x004edea4
// SIZE 0x32c
class CDetailDlg : public CDialog {
public:
    CDetailDlg(CWnd* p_parent = NULL); // p_parent name guessed

    // FUNCTION: GRACHTEN 0x00461310
    // CDetailDlg::`scalar deleting destructor'

protected:
    void DoDataExchange(CDataExchange* p_dx); // vtable+0x84
    BOOL OnInitDialog();                      // vtable+0xbc
    void OnOK();                              // vtable+0xc4
    void OnCancel();                          // vtable+0xc8

public:
    CStatic m_unk0x5c;    // 0x5c, the label of m_unk0x2f0
    CStatic m_unk0x98;    // 0x98, the label of m_unk0x2b4
    CStatic m_unk0xd4;    // 0xd4, the label of m_unk0x200
    CStatic m_unk0x110;   // 0x110, the label of m_unk0x278
    CStatic m_unk0x14c;   // 0x14c, the label of m_unk0x23c
    CButton m_unk0x188;   // 0x188, IDOK
    CButton m_unk0x1c4;   // 0x1c4, IDCANCEL
    CComboBox m_unk0x200; // 0x200, three choices, CGameConfig::m_unk0x54
    CComboBox m_unk0x23c; // 0x23c, four choices, CGameConfig::m_unk0x4c
    CComboBox m_unk0x278; // 0x278, three choices, CGameConfig::m_unk0x48
    CComboBox m_unk0x2b4; // 0x2b4, three choices, CGameConfig::m_unk0x44
    CComboBox m_unk0x2f0; // 0x2f0, three choices, CGameConfig::m_unk0x50

    DECLARE_MESSAGE_MAP()
};
// SYNTHETIC: GRACHTEN 0x00461190
// CDetailDlg::GetMessageMap

// The compiler's destructor. The linker kept the copy from the file of
// CAdvancedDlg, which opens this dialog.
// SYNTHETIC: GRACHTEN 0x00460e90
// CDetailDlg::~CDetailDlg

// GLOBAL: GRACHTEN 0x004ede80
// CDetailDlg::messageMap

#endif // DETAILDLG_H
