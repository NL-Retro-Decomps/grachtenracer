/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef AWARDMODULE_H
#define AWARDMODULE_H

#include "engine/mecontrol.h"
#include "engine/metransform.h"
#include "module.h"
#include "objectlist.h"
#include "textboxcontrol.h"

class MESplineNavigator;

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed0e0
class CAwardModule : public CModule {
public:
    CAwardModule();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0042dcb0
    // CAwardModule::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0042dcd0
    // CAwardModule::~CAwardModule

    void Open();                // vtable+0x0c, builds the award scene
    void Close();               // vtable+0x10, releases the world and hands its scenery to g_objectList
    int Update();               // vtable+0x14, draws a frame of the award scene
    CString GetName();          // vtable+0x18
    undefined4 GetHelpTextId(); // vtable+0x1c

    void ShowResults();         // name guessed: the result of the race and a line under it
    void UpdateState();         // 0x0042e8e0, name guessed: runs the scene's state; Update runs it each frame
    void SetState(int p_state); // name guessed

    MERefPtr<MEReferencable> m_shutter;     // 0x18
    MERefPtr<MEReferencable> m_camera;      // 0x1c
    float m_farPlane;                       // 0x20, 150.0 at the start
    float m_fieldOfView;                    // 0x24, a quarter turn at the start
    int m_choice;                           // 0x28
    METransform m_cameraMatrix;             // 0x2c
    int m_state;                            // 0x5c
    undefined4 m_unk0x60;                   // 0x60
    CScenery* m_savedScenery;               // 0x64, becomes g_objectList's scenery
    MESplineNavigator* m_cameraNavigator;   // 0x68, moves the camera
    MERefPtr<MEReferencable> m_help;        // 0x6c
    bool m_keyHeld;                         // 0x70
    MERefPtr<CTextBoxControl> m_resultsBox; // 0x74, the result box
    MERefPtr<CTextBoxControl> m_messageBox; // 0x78, the line under it
};

#endif // AWARDMODULE_H
