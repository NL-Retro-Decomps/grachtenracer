/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    void Raise();         // 0x0044f290, the panel slides up, off the screen
    void Lower();         // 0x0044f2b0, the panel comes down over the screen
    void SetText(const CString& p_text); // name guessed: passes it on to the text control at 0xc0
    void ShowTexts(bool p_show);       // 0x0044f330
    void ShowSecretLevel(bool p_show); // 0x0044f360, sets the two captions; the first one is the secret level text

    int m_mode;                                // 0xa0, name guessed: 0 going up, 1 up (off the screen), 2 coming down, 3 down
    float m_slideTime;                         // 0xa4, seconds per unit of height
    bool m_showsBoat;                          // 0xa8, draws the boat of the loading bar
    undefined m_unk0xa9[0x03];                 // 0xa9
    float m_progress;                          // 0xac, 0 to 1, how far the boat is across
    std::vector<MERefPtr<MEControl> > m_texts; // 0xb0, the text controls on the panel
    MERefPtr<MEControl> m_caption;             // 0xc0, a text control
    MERefPtr<MEReferencable> m_panel;          // 0xc4
    MERefPtr<MEReferencable> m_boat;           // 0xc8
    MEAudioSource* m_upSound;                  // 0xcc; released by the destructor
    MEAudioSource* m_downSound;                // 0xd0; released by the destructor
};

#endif // SHUTTERCONTROL_H
