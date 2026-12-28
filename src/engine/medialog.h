/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEDIALOG_H
#define MEDIALOG_H

#include <afx.h>
#include <commctrl.h>
#include <map>
#include <vector>

#include "decomp.h"
#include "engine/meconfig.h"
#include "game/music.h"

// The kind of control, kept in its GWL_USERDATA.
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
    static std::map<HWND, MEDialog*> s_dialogs;

    MEDialog(HWND p_parent, int p_width, int p_height, const char* p_title);
    // FUNCTION: GRACHTEN 0x004b05d0
    // MEDialog::`scalar deleting destructor'
    virtual ~MEDialog();
    virtual void OnButton(int) {}         // vtable+0x04, a button was clicked
    virtual void OnComboBox(int p_id);      // vtable+0x08, a combo box changed
    // The linker keeps one copy of this empty function for many classes.
    // FUNCTION: GRACHTEN 0x004b0ef0
    virtual void OnCheckBox(int) {}         // vtable+0x0c, a check box was clicked
    virtual void OnSlider(int p_id);      // vtable+0x10, a slider moved
    virtual int Run();                      // vtable+0x14, runs the dialog until it ends

    void CreateLabel(int p_id, int p_x, int p_y, int p_width, int p_height, bool p_center, const char* p_text);
    void CreateButton(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text);
    void CreateComboBox(int p_id, int p_x, int p_y, int p_width, int p_height);
    void FillComboBox(int p_id, const std::vector<const char*>& p_items);
    void CreateCheckBox(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text);
    void CreateSlider(int p_id, int p_x, int p_y, int p_width, int p_height);
    void SetupSlider(int p_id, int p_min, int p_max, int p_tickFrequency);
    void SetComboSelection(int p_id, int p_index);
    int GetComboSelection(int p_id);
    void SetCheck(int p_id, bool p_check);
    bool IsChecked(int p_id);
    int GetSliderPos(int p_id);
    void SetSliderPos(int p_id, int p_pos);
    void SetItemText(int p_id, const char* p_text);
    void EnableItem(int p_id, bool p_enable);
    bool IsItemEnabled(int p_id);
    void End(int p_result);

    // called by the window procedure with the dialog of the window
    static LRESULT CALLBACK HandleMessage(MEDialog* p_dialog, HWND p_hwnd, UINT p_msg, WPARAM p_wParam, LPARAM p_lParam);

    HWND m_hwnd;          // 0x04
    HFONT m_font;         // 0x08, given to every control
    bool m_done;          // 0x0c
    int m_result;         // 0x10
};

// VC6 registers the guarded cleanup of MEDialog::s_dialogs with atexit.
// TEMPLATE: GRACHTEN 0x004b0320
// $E43

// GLOBAL: GRACHTEN 0x005248d8
// $S44

// The destructor of s_dialogs follows the guarded exit code at 0x004b0320.
// TEMPLATE: GRACHTEN 0x004b0340
// ??1?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@std@@QAE@XZ

// The members of s_dialogs (medialog.cpp) the exe has out of line. Several
// are copies the linker shares with other maps of pointers.
// TEMPLATE: GRACHTEN 0x0040ae00
// ?begin@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GRACHTEN 0x0041b690
// ??0?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@std@@QAE@ABU?$less@PAUHWND__@@@1@ABV?$allocator@PAVMEDialog@@@1@@Z

// TEMPLATE: GRACHTEN 0x0041c370
// ?_Dec@const_iterator@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x00467d50
// ?_Insert@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@IAE?AViterator@12@PAU_Node@12@03788d00f

// TEMPLATE: GRACHTEN 0x00467fa0
// ?_Lbound@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@IBEPAU_Node@12@ABQAUHWND__@@@Z

// TEMPLATE: GRACHTEN 0x004970c0
// ?_Ubound@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@IBEPAU_Node@12@ABQAUHWND__@@@Z

// TEMPLATE: GRACHTEN 0x004b0f60
// ?erase@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GRACHTEN 0x004b1330
// ?_Erase@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@IAEXPAU_Node@12@@Z

