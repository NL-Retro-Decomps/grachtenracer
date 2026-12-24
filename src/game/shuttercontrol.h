#ifndef SHUTTERCONTROL_H
#define SHUTTERCONTROL_H

#include "engine/audio/meaudio.h"
#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed954
class CShutterControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x0044f120
    // CShutterControl::`scalar deleting destructor'
    CShutterControl(); // 0x0044ea60
    virtual ~CShutterControl();
    void Update();        // vtable+0x08, moves the shutter
    void Draw();          // vtable+0x0c, draws it and the controls on it
    float GetDrawDepth(); // vtable+0x1c
    CString GetName();    // vtable+0x24
    void FUN_0044f290();  // 0x0044f290, name guessed: stops and closes
    void FUN_0044f2b0();  // 0x0044f2b0, name guessed: sets mode 2
    void SetText(const CString& p_text); // name guessed: passes it on to the text control at 0xc0
    void FUN_0044f330(bool p_unk); // 0x0044f330, name guessed
    void FUN_0044f360(bool p_unk); // 0x0044f360, name guessed: sets the two captions; the first one is the secret level text

    int m_mode;                     // 0xa0, name guessed: 0 closing, 1 closed, 2 opening, 3 open
    float m_unk0xa4;                // 0xa4, name guessed: seconds per unit of height
    bool m_unk0xa8;                 // 0xa8, name guessed: draws the second sprite
    undefined m_unk0xa9[0x03];      // 0xa9
    float m_unk0xac;                // 0xac, name guessed: 0 to 1, moves the second sprite across
    std::vector<MERefPtr<MEControl> > m_unk0xb4; // 0xb0, name guessed: the text controls on the panel
    MERefPtr<MEControl> m_unk0xc0;      // 0xc0, name guessed: a text control
    MERefPtr<MEReferencable> m_unk0xc4; // 0xc4
    MERefPtr<MEReferencable> m_unk0xc8; // 0xc8
    MEAudioSource* m_unk0xcc;           // 0xcc, name guessed; released by the destructor
    MEAudioSource* m_unk0xd0;           // 0xd0, name guessed; released by the destructor
};

#endif // SHUTTERCONTROL_H
