/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MENULLAUDIO_H
#define MENULLAUDIO_H

#include "engine/audio/meaudio.h"

// The silent audio implementation, used when no sound device is available.

// VTABLE: GRACHTEN 0x004eebdc
// SIZE 0x04
class MENullListener : public MEListener {
public:
    ~MENullListener() {}
    // The linker keeps one copy of this empty function for this slot, the
    // slot at 0x0c and MENull3DAudioSource::SetVelocity.
    // FUNCTION: GRACHTEN 0x004a3890
    void SetPosition(float p_x, float p_y, float p_z) {} // vtable+0x04
    void SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ) {} // vtable+0x08
    void SetVelocity(float p_x, float p_y, float p_z) {} // vtable+0x0c
};

// SYNTHETIC: GRACHTEN 0x004a3840
// MENullListener::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x004a3860
// MENullListener::~MENullListener

// GLOBAL: GRACHTEN 0x005114b8
// ??_R0?AVMENull3DAudioSource@@@8

// VTABLE: GRACHTEN 0x004eebf0
// SIZE 0x1c
class MENull3DAudioSource : public ME3DAudioSource {
public:
    MENull3DAudioSource(const char* p_name, MEObject* p_object)
        : ME3DAudioSource(p_name, p_object), m_position(0.0f, 0.0f, 0.0f)
    {
    }
    MENull3DAudioSource(MEAudioSource* p_source, MEObject* p_object)
        : ME3DAudioSource(p_source, p_object), m_position(0.0f, 0.0f, 0.0f)
    {
    }

    void SetPriority(float) {} // vtable+0x0c
    void SetVolume(float) {} // vtable+0x10
    void SetPitch(float) {} // vtable+0x14

    // FUNCTION: GRACHTEN 0x004a3560
    float GetPitch() { return -1.0f; } // vtable+0x18

    void Play(bool p_loop) {} // vtable+0x1c

    // FUNCTION: GRACHTEN 0x004a3680
    bool IsPlaying() { return false; } // vtable+0x20

    void Stop() {} // vtable+0x24
    void SetPlayTime(float) {} // vtable+0x28

    // FUNCTION: GRACHTEN 0x004a3800
    void SetPosition(float p_x, float p_y, float p_z) // vtable+0x34
    {
        m_position.m_x = p_x;
        m_position.m_y = p_y;
        m_position.m_z = p_z;
    }

    // FUNCTION: GRACHTEN 0x004a3820
    void GetPosition(MEVector3& p_position) // vtable+0x38
    {
        p_position.m_x = m_position.m_x;
        p_position.m_y = m_position.m_y;
        p_position.m_z = m_position.m_z;
    }

    void SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ) {} // vtable+0x3c
    void SetVelocity(float p_x, float p_y, float p_z) {} // vtable+0x40
    void SetDopplerScale(float p_scale) {} // vtable+0x44

    // FUNCTION: GRACHTEN 0x004a3570
    void SetMinMaxDistance(float p_min, float p_max, bool p_audible) {} // vtable+0x48

    void SetDistanceScale(float p_scale) {} // vtable+0x4c

    MEVector3 m_position; // 0x10
};

// SYNTHETIC: GRACHTEN 0x004a37a0
// MENull3DAudioSource::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x004a37c0
// MENull3DAudioSource::~MENull3DAudioSource

// GLOBAL: GRACHTEN 0x005114e0
// ??_R0?AVMENullStereoAudioSource@@@8

// VTABLE: GRACHTEN 0x004eec44
// SIZE 0x10
class MENullStereoAudioSource : public MEStereoAudioSource {
public:
    MENullStereoAudioSource(const char* p_name, MEObject* p_object) : MEStereoAudioSource(p_name, p_object) {}
    MENullStereoAudioSource(MEAudioSource* p_source, MEObject* p_object) : MEStereoAudioSource(p_source, p_object) {}

    void SetPriority(float) {} // vtable+0x0c
    void SetVolume(float) {} // vtable+0x10
    void SetPitch(float) {} // vtable+0x14
    float GetPitch() { return -1.0f; } // vtable+0x18
    void Play(bool p_loop) {} // vtable+0x1c
    bool IsPlaying() { return false; } // vtable+0x20
    void Stop() {} // vtable+0x24
    void SetPlayTime(float) {} // vtable+0x28

    // FUNCTION: GRACHTEN 0x004a3790
    void SetPan(float, float) {} // vtable+0x34
};

// SYNTHETIC: GRACHTEN 0x004a3730
// MENullStereoAudioSource::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x004a3750
// MENullStereoAudioSource::~MENullStereoAudioSource

// VTABLE: GRACHTEN 0x004eeba4
// SIZE 0x3c
class MENullAudioManager : public MEAudioManager {
public:
    MENullAudioManager(HWND p_hwnd, const char* p_configFile);
    ~MENullAudioManager();

    CString GetName(); // vtable+0x04
    MEListener* GetListener(); // vtable+0x08
    void SetVolume(float p_volume); // vtable+0x0c
    float GetVolume(); // vtable+0x10
    void SetNumFallbackSources(DWORD p_count) {} // vtable+0x14
    // The linker keeps one copy of this empty function for many classes.
    // FUNCTION: GRACHTEN 0x004b58e0
    void Clear() {} // vtable+0x1c
    void Flush() {} // vtable+0x20
    ME3DAudioSource* Create3DSource(const char* p_name, MEObject* p_object); // vtable+0x24
    ME3DAudioSource* Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object); // vtable+0x28
    MEStereoAudioSource* CreateStereoSource(const char* p_name, MEObject* p_object, bool p_streamed); // vtable+0x2c
    MEStereoAudioSource* CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object); // vtable+0x30

    float m_volume; // 0x38
};

// SYNTHETIC: GRACHTEN 0x004a3440
// MENullAudioManager::`scalar deleting destructor'

#endif // MENULLAUDIO_H