// TEMPLATE: GRACHTEN 0x004b1370
// ?_Min@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@KAPAU_Node@12@PAU312@@Z

// TEMPLATE: GRACHTEN 0x004b1390
// ?_Inc@const_iterator@?$_Tree@PAUHWND__@@U?$pair@QAUHWND__@@PAVMEDialog@@@std@@U_Kfn@?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@3@U?$less@PAUHWND__@@@3@V?$allocator@PAVMEDialog@@@3@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x004b13e0
// ?_Construct@std@@YAXPAU?$pair@QAUHWND__@@PAVMEDialog@@@1@ABU21@@Z

// The lists the video dialog chooses from, three levels deep. Probably
// drivers, their screen modes and the depths of a mode.
struct MEVideoListItem { // SIZE 0x0c
    // The order the dialog's insertion sort (in the big function at
    // 0x0049afc0) puts the items of a list in: by the width, and by the
    // height when those are equal.
    bool operator<(const MEVideoListItem& p_other) const; // 0x0049a550

    // What the dialog's search compares for the same list.
    bool operator==(const MEVideoListItem& p_other) const; // 0x0049a580

    // The name is the size as text 0x77 shows it.
    MEVideoListItem(int p_width, int p_height); // inline in mevideodialog.cpp

    CString m_name; // 0x00, the text of item 0x3f1
    int m_width;    // 0x04, FindItem looks for 640 here
    int m_height;   // 0x08, and for 480 here
};

struct MEVideoListDepth { // SIZE 0x18
    MEVideoListDepth(int p_bits); // the bit depth, sets m_name
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0049b7e0
    // MEVideoListDepth::~MEVideoListDepth

    // The index of the item of that size, else of 640 by 480, else 0.
    int FindItem(int p_width, int p_height);

    // FUNCTION: GRACHTEN 0x004a0d40
    // MEVideoListDepth::`scalar deleting destructor'

    CString m_name;                       // 0x00
    int m_bits;                           // 0x04, the dialog prefers 16
    std::vector<MEVideoListItem> m_items; // 0x08
};

struct MEVideoListDevice { // SIZE 0x2c
    MEVideoListDevice(const char* p_name, bool p_canBeWindowed, const GUID& p_device, const char* p_glLibrary);
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0049b630
    // MEVideoListDevice::~MEVideoListDevice

    // FUNCTION: GRACHTEN 0x004a0d60
    // MEVideoListDevice::`scalar deleting destructor'

    CString m_name;                         // 0x00
    bool m_canBeWindowed;                   // 0x04, the dialog puts it in check box 0x3f2
    GUID m_device;                          // 0x08, the dialog copies it into MEDisplayConfig
    CString m_glLibrary;                    // 0x18
    std::vector<MEVideoListDepth> m_depths; // 0x1c
};

struct MEVideoListEntry { // SIZE 0x18
    MEVideoListEntry(int p_api, const char* p_name);

    CString m_name;                           // 0x00, the name
    int m_api;                                // 0x04
    std::vector<MEVideoListDevice> m_devices; // 0x08
};

// The original calls MEAudioSetting's destructor here: the linker kept one
// copy of the two.
// TEMPLATE: GRACHTEN 0x0049e520
// std::allocator<MEVideoListItem>::destroy

// MEVideoListDevice's destructor calls it for each element.
// TEMPLATE: GRACHTEN 0x0049e530
// std::allocator<MEVideoListDepth>::destroy

// The video dialog's destructor calls it for each element.
// TEMPLATE: GRACHTEN 0x0049e540
// std::allocator<MEVideoListDevice>::destroy

// The big dialog function (0x0049afc0) keeps its lists in a map from an int
// to mode items: operator[] builds the pair (0x0049e450) and calls insert,
// and the map is destroyed at the end.
// TEMPLATE: GRACHTEN 0x0049e450
// ??0?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@QAE@ABHABV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@1@@Z

// TEMPLATE: GRACHTEN 0x0049e2f0
// ?insert@?$map@HV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@U?$less@H@2@V?$allocator@V?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@2@@std@@QAE?AU?$pair@Viterator@?$_Tree@HU?$pair@$$CBHV?$vector@Ue5e92066

