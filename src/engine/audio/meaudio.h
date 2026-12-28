/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEAUDIO_H
#define MEAUDIO_H

#pragma warning(disable : 4786) // STL names longer than 255 characters in debug info

#include <afx.h>
#include <istream> // VC6 initializes std::ctype<unsigned short>::id in the audio modules.
#include <vector>

#include "decomp.h"
#include "engine/meobject.h"
#include "engine/mevector3.h"

class MEListener;
class MEAudioSource;
class ME3DAudioSource;
class MEStereoAudioSource;

// Per-sound settings read from the audio configuration file.
struct MEAudioSetting {
    MEAudioSetting() : m_distanceScale(1.0f), m_dopplerScale(1.0f) {}

    void* Delete(int p_flags); // 0x0041c420

    CString m_name;  // 0x00
    float m_distanceScale; // 0x04
    float m_dopplerScale;  // 0x08
};

// SYNTHETIC: GRACHTEN 0x00473b30
// MEAudioSetting::~MEAudioSetting

// VTABLE: GRACHTEN 0x004ee454
// SIZE 0x38
class MEAudioManager {
public:
    MEAudioManager(const char* p_configFile);
    virtual ~MEAudioManager(); // vtable+0x00
    virtual CString GetName() = 0; // vtable+0x04
    virtual MEListener* GetListener() = 0; // vtable+0x08
    virtual void SetVolume(float p_volume) = 0; // vtable+0x0c
    virtual float GetVolume() = 0; // vtable+0x10
    virtual void SetNumFallbackSources(DWORD p_count) = 0; // vtable+0x14
    virtual void Update(); // vtable+0x18
    virtual void Clear() = 0; // vtable+0x1c
    virtual void Flush() = 0; // vtable+0x20
    virtual ME3DAudioSource* Create3DSource(const char* p_name, MEObject* p_object) = 0; // vtable+0x24
    virtual ME3DAudioSource* Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object) = 0; // vtable+0x28
    virtual MEStereoAudioSource* CreateStereoSource(const char* p_name, MEObject* p_object, bool p_streamed) = 0; // vtable+0x2c
    virtual MEStereoAudioSource* CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object) = 0; // vtable+0x30

    void DeleteSources();

    void SetMute(bool p_mute);
    ME3DAudioSource* Get3DSource(const char* p_name, MEObject* p_object);
    MEStereoAudioSource* GetStereoSource(const char* p_name, MEObject* p_object, bool p_streamed);

    bool m_ready;                             // 0x04, false when the device failed to start
    std::vector<MEAudioSource*> m_sources;    // 0x08
    std::vector<MEAudioSetting> m_settings;   // 0x18
    MEListener* m_listener;                   // 0x28
    bool m_muted;                             // 0x2c
    float m_volumeBeforeMute;                 // 0x30
    int m_updateTimer;                        // 0x34, milliseconds
};

// MEAudioManager's constructor adds the settings with push_back.
// TEMPLATE: GRACHTEN 0x00474810
// std::vector<MEAudioSetting,std::allocator<MEAudioSetting> >::insert

// TEMPLATE: GRACHTEN 0x00474b20
// ?_Construct@std@@YAXPAUMEAudioSetting@@ABU2@@Z

// SYNTHETIC: GRACHTEN 0x00473b10
// MEAudioManager::`scalar deleting destructor'

// GLOBAL: GRACHTEN 0x0050f2e0
// ??_R0?AVMEAudioSource@@@8

// VTABLE: GRACHTEN 0x004ee48c
// SIZE 0x10
class MEAudioSource {
public:
    MEAudioSource(const char* p_name, MEObject* p_object);
    MEAudioSource(MEAudioSource* p_source, MEObject* p_object);
    // SYNTHETIC: GRACHTEN 0x00474360
    // MEAudioSource::`scalar deleting destructor'
    virtual ~MEAudioSource(); // vtable+0x00
    virtual bool SetName(const char* p_name); // vtable+0x04

    // FUNCTION: GRACHTEN 0x004822a0
    virtual CString GetName() { return m_name; } // vtable+0x08

    virtual void SetPriority(float p_priority) = 0; // vtable+0x0c
    virtual void SetVolume(float p_volume) = 0; // vtable+0x10, 0 to 1
    virtual void SetPitch(float p_pitch) = 0; // vtable+0x14, engine and turbo pitch
    virtual float GetPitch() = 0; // vtable+0x18
    virtual void Play(bool p_loop) = 0; // vtable+0x1c
    virtual bool IsPlaying() = 0; // vtable+0x20
    virtual void Stop() = 0; // vtable+0x24
    virtual void SetPlayTime(float p_seconds) = 0; // vtable+0x28
    virtual void Rewind(); // vtable+0x2c
    virtual void Update() = 0; // vtable+0x30

