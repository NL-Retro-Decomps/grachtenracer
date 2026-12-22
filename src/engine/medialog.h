#ifndef MEDIALOG_H
#define MEDIALOG_H

#include <afx.h>
#include <commctrl.h>
#include <map>
#include <vector>

#include "decomp.h"
#include "engine/meconfig.h"
#include "game/music.h"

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
    static std::map<HWND, MEDialog*> s_dialogs; // name guessed

    MEDialog(HWND p_parent, int p_width, int p_height, const char* p_title); // names guessed
    // FUNCTION: GRACHTEN 0x004b05d0
    // MEDialog::`scalar deleting destructor'
    virtual ~MEDialog();
    virtual void VTable0x04(int) {}         // vtable+0x04, a button was clicked
    virtual void VTable0x08(int p_id);      // vtable+0x08, a combo box changed
    // The linker keeps one copy of this empty function for many classes.
    // FUNCTION: GRACHTEN 0x004b0ef0
    virtual void VTable0x0c(int) {}         // vtable+0x0c, a check box was clicked
    virtual void VTable0x10(int p_id);      // vtable+0x10, a slider moved
    virtual int Run();                      // vtable+0x14, name guessed: runs the dialog until it ends

    void CreateLabel(int p_id, int p_x, int p_y, int p_width, int p_height, bool p_center, const char* p_text); // name guessed
    void CreateButton(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text);              // name guessed
    void CreateComboBox(int p_id, int p_x, int p_y, int p_width, int p_height);                                // name guessed
    void FillComboBox(int p_id, const std::vector<const char*>& p_items);                                      // name guessed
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

// VC6 registers the guarded cleanup of MEDialog::s_dialogs with atexit.
// TEMPLATE: GRACHTEN 0x004b0320
// $E43

// GLOBAL: GRACHTEN 0x005248d8
// $S44

// The destructor of s_dialogs follows the guarded exit code at 0x004b0320.
// TEMPLATE: GRACHTEN 0x004b0340
// ??1?$map@PAUHWND__@@PAVMEDialog@@U?$less@PAUHWND__@@@std@@V?$allocator@PAVMEDialog@@@4@@std@@QAE@XZ

// The members of s_dialogs (medialog.cpp) the exe has out of line. Several
// are copies the linker shares with other maps of pointers. names guessed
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
// drivers, their screen modes and the depths of a mode; all names guessed.
struct MEVideoListItem { // SIZE 0x0c
    // The order the dialog's insertion sort (in the big function at
    // 0x0049afc0) puts the items of a list in: by the width, and by the
    // height when those are equal. name guessed
    bool operator<(const MEVideoListItem& p_other) const; // 0x0049a550, name guessed

    // What the dialog's search compares for the same list. name guessed
    bool operator==(const MEVideoListItem& p_other) const; // 0x0049a580, name guessed

    // The name is the size as text 0x77 shows it. name guessed
    MEVideoListItem(int p_width, int p_height); // inline in mevideodialog.cpp

    CString m_name; // 0x00, the text of item 0x3f1
    int m_width;    // 0x04, name guessed: FindItem looks for 640 here
    int m_height;   // 0x08, name guessed: and for 480 here
};

struct MEVideoListUnk0x18 { // SIZE 0x18
    MEVideoListUnk0x18(int p_bits); // name guessed: the bit depth, sets m_unk0x00 to its name
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0049b7e0
    // MEVideoListUnk0x18::~MEVideoListUnk0x18

    // The index of the item of that size, else of 640 by 480, else 0. name guessed
    int FindItem(int p_width, int p_height);

    // FUNCTION: GRACHTEN 0x004a0d40
    // MEVideoListUnk0x18::`scalar deleting destructor'

    CString m_unk0x00;                  // 0x00
    int m_bits;                         // 0x04, name guessed: the dialog prefers 16
    std::vector<MEVideoListItem> m_items; // 0x08
};

struct MEVideoListUnk0x2c { // SIZE 0x2c
    MEVideoListUnk0x2c(const char* p_name, bool p_unk0x04, const GUID& p_device, const char* p_unk0x18); // names guessed
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0049b630
    // MEVideoListUnk0x2c::~MEVideoListUnk0x2c

