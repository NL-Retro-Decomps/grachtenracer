/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef LEVELEDITOR_H
#define LEVELEDITOR_H

#include "module.h"

class CInGameInfoControl;

// What PickPoint's sibling PickWaterPoint fills in: two strings and the
// point under the mouse. names guessed
struct CEditorPick { // SIZE 0x24, name guessed
    CEditorPick() : m_position(0.0f, 0.0f, 0.0f), m_localPosition(0.0f, 0.0f, 0.0f), m_control(0) {}
    // FindPickup, FindItem and PickPoint zero the second vector out of line. name guessed
    explicit CEditorPick(int p_control)
    {
        m_position.m_x = 0.0f;
        m_position.m_y = 0.0f;
        m_position.m_z = 0.0f;
        m_localPosition.SetZero();
        m_control = p_control;
    }

    ~CEditorPick(); // 0x00427fb0, name guessed

    CString m_name;            // 0x00
    CString m_partName;        // 0x04
    MEVector3 m_position;      // 0x08, the point
    MEVector3 m_localPosition; // 0x14
    int m_control;             // 0x20
};

// The class hierarchy comes from RTTI. Slot 0x14 handles the editor frame.
// VTABLE: GRACHTEN 0x004ece9c
class CLevelEditor : public CModule {
public:
    CLevelEditor();
    // VC6 generates the destructor and the scalar deleting destructor.
    // FUNCTION: GRACHTEN 0x00424040
    // CLevelEditor::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00424060
    // CLevelEditor::~CLevelEditor

    void OnActivate(bool p_active);                                // vtable+0x04, pauses the game while the window is inactive
    bool CanClose();                                               // vtable+0x08, asks whether to quit
    void Open();                                                   // vtable+0x0c, builds the cameras, the pointer and the marker models
    void Close();                                                  // vtable+0x10, offers to save and lets go of everything
    int Update();                                                  // vtable+0x14, name guessed
    void LoadScenery();                                            // 0x00429040, name guessed
    void Draw();                                                   // 0x00428080, name guessed
    void DrawInfo();                                               // 0x004284b0, name guessed
    void SaveScenery();                                            // 0x00429930, name guessed
    void LoadStage();                                              // 0x00429cd0, name guessed
    void SaveStage();                                              // 0x0042a040, name guessed
    void UpdateNearestDistance();                                  // 0x0042a390, name guessed
    bool FindPoint(int* p_index);                                  // 0x0042a450, name guessed
    bool FindPickup(int* p_index);                                 // 0x0042a5a0, name guessed
    bool FindWater(int* p_index);                                  // 0x0042a730, name guessed: the index of the water area the camera's forward ray hits
    bool FindItem(MERefPtr<MEControl>* p_item);                    // 0x0042a910, name guessed: the item the camera's forward ray hits
    bool PickWaterPoint(CEditorPick* p_pick);                      // 0x0042ab20
    bool PickPoint(MEVector3* p_point, MEVector2* p_direction, bool p_useLevel); // 0x0042ad20: the point in the middle of the view
    bool PickPointXZ(MEVector2* p_point, MEVector2* p_direction, bool p_useLevel); // 0x0042af80, name guessed
    bool PickTransform(METransform* p_transform, bool p_useLevel); // 0x0042aff0, name guessed
    void PlaceBoat(const MEVector2* p_point, const MEVector2* p_direction); // 0x0042b0b0, name guessed
    bool Ask(const CString& p_question);                           // 0x0042b4b0, name guessed
    bool PickColor(MEColor* p_color);                              // 0x0042b540, name guessed
    bool BrowseFile(CString* p_path, const CString* p_filter);     // 0x0042b650, name guessed
    void Suspend(); // name guessed: before a message box
    void Resume();  // name guessed: after it

    int m_mode;                // 0x18, 0 test driving, 1 scenery, 2 stage
    int m_keyDelay;            // 0x1c, milliseconds until the keys work again
    undefined4 m_savedDetail;  // 0x20
    int m_shownDetail;         // 0x24, 2 at first
    int m_waypointIndex;       // 0x28, the selected waypoint or -1
    int m_pickupIndex;         // 0x2c, the selected pick-up or -1
    int m_startIndex;          // 0x30, the selected start point or -1
    bool m_sceneryChanged;     // 0x34
    bool m_stageChanged;       // 0x35
    undefined m_unk0x36[0x02]; // 0x36
    // The constructor builds four of them from the exe's folder.
    CString m_sceneryFolder;                   // 0x38
    CString m_sceneryFile;                     // 0x3c
    CString m_stageFolder;                     // 0x40
    CString m_stageFile;                       // 0x44
    CString m_objectFile;                      // 0x48
    CString m_splineFile;                      // 0x4c
    MERefPtr<MEControl> m_selected;            // 0x50, the selected object
    float m_nearestDistance;                   // 0x54, its distance to the nearest other object
    bool m_showsPaths;                         // 0x58
    undefined m_unk0x59[0x03];                 // 0x59
    MECameraControl* m_freeCamera;             // 0x5c, the one that flies around
    MECameraControl* m_boatCamera;             // 0x60, follows the boat while test driving
    MEControl* m_pointer;                      // 0x64
    MEControl* m_boat;                         // 0x68
    CInGameInfoControl* m_info;                // 0x6c, the in-game display
    MERefPtr<MEReferencable> m_waypointModel;  // 0x70
    MERefPtr<MEReferencable> m_startModels[6]; // 0x74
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
