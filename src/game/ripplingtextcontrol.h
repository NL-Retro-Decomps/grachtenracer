/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef RIPPLINGTEXTCONTROL_H
#define RIPPLINGTEXTCONTROL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed870
// SIZE 0xb8
class CRipplingTextControl : public MEControl {
public:
    CRipplingTextControl();
    // FUNCTION: GRACHTEN 0x0044cf20
    // CRipplingTextControl::`scalar deleting destructor'
    virtual ~CRipplingTextControl();
    void Update();        // vtable+0x08, ripples the children
    void Draw();          // vtable+0x0c, draws the text and its children
    float GetDrawDepth(); // vtable+0x1c, METextControl's distance
    CString GetName();    // vtable+0x24

    void SetText(const char* p_text);                    // replaces the lines and restarts the wave
    void SetLogo(const char* p_image, const char* p_alpha); // sets the logo; without p_alpha it has none
    bool IsDone();                                            // name guessed: 7 seconds have passed

    unsigned int m_startTime;                  // 0xa0, the game time 7 seconds before it was made
    std::vector<MERefPtr<MEControl> > m_lines; // 0xa4, slot 0x0c runs their slot 0x0c
    MERefPtr<MEReferencable> m_logo;           // 0xb4, a material: slot 0x0c reads its texture
};

#endif // RIPPLINGTEXTCONTROL_H
