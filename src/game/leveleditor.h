#ifndef LEVELEDITOR_H
#define LEVELEDITOR_H

#include "module.h"

class CInGameInfoControl;

// What FUN_0042ad20's sibling FUN_0042ab20 fills in: two strings and the
// point under the mouse. names guessed
struct CEditorPick { // SIZE 0x24, name guessed
    CEditorPick() : m_unk0x08(0.0f, 0.0f, 0.0f), m_unk0x14(0.0f, 0.0f, 0.0f), m_unk0x20(0) {}
    // FindPickup, FindItem and FUN_0042ad20 zero the second vector out of line. name guessed
    explicit CEditorPick(int p_unk)
    {
        m_unk0x08.m_x = 0.0f;
        m_unk0x08.m_y = 0.0f;
        m_unk0x08.m_z = 0.0f;
        m_unk0x14.SetZero();
        m_unk0x20 = p_unk;
    }

    ~CEditorPick(); // 0x00427fb0, name guessed

    CString m_unk0x00;   // 0x00
    CString m_unk0x04;   // 0x04
    MEVector3 m_unk0x08; // 0x08, name guessed: the point
    MEVector3 m_unk0x14; // 0x14
    int m_unk0x20;       // 0x20
};

// The class chain comes from the RTTI. Only some of the virtual functions
// are declared so far, so the vtable compares low; the annotation is what
// the constructor's vtable store needs to pair.
// VTABLE: GRACHTEN 0x004ece9c
class CLevelEditor : public CModule {
public:
    CLevelEditor();
    // The destructor is the compiler's. It reaches 98.6%: the original passes
    // MERefPtr::Clear (0x0041b700) to the array cleanup, because its linker
    // folded the identical ~MERefPtr into it. Ours keeps both.
    // FUNCTION: GRACHTEN 0x00424040
    // CLevelEditor::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00424060
    // CLevelEditor::~CLevelEditor

    bool VTable0x08(); // vtable+0x08, asks whether to quit
    void VTable0x0c(); // vtable+0x0c, builds the cameras, the pointer and the marker models
    void VTable0x10(); // vtable+0x10, offers to save and lets go of everything
    int UpdateMusic(); // vtable+0x14, name guessed
    void LoadScenery(); // 0x00429040, name guessed
    void Draw();        // 0x00428080, name guessed
    void DrawInfo();    // 0x004284b0, name guessed
    void SaveScenery(); // 0x00429930, name guessed
    void LoadStage();   // 0x00429cd0, name guessed
    void SaveStage();   // 0x0042a040, name guessed
    void UpdateNearestDistance(); // 0x0042a390, name guessed
    bool FindPoint(int* p_index); // 0x0042a450, name guessed
    bool FindPickup(int* p_index); // 0x0042a5a0, name guessed
    bool FindWater(int* p_index); // 0x0042a730, name guessed: the index of the water area the camera's forward ray hits
    bool FindItem(MERefPtr<MEControl>* p_item); // 0x0042a910, name guessed: the item the camera's forward ray hits
    bool FUN_0042ab20(CEditorPick* p_pick); // 0x0042ab20, name guessed
    bool FUN_0042ad20(MEVector3* p_point, MEVector2* p_unk, bool p_unk2); // 0x0042ad20, name guessed; picks a point under the mouse?
    bool PickPointXZ(MEVector2* p_point, MEVector2* p_unk, bool p_unk2); // 0x0042af80, name guessed
    bool PickTransform(METransform* p_transform, bool p_unk);             // 0x0042aff0, name guessed
    void PlaceBoat(const MEVector2* p_point, const MEVector2* p_direction); // 0x0042b0b0, name guessed
    bool Ask(const CString& p_question); // 0x0042b4b0, name guessed
    bool PickColor(MEColor* p_color); // 0x0042b540, name guessed
    bool BrowseFile(CString* p_path, const CString* p_filter); // 0x0042b650, name guessed
    void Suspend(); // name guessed: before a message box
    void Resume();  // name guessed: after it

    int m_unk0x18;             // 0x18, 2 at first
    int m_unk0x1c;             // 0x1c, 250 after a message box
    undefined4 m_unk0x20;      // 0x20
    int m_unk0x24;             // 0x24, 2 at first
    int m_unk0x28;             // 0x28, -1 at first
    int m_unk0x2c;             // 0x2c, -1 at first
    int m_unk0x30;             // 0x30, -1 at first
    bool m_unk0x34;            // 0x34
    bool m_unk0x35;            // 0x35
    undefined m_unk0x36[0x02]; // 0x36
    // The constructor builds four of them from the exe's folder.
    CString m_unk0x38;                       // 0x38
    CString m_unk0x3c;                       // 0x3c
    CString m_unk0x40;                       // 0x40
    CString m_unk0x44;                       // 0x44
    CString m_unk0x48;                       // 0x48
    CString m_unk0x4c;                       // 0x4c
    MERefPtr<MEControl> m_unk0x50;           // 0x50, name guessed: the selected object
    float m_unk0x54;                         // 0x54, name guessed: its distance to the nearest other object
    bool m_unk0x58;                          // 0x58
    undefined m_unk0x59[0x03];               // 0x59
    MECameraControl* m_unk0x5c;              // 0x5c, name guessed: a camera
    MECameraControl* m_unk0x60;              // 0x60, name guessed: a second camera
    MEControl* m_unk0x64;                    // 0x64
    MEControl* m_unk0x68;                    // 0x68
    CInGameInfoControl* m_unk0x6c;           // 0x6c, name guessed: shows what the camera at 0x5c follows
    MERefPtr<MEReferencable> m_unk0x70;      // 0x70
    MERefPtr<MEReferencable> m_unk0x74[6];   // 0x74
};

const char* GetEditorTitle(); // 0x0042b8d0, name guessed

// The level editor uses these string operations for the sky texture.
// TEMPLATE: GRACHTEN 0x0042b9f0
// ?substr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBE?AV12@II@Z

// TEMPLATE: GRACHTEN 0x0042bf50
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// Remove a pickup from the stage. Element type inferred from m_pickups.
// TEMPLATE: GRACHTEN 0x0042be80
// ?erase@?$vector@V?$MERefPtr@VMEControl@@@@V?$allocator@V?$MERefPtr@VMEControl@@@@@std@@@std@@QAEPAV?$MERefPtr@VMEControl@@@@PAV3@@Z

// The editor constructs a reference to the newly placed pickup. Name guessed.
// TEMPLATE: GRACHTEN 0x0042bf30
// ??0?$MERefPtr@VMEControl@@@@QAE@PAVMEControl@@@Z

// Shift+F rotates the last waypoint to the front.
// TEMPLATE: GRACHTEN 0x0042c6a0
// ?_Rotate@std@@YAXPAPAVCWaterArea@@00PAH0@Z

#endif // LEVELEDITOR_H