// The video list's map destructor. The exe's copy has the same code as
// several other maps' destructors; this one sits in the video dialog's code.
// TEMPLATE: GRACHTEN 0x0049b710
// ??1?$map@HV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@U?$less@H@2@V?$allocator@V?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@2@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049ea70
// ?_Insert@?$_Tree@HU?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@U_Kfn@?$map@HV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@U?$less@H@2@V?$allocator@V?$vector@UMEVideoListItem@@V?5d6c1969

// TEMPLATE: GRACHTEN 0x004a0460
// ?_Construct@std@@YAXPAU?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@1@ABU21@@Z

// It also calls the _Inc of the map from an int to a string (0x0046da40).
// TEMPLATE: GRACHTEN 0x0049d880
// ??1?$_Tree@HU?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@U_Kfn@?$map@HV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@U?$less@H@2@V?$allocator@V?$vector@UMEVideoListItem@@V?$alloca76ac8e0

// TEMPLATE: GRACHTEN 0x0049e550
// ?erase@?$_Tree@HU?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@U_Kfn@?$map@HV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@U?$less@H@2@V?$allocator@V?$vector@UMEVideoListItem@@V?$aa7b25268

// The erase the map's destructor and clear call out of line.
// TEMPLATE: GRACHTEN 0x0049e930
// ?_Erase@?$_Tree@HU?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@U_Kfn@?$map@HV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@U?$less@H@2@V?$allocator@V?$vector@UMEVideoListItem@@V?$40de30e9

// TEMPLATE: GRACHTEN 0x0049d940
// ??1?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@QAE@XZ

// The pair's deleting destructor, which the map's destructor (0x0049d880)
// calls for each node it frees.
// TEMPLATE: GRACHTEN 0x004a0d80
// ??_G?$pair@$$CBHV?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@@std@@QAEPAXI@Z

// The capacity of the mode items' list and the size of the device entries'
// list. The exe keeps them out of line (0x0049d980 and 0x0049e040, called
// by the list builders around 0x0049b260 and the insert at 0x0049de40). The
// decorated name for the capacity, because vector has a second overload that
// takes a size.
// TEMPLATE: GRACHTEN 0x0049d980
// ?capacity@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0049e040
// std::vector<MEVideoListDevice,std::allocator<MEVideoListDevice> >::size

// The original shares size() across vectors of 0x18-byte records, including
// the model loader's (mecontrol.h). The mode list's insert and the device
// list's fill and copy_backward all call this specialization.
// TEMPLATE: GRACHTEN 0x004aea20
// ?size@?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@QBEIXZ

// BEGIN video list claims
// The video list builders resize the lists of the dialog; the exe keeps the
// resizes and the helpers they call out of line.
// TEMPLATE: GRACHTEN 0x0049d9a0
// ?insert@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QAEPAUMEVideoListItem@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049dbf0
// ?insert@?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@QAEPAUMEVideoListDepth@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049de40
// ?insert@?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@QAEPAUMEVideoListDevice@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049e0e0
// ?insert@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@QAEPAUMEVideoListEntry@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004a07f0
// ??4MEVideoListDevice@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x004a0570
// ??4MEVideoListDepth@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x004a0aa0
// ??4MEVideoListEntry@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x0049ffe0
// ?copy_backward@std@@YAPAUMEVideoListEntry@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049fd50
// ?fill@std@@YAXPAUMEVideoListEntry@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f290
// ?copy_backward@std@@YAPAUMEVideoListDepth@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049f020
// ?fill@std@@YAXPAUMEVideoListDepth@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f510
// ?_Construct@std@@YAXPAUMEVideoListDepth@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049ef80
// ?copy_backward@std@@YAPAUMEVideoListItem@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049db80
// ?_Destroy@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@IAEXPAUMEVideoListItem@@0@Z

// TEMPLATE: GRACHTEN 0x0049dbb0
// ?_Ucopy@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@IAEPAUMEVideoListItem@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049ddd0
// ?_Destroy@?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@IAEXPAUMEVideoListDepth@@0@Z