    // FUNCTION: GRACHTEN 0x004a0d60
    // MEVideoListUnk0x2c::`scalar deleting destructor'

    CString m_unk0x00;                          // 0x00
    bool m_unk0x04;                             // 0x04, the dialog puts it in check box 0x3f2
    GUID m_device;                              // 0x08, name guessed: the dialog copies it into MEDisplayConfig
    CString m_unk0x18;                          // 0x18
    std::vector<MEVideoListUnk0x18> m_unk0x1c;  // 0x1c
};

struct MEVideoListEntry { // SIZE 0x18
    MEVideoListEntry(int p_id, const char* p_name); // p_id name guessed

    CString m_unk0x00;                          // 0x00, the name
    int m_unk0x04;                              // 0x04
    std::vector<MEVideoListUnk0x2c> m_unk0x08;  // 0x08
};

// The original calls MEAudioSetting's destructor here: the linker kept one
// copy of the two.
// TEMPLATE: GRACHTEN 0x0049e520
// std::allocator<MEVideoListItem>::destroy

// MEVideoListUnk0x2c's destructor calls it for each element.
// TEMPLATE: GRACHTEN 0x0049e530
// std::allocator<MEVideoListUnk0x18>::destroy

// The video dialog's destructor calls it for each element.
// TEMPLATE: GRACHTEN 0x0049e540
// std::allocator<MEVideoListUnk0x2c>::destroy

// The big dialog function (0x0049afc0) keeps its lists in a map from an int
// to mode items: operator[] builds the pair (0x0049e450) and calls insert,
// and the map is destroyed at the end. Kept out of line by the holders at
// the end of mevideodialog.cpp. names guessed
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

// 97.3%: the code is the same, but it also calls the _Inc of the map from an
// int to a string (0x0046da40), which our build keeps separate.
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
// by the list builders around 0x0049b260 and the insert at 0x0049de40); the
// holders in mevideodialog.cpp keep the copies in our build. The decorated
// name for the capacity, because vector has a second overload that takes a
// size. names guessed
// TEMPLATE: GRACHTEN 0x0049d980
// ?capacity@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0049e040
// std::vector<MEVideoListUnk0x2c,std::allocator<MEVideoListUnk0x2c> >::size

// The original shares size() across vectors of 0x18-byte records, including
// the model loader's (mecontrol.h). The mode list's insert and the device
// list's fill and copy_backward all call this specialization.
// TEMPLATE: GRACHTEN 0x004aea20
// ?size@?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@QBEIXZ

// BEGIN video list claims
// The video list builders resize the lists of the dialog; the exe keeps the
// resizes and the helpers they call out of line. See the holder at the end of
// mevideodialog.cpp. names guessed
// TEMPLATE: GRACHTEN 0x0049d9a0
// ?insert@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QAEPAUMEVideoListItem@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049dbf0
// ?insert@?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@QAEPAUMEVideoListUnk0x18@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049de40
// ?insert@?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@QAEPAUMEVideoListUnk0x2c@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049e0e0
// ?insert@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@QAEPAUMEVideoListEntry@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004a07f0
// ??4MEVideoListUnk0x2c@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x004a0570
// ??4MEVideoListUnk0x18@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x004a0aa0
// ??4MEVideoListEntry@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x0049ffe0
// ?copy_backward@std@@YAPAUMEVideoListEntry@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049fd50
// ?fill@std@@YAXPAUMEVideoListEntry@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f290
// ?copy_backward@std@@YAPAUMEVideoListUnk0x18@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049f020
// ?fill@std@@YAXPAUMEVideoListUnk0x18@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f510
// ?_Construct@std@@YAXPAUMEVideoListUnk0x18@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049ef80
// ?copy_backward@std@@YAPAUMEVideoListItem@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049db80
// ?_Destroy@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@IAEXPAUMEVideoListItem@@0@Z

// TEMPLATE: GRACHTEN 0x0049dbb0
// ?_Ucopy@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@IAEPAUMEVideoListItem@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049ddd0
// ?_Destroy@?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@IAEXPAUMEVideoListUnk0x18@@0@Z

