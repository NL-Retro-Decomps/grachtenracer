/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MELIGHT_H
#define MELIGHT_H

#include "decomp.h"
#include "engine/mecontrol.h"

class MEWorld;
struct MEFace;

// A light in the world. It adds itself to the current world when it is made
// and removes itself again when it is destroyed. The class names come from the
// RTTI; the members are not known yet.
// VTABLE: GRACHTEN 0x004ef78c
// SIZE 0x14
class MELight {
public:
    MELight(MEColor p_color, float p_intensity, MEControl* p_control);

    // FUNCTION: GRACHTEN 0x004a8a60
    // MELight::`scalar deleting destructor'
    virtual ~MELight();

    virtual void Update() {}                          // vtable+0x04
    virtual void LightFace(MEFace* p_face, undefined4) = 0; // vtable+0x08, adds the light to the face's vertex colours

    void Attach(); // name guessed: adds the light to the current world if it is in none
    void Detach(); // name guessed

    MEControl* m_control; // 0x04, name guessed: the light control that owns it
    // The light save functions (0x00483840, 0x004839d0) read the intensity
    // through the FPU, as an inline getter gives. name guessed
    float GetIntensity() { return m_intensity; }
    // The DIRL reader (0x00483720) stores it through the FPU too. name guessed
    void SetIntensity(float p_intensity) { m_intensity = p_intensity; }

    MEColor m_color;   // 0x08, name guessed
    float m_intensity; // 0x0c, name guessed: MELightControl::Draw scales the sprite colour by it
    MEWorld* m_world;  // 0x10, name guessed
};

// The three lights have no destructor of their own. Their deleting destructors
// are the same code, and the linker kept one copy.
// VTABLE: GRACHTEN 0x004ee7a4
class MEDirectionalLight : public MELight {
public:
    MEDirectionalLight(MEColor p_color, float p_intensity, MEControl* p_control);
    // FUNCTION: GRACHTEN 0x00483ab0
    // MEDirectionalLight::`scalar deleting destructor'

    // Only a jump to ~MELight, padded with nops to 16 bytes.
    // FUNCTION: GRACHTEN 0x00483ad0
    // MEDirectionalLight::~MEDirectionalLight

    void LightFace(MEFace* p_face, undefined4 p_b); // vtable+0x08
};

// VTABLE: GRACHTEN 0x004ee7b4
class MEPointLight : public MELight {
public:
    MEPointLight(MEColor p_color, float p_intensity, MEControl* p_control);

    void LightFace(MEFace* p_face, undefined4 p_b); // vtable+0x08

    float m_range; // 0x14
};

// VTABLE: GRACHTEN 0x004ee7c4
class MEAmbientLight : public MELight {
public:
    MEAmbientLight(MEColor p_color, float p_intensity, MEControl* p_control);

    void LightFace(MEFace* p_face, undefined4 p_b); // vtable+0x08
};

// Here and not in mecontrol.h: it needs MEAmbientLight.
inline MEAmbientLightControl::MEAmbientLightControl(MEColor p_color, float p_intensity, const char* p_texture)
    : MELightControl(p_color, p_intensity, p_texture)
{
    m_light = new MEAmbientLight(p_color, p_intensity, this);
    AddOwnLight(m_light);
}

#endif // MELIGHT_H