// TEMPLATE: GRACHTEN 0x0049de00
// ?_Ucopy@?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@IAEPAUMEVideoListDepth@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049e070
// ?_Destroy@?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@IAEXPAUMEVideoListDevice@@0@Z

// TEMPLATE: GRACHTEN 0x0049e0a0
// ?_Ucopy@?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@IAEPAUMEVideoListDevice@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049e2c0
// ?_Destroy@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@IAEXPAUMEVideoListEntry@@0@Z

// TEMPLATE: GRACHTEN 0x0049ea00
// ?_Ucopy@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@IAEPAUMEVideoListEntry@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049e970
// ?_Ufill@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@IAEXPAUMEVideoListItem@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049e9a0
// ?_Ufill@?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@IAEXPAUMEVideoListDepth@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049e9d0
// ?_Ufill@?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@IAEXPAUMEVideoListDevice@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049ea40
// ?_Ufill@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@IAEXPAUMEVideoListEntry@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049ef40
// ?fill@std@@YAXPAUMEVideoListItem@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049efc0
// ?_Construct@std@@YAXPAUMEVideoListItem@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f600
// ?fill@std@@YAXPAUMEVideoListDevice@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f8b0
// ?copy_backward@std@@YAPAUMEVideoListDevice@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049fb70
// ?_Construct@std@@YAXPAUMEVideoListDevice@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004a0280
// ?_Construct@std@@YAXPAUMEVideoListEntry@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004a0540
// ??4MEVideoListItem@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x0049fd10
// ?construct@?$allocator@UMEVideoListItem@@@std@@QAEXPAUMEVideoListItem@@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049fd30
// ?_Allocate@std@@YAPAUMEVideoListItem@@HPAU2@@Z

// TEMPLATE: GRACHTEN 0x004a0420
// ?construct@?$allocator@UMEVideoListDepth@@@std@@QAEXPAUMEVideoListDepth@@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004a0440
// ?_Allocate@std@@YAPAUMEVideoListDepth@@HPAU2@@Z

// TEMPLATE: GRACHTEN 0x0049ce90
// ??4?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0049d150
// ??4?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0049d5a0
// ??4?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0049d110
// ??1?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049d560
// ??1?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049d3d0
// ?erase@?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@QAEPAUMEVideoListDepth@@PAU3@@Z

// The erase above calls these two. The linker shares the size with other
// lists of 12-byte entries.
// TEMPLATE: GRACHTEN 0x0044bb20
// ?size@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0049ef00
// ?copy@std@@YAPAUMEVideoListItem@@PBU2@0PAU2@@Z

// The video dialog (0x0049afc0) sorts the modes with it.
// TEMPLATE: GRACHTEN 0x004a0f40
// ?swap@std@@YAXAAUMEVideoListItem@@0@Z

// The sort of the depth entries (0x0049ee70) swaps them with it.
// TEMPLATE: GRACHTEN 0x004a0fe0
// ?swap@std@@YAXAAUMEVideoListDepth@@0@Z

// The video settings dialog.
// VTABLE: GRACHTEN 0x004eeb6c
class MEVideoDialog : public MEDialog {
public:
    // Bits of p_apis: 1 the Direct3D 7 devices (when DirectDraw 7 is there),
    // 2 OpenGL, 4 the software drivers, 8 GDI, 0x10 check box 0x3f2.
    MEVideoDialog(HWND p_parent, int p_apis);
    // FUNCTION: GRACHTEN 0x0049aec0
    // MEVideoDialog::`scalar deleting destructor'
    virtual ~MEVideoDialog();
    void OnButton(int p_id);   // vtable+0x04
    void OnCheckBox(int p_id); // vtable+0x0c
    void OnSlider(int p_id);   // vtable+0x10, shows the text for slider 0x3f0
    void OnComboBox(int p_id); // vtable+0x08, fills the lists below the one that changed
    int Run();                 // vtable+0x14

    void KeepChoices();      // 0x0049cd90, copies the choices into m_config
    void AddDirect3DEntry(); // 0x0049afc0, the Direct3D 7 devices and their modes
    void AddOpenGLEntry();   // 0x0049b860
    void AddSoftwareEntry(); // 0x0049be40, the Genesis software drivers
    void AddGDIEntry();      // 0x0049c380