// TEMPLATE: GRACHTEN 0x0049de00
// ?_Ucopy@?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@IAEPAUMEVideoListUnk0x18@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049e070
// ?_Destroy@?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@IAEXPAUMEVideoListUnk0x2c@@0@Z

// TEMPLATE: GRACHTEN 0x0049e0a0
// ?_Ucopy@?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@IAEPAUMEVideoListUnk0x2c@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049e2c0
// ?_Destroy@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@IAEXPAUMEVideoListEntry@@0@Z

// TEMPLATE: GRACHTEN 0x0049ea00
// ?_Ucopy@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@IAEPAUMEVideoListEntry@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0049e970
// ?_Ufill@?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@IAEXPAUMEVideoListItem@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049e9a0
// ?_Ufill@?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@IAEXPAUMEVideoListUnk0x18@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049e9d0
// ?_Ufill@?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@IAEXPAUMEVideoListUnk0x2c@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049ea40
// ?_Ufill@?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@IAEXPAUMEVideoListEntry@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0049ef40
// ?fill@std@@YAXPAUMEVideoListItem@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049efc0
// ?_Construct@std@@YAXPAUMEVideoListItem@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f600
// ?fill@std@@YAXPAUMEVideoListUnk0x2c@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0049f8b0
// ?copy_backward@std@@YAPAUMEVideoListUnk0x2c@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0049fb70
// ?_Construct@std@@YAXPAUMEVideoListUnk0x2c@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004a0280
// ?_Construct@std@@YAXPAUMEVideoListEntry@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004a0540
// ??4MEVideoListItem@@QAEAAU0@ABU0@@Z

// TEMPLATE: GRACHTEN 0x0049fd10
// ?construct@?$allocator@UMEVideoListItem@@@std@@QAEXPAUMEVideoListItem@@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0049fd30
// ?_Allocate@std@@YAPAUMEVideoListItem@@HPAU2@@Z

// TEMPLATE: GRACHTEN 0x004a0420
// ?construct@?$allocator@UMEVideoListUnk0x18@@@std@@QAEXPAUMEVideoListUnk0x18@@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004a0440
// ?_Allocate@std@@YAPAUMEVideoListUnk0x18@@HPAU2@@Z

// TEMPLATE: GRACHTEN 0x0049ce90
// ??4?$vector@UMEVideoListItem@@V?$allocator@UMEVideoListItem@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0049d150
// ??4?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0049d5a0
// ??4?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@QAEAAV01@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0049d110
// ??1?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049d560
// ??1?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049d3d0
// ?erase@?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@QAEPAUMEVideoListUnk0x18@@PAU3@@Z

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
// ?swap@std@@YAXAAUMEVideoListUnk0x18@@0@Z

// The video settings dialog.
// VTABLE: GRACHTEN 0x004eeb6c
class MEVideoDialog : public MEDialog {
public:
    // Bits of p_apis: 1 the Direct3D 7 devices (when DirectDraw 7 is there),
    // 2 and 4 two more lists, 8 the software entry, 0x10 check box 0x3f2.
    MEVideoDialog(HWND p_parent, int p_apis); // names guessed
    // FUNCTION: GRACHTEN 0x0049aec0
    // MEVideoDialog::`scalar deleting destructor'
    virtual ~MEVideoDialog();
    void VTable0x04(int p_id); // vtable+0x04
    void VTable0x0c(int p_id); // vtable+0x0c
    void VTable0x10(int p_id); // vtable+0x10, shows the text for slider 0x3f0
    void VTable0x08(int p_id); // vtable+0x08, fills the lists below the one that changed
    int Run();                 // vtable+0x14

    void FUN_0049cd90(); // applies the settings?
    void AddDirect3DEntry(); // 0x0049afc0, name guessed: the Direct3D 7 devices and their modes
    void AddOpenGLEntry();   // 0x0049b860, name guessed
    void FUN_0049be40();     // not decompiled yet: bit 4 of the constructor
    void AddSoftwareEntry(); // 0x0049c380, name guessed

    // Puts the names of a list in combo box p_id. name guessed
    template <class T>
    void FillNames(int p_id, const std::vector<T>& p_list)
    {
        std::vector<const char*> names; // name guessed
        for (const T* it = p_list.begin(); it != p_list.end(); it++) { // name guessed
            names.push_back(it->m_unk0x00);
        }
        FillComboBox(p_id, names);
    }

