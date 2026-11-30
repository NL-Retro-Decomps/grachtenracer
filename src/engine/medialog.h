#ifndef MEDIALOG_H
#define MEDIALOG_H

#include <afx.h>
#include <commctrl.h>
#include <vector>

#include "decomp.h"

// The kind of control, kept in its GWL_USERDATA. name guessed
enum MEDialogControlType {
    c_label = 0,
    c_button = 1,
    c_comboBox = 2,
    c_checkBox = 3,
    c_slider = 4
};

// A dialog window with its own message loop. The class name comes from the
// RTTI; the members and methods are not known yet.
// VTABLE: GRACHTEN 0x004ef7dc
class MEDialog {
public:
    MEDialog(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d); // not decompiled yet
    virtual ~MEDialog();
    virtual void VTable0x04(int) {}         // vtable+0x04, a button was clicked
    virtual void VTable0x08(int p_id);      // vtable+0x08, a combo box changed
    virtual void VTable0x0c(int) {}         // vtable+0x0c, a check box was clicked
    virtual void VTable0x10(int p_id);      // vtable+0x10, a slider moved
    virtual int Run();                      // vtable+0x14, name guessed: runs the dialog until it ends

    void CreateLabel(int p_id, int p_x, int p_y, int p_width, int p_height, bool p_center, const char* p_text); // name guessed
    void CreateButton(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text);              // name guessed
    void CreateComboBox(int p_id, int p_x, int p_y, int p_width, int p_height);                                // name guessed
    void FillComboBox(int p_id, const std::vector<CString>& p_items);                                          // name guessed
    void CreateCheckBox(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text);            // name guessed
    void CreateSlider(int p_id, int p_x, int p_y, int p_width, int p_height);                                  // name guessed
    void SetupSlider(int p_id, int p_min, int p_max, int p_tickFrequency);                                     // name guessed
    void SetComboSelection(int p_id, int p_index);   // name guessed
    int GetComboSelection(int p_id);                 // name guessed
    void SetCheck(int p_id, bool p_check);           // name guessed
    bool IsChecked(int p_id);                        // name guessed
    int GetSliderPos(int p_id);                      // name guessed
    void SetSliderPos(int p_id, int p_pos);          // name guessed
    void SetItemText(int p_id, const char* p_text);  // name guessed
    void EnableItem(int p_id, bool p_enable);        // name guessed
    bool IsItemEnabled(int p_id);                    // name guessed
    void End(int p_result);                          // name guessed

    // name guessed: called by the window procedure with the dialog of the window
    static LRESULT CALLBACK HandleMessage(MEDialog* p_dialog, HWND p_hwnd, UINT p_msg, WPARAM p_wParam, LPARAM p_lParam);

    HWND m_hwnd;          // 0x04, name guessed
    HFONT m_font;         // 0x08, name guessed: given to every control
    bool m_done;          // 0x0c, name guessed
    int m_result;         // 0x10, name guessed
};

// The video settings dialog.
// VTABLE: GRACHTEN 0x004eeb6c
class MEVideoDialog : public MEDialog {
public:
    MEVideoDialog(undefined4 p_a, undefined4 p_b); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0049aec0
    // MEVideoDialog::`scalar deleting destructor'
    virtual ~MEVideoDialog();
    void VTable0x04(int p_id); // vtable+0x04
    void VTable0x0c(int p_id); // vtable+0x0c

    void FUN_0049cd90(); // applies the settings?
};

// The audio settings dialog.
// VTABLE: GRACHTEN 0x004eeb88
class MEAudioDialog : public MEDialog {
public:
    MEAudioDialog(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d); // not decompiled yet
    // FUNCTION: GRACHTEN 0x004a1530
    // MEAudioDialog::`scalar deleting destructor'
    virtual ~MEAudioDialog();
};

#endif // MEDIALOG_H