    // Puts the names of a list in combo box p_id.
    template <class T>
    void FillNames(int p_id, const std::vector<T>& p_list)
    {
        std::vector<const char*> names;
        for (const T* it = p_list.begin(); it != p_list.end(); it++) {
            names.push_back(it->m_name);
        }
        FillComboBox(p_id, names);
    }

    // The decorated names, because the two copies share one name.
    // TEMPLATE: GRACHTEN 0x0049ed30
    // ?FillNames@MEVideoDialog@@QAEXHABV?$vector@UMEVideoListDevice@@V?$allocator@UMEVideoListDevice@@@std@@@std@@@Z

    // TEMPLATE: GRACHTEN 0x0049edd0
    // ?FillNames@MEVideoDialog@@QAEXHABV?$vector@UMEVideoListDepth@@V?$allocator@UMEVideoListDepth@@@std@@@std@@@Z

    std::vector<MEVideoListEntry> m_list; // 0x14
    MEDisplayConfig m_config;             // 0x24, the game copies its settings in and out (CAdvancedDlg)
    int m_entryIndex;                     // 0x50, index into m_list
    int m_deviceIndex;                    // 0x54, index one level down
    int m_depthIndex;                     // 0x58, index two levels down
    int m_modeIndex;                      // 0x5c, the position of slider 0x3f0
};

class MEAudioSource;

// An entry of the audio dialog's list.
struct MEAudioDialogEntry {
    MEAudioDialogEntry() {}
    MEAudioDialogEntry(const char* p_name, undefined4 p_value) : m_name(p_name), m_driver(p_value) {}

    CString m_name;      // 0x00, the text in the combo box
    undefined4 m_driver; // 0x04, what the dialog keeps when the entry is chosen; 0 is no sound
};

// The insert that push_back expands to, for the entries and for the names
// MEAudioDialog's constructor hands to FillComboBox.
// TEMPLATE: GRACHTEN 0x004a1bb0
// std::vector<MEAudioDialogEntry,std::allocator<MEAudioDialogEntry> >::insert

// The decorated name, because other element types have a std::_Construct too.
// TEMPLATE: GRACHTEN 0x004a1e50
// ?_Construct@std@@YAXPAUMEAudioDialogEntry@@ABU2@@Z

// The destructor of the entries' vector; the exe keeps it out of line even
// though MEAudioDialog's destructor inlines it.
// TEMPLATE: GRACHTEN 0x004a1b70
// ??1?$vector@UMEAudioDialogEntry@@V?$allocator@UMEAudioDialogEntry@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x004aa060
// std::vector<char const *,std::allocator<char const *> >::insert

// The audio settings dialog.
// VTABLE: GRACHTEN 0x004eeb88
class MEAudioDialog : public MEDialog {
public:
    // p_devices: bit 0 offers "no sound", bit 1 the other device.
    MEAudioDialog(int p_track, const char* p_testSound, HWND p_parent, int p_devices);
    // FUNCTION: GRACHTEN 0x004a1530
    // MEAudioDialog::`scalar deleting destructor'
    virtual ~MEAudioDialog();
    void OnButton(int p_id);   // vtable+0x04, OK keeps the choices, Cancel drops them
    void OnComboBox(int p_id); // vtable+0x08, a new device starts the audio manager again
    void OnSlider(int p_id);   // vtable+0x10, shows a slider's value and tries it out
    int Run();                 // vtable+0x14

    std::vector<MEAudioDialogEntry> m_entries; // 0x14, the items of combo box 0x3e9
    MEAudioConfig m_config;                    // 0x24, the entry and sliders 0x3eb, 0x3ee, 0x3f1
    int m_track;                               // 0x34, the CD track Run plays
    CString m_testSoundFile;                   // 0x38
    CMusic m_music;                            // 0x3c
    MEAudioSource* m_testSound;                // 0x48, deleted just before the audio manager
};

// SYNTHETIC: GRACHTEN 0x0049b550
// ??1MEVideoListEntry@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049d810
// ??1?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@QAE@XZ

#endif // MEDIALOG_H
