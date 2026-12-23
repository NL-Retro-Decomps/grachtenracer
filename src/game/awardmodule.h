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
    void Close();               // vtable+0x10, releases the world and hands its item source to g_objectList
    int Update();               // vtable+0x14, draws a frame of the award scene
    CString GetName();          // vtable+0x18
    undefined4 GetHelpTextId(); // vtable+0x1c

    void ShowResults();         // name guessed: the result of the race and a line under it
    void UpdateState();         // 0x0042e8e0, name guessed: runs the scene's state; Update runs it each frame
    void SetState(int p_state); // name guessed

    MERefPtr<MEReferencable> m_unk0x18;  // 0x18
    MERefPtr<MEReferencable> m_unk0x1c;  // 0x1c
    float m_unk0x20;                     // 0x20, 150.0 at the start
    float m_unk0x24;                     // 0x24, a quarter turn at the start
    int m_choice;                        // 0x28
    METransform m_unk0x2c;               // 0x2c
    int m_state;                         // 0x5c
    undefined4 m_unk0x60;                // 0x60
    CItemSource* m_unk0x64;              // 0x64, becomes g_objectList's item source
    MESplineNavigator* m_unk0x68;        // 0x68, name guessed: moves the camera
    MERefPtr<MEReferencable> m_unk0x6c;  // 0x6c
    bool m_unk0x70;                      // 0x70
    MERefPtr<CTextBoxControl> m_unk0x74; // 0x74, name guessed: the result box
    MERefPtr<CTextBoxControl> m_unk0x78; // 0x78, name guessed: the line under it
};

#endif // AWARDMODULE_H