    // The decorated names, because the two copies share one name.
    // TEMPLATE: GRACHTEN 0x0049ed30
    // ?FillNames@MEVideoDialog@@QAEXHABV?$vector@UMEVideoListUnk0x2c@@V?$allocator@UMEVideoListUnk0x2c@@@std@@@std@@@Z

    // TEMPLATE: GRACHTEN 0x0049edd0
    // ?FillNames@MEVideoDialog@@QAEXHABV?$vector@UMEVideoListUnk0x18@@V?$allocator@UMEVideoListUnk0x18@@@std@@@std@@@Z

    std::vector<MEVideoListEntry> m_list; // 0x14, name guessed
    MEDisplayConfig m_config;             // 0x24, name guessed: the game copies its settings in and out (CAdvancedDlg)
    int m_unk0x50;                        // 0x50, index into m_list
    int m_unk0x54;                        // 0x54, index one level down
    int m_unk0x58;                        // 0x58, index two levels down
    int m_unk0x5c;                        // 0x5c, the position of slider 0x3f0
};

class MEAudioSource;

// An entry of the audio dialog's list. name guessed
struct MEAudioDialogEntry {
    MEAudioDialogEntry() {}
    MEAudioDialogEntry(const char* p_name, undefined4 p_value) : m_unk0x00(p_name), m_unk0x04(p_value) {} // names guessed

    CString m_unk0x00;    // 0x00, the text in the combo box
    undefined4 m_unk0x04; // 0x04, what the dialog keeps when the entry is chosen; 0 is no sound
};

// The insert that push_back expands to, for the entries and for the names
// MEAudioDialog's constructor hands to FillComboBox.
// TEMPLATE: GRACHTEN 0x004a1bb0
// std::vector<MEAudioDialogEntry,std::allocator<MEAudioDialogEntry> >::insert

// The decorated name, because other element types have a std::_Construct too.
// TEMPLATE: GRACHTEN 0x004a1e50
// ?_Construct@std@@YAXPAUMEAudioDialogEntry@@ABU2@@Z

// The destructor of the entries' vector; the exe keeps it out of line even
// though MEAudioDialog's destructor inlines it. name guessed
// TEMPLATE: GRACHTEN 0x004a1b70
// ??1?$vector@UMEAudioDialogEntry@@V?$allocator@UMEAudioDialogEntry@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x004aa060
// std::vector<char const *,std::allocator<char const *> >::insert

// The audio settings dialog.
// VTABLE: GRACHTEN 0x004eeb88
class MEAudioDialog : public MEDialog {
public:
    // p_devices: bit 0 offers "no sound", bit 1 the other device. names guessed
    MEAudioDialog(int p_track, const char* p_testSound, HWND p_parent, int p_devices);
    // FUNCTION: GRACHTEN 0x004a1530
    // MEAudioDialog::`scalar deleting destructor'
    virtual ~MEAudioDialog();
    void VTable0x04(int p_id); // vtable+0x04, OK keeps the choices, Cancel drops them
    void VTable0x08(int p_id); // vtable+0x08, a new device starts the audio manager again
    void VTable0x10(int p_id); // vtable+0x10, shows a slider's value and tries it out
    int Run();                 // vtable+0x14

    std::vector<MEAudioDialogEntry> m_entries; // 0x14, name guessed: the items of combo box 0x3e9
    MEAudioConfig m_config;                    // 0x24, name guessed: the entry and sliders 0x3eb, 0x3ee, 0x3f1
    int m_unk0x34;                             // 0x34, name guessed: the CD track Run plays
    CString m_unk0x38;                         // 0x38
    CMusic m_music;                            // 0x3c, name guessed
    MEAudioSource* m_unk0x48;                  // 0x48, type guessed: deleted just before the audio manager
};

// SYNTHETIC: GRACHTEN 0x0049b550
// ??1MEVideoListEntry@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0049d810
// ??1?$vector@UMEVideoListEntry@@V?$allocator@UMEVideoListEntry@@@std@@@std@@QAE@XZ

#endif // MEDIALOG_H