    void Release(bool p_keepObject);

    MEObject* m_object; // 0x04
    CString m_name;     // 0x08
    bool m_released;    // 0x0c, the manager deletes the source once it stops playing
};

// GLOBAL: GRACHTEN 0x0050f320
// ??_R0?AVMEStereoAudioSource@@@8

// VTABLE: GRACHTEN 0x004eec80
// SIZE 0x10
class MEStereoAudioSource : public MEAudioSource {
public:
    MEStereoAudioSource(const char* p_name, MEObject* p_object) : MEAudioSource(p_name, p_object) {}
    MEStereoAudioSource(MEAudioSource* p_source, MEObject* p_object) : MEAudioSource(p_source, p_object) {}

    ~MEStereoAudioSource() {}

    void Update() {} // vtable+0x30
    virtual void SetPan(float p_left, float p_right) = 0; // vtable+0x34, both 0 to 1
};

// SYNTHETIC: GRACHTEN 0x004a3760
// MEStereoAudioSource::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x004a3780
// MEStereoAudioSource::~MEStereoAudioSource

// GLOBAL: GRACHTEN 0x0050f300
// ??_R0?AVME3DAudioSource@@@8

// VTABLE: GRACHTEN 0x004eecbc
// SIZE 0x10
class ME3DAudioSource : public MEAudioSource {
public:
    ME3DAudioSource(const char* p_name, MEObject* p_object) : MEAudioSource(p_name, p_object) {}
    ME3DAudioSource(MEAudioSource* p_source, MEObject* p_object) : MEAudioSource(p_source, p_object) {}

    ~ME3DAudioSource() {}

    void Update(); // vtable+0x30
    virtual void SetPosition(float p_x, float p_y, float p_z) = 0; // vtable+0x34
    virtual void GetPosition(MEVector3& p_position) = 0; // vtable+0x38
    virtual void SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ) = 0; // vtable+0x3c
    virtual void SetVelocity(float p_x, float p_y, float p_z) = 0; // vtable+0x40
    virtual void SetDopplerScale(float p_scale) = 0; // vtable+0x44
    virtual void SetMinMaxDistance(float p_min, float p_max, bool p_audible) = 0; // vtable+0x48, p_audible: still heard beyond p_max
    virtual void SetDistanceScale(float p_scale) = 0; // vtable+0x4c
};

// SYNTHETIC: GRACHTEN 0x004a37d0
// ME3DAudioSource::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x004a37f0
// ME3DAudioSource::~ME3DAudioSource

// VTABLE: GRACHTEN 0x004eed10
// SIZE 0x04
class MEListener {
public:
    virtual ~MEListener() {} // vtable+0x00
    virtual void SetPosition(float p_x, float p_y, float p_z) = 0; // vtable+0x04
    virtual void SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ) = 0; // vtable+0x08
    virtual void SetVelocity(float p_x, float p_y, float p_z) = 0; // vtable+0x0c

    void SetVelocity(const MEVector3& p_velocity);         // 0x0042c9c0
    void UpdateFromTransform(const METransform& p_transform); // 0x00474780, position and the z and y axes
};

// The out-of-line copy of the inline destructor, kept because the vtable
// refers to it.
// SYNTHETIC: GRACHTEN 0x004a4830
// MEListener::~MEListener

// SYNTHETIC: GRACHTEN 0x004a3870
// MEListener::`scalar deleting destructor'

// The std::vector<MEAudioSource*> helpers that push_back expands to.

// TEMPLATE: GRACHTEN 0x00477c60
// std::vector<MEAudioSource *,std::allocator<MEAudioSource *> >::_Ucopy

// TEMPLATE: GRACHTEN 0x00477c90
// std::vector<MEAudioSource *,std::allocator<MEAudioSource *> >::_Ufill

// TEMPLATE: GRACHTEN 0x0040ca20
// std::vector<MEAudioSource *,std::allocator<MEAudioSource *> >::_Destroy

// The decorated name, because other element types have a std::_Construct too.
// TEMPLATE: GRACHTEN 0x0044b920
// ?_Construct@std@@YAXPAPAVMEAudioSource@@ABQAV2@@Z

extern MEAudioManager* g_audioManager;

void MEDeleteAudioManager();

// TEMPLATE: GRACHTEN 0x0049ce50
// ??1?$vector@UMEAudioSetting@@V?$allocator@UMEAudioSetting@@@std@@@std@@QAE@XZ

#endif // MEAUDIO_H
