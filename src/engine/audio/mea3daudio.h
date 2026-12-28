/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEA3DAUDIO_H
#define MEA3DAUDIO_H

#include "engine/audio/meaudio.h"

#include <objbase.h> // IUnknown; after afx.h, which MFC wants first

// The audio implementation on Aureal A3D.

// The COM interfaces of the A3D 3.0 SDK (ia3dapi.h). The interface IDs, the
// slots and the arguments of the calls agree with that header, so the names
// are the real ones. Slots the game does not call are declared without their
// parameters.
struct IA3dSource2;

// What the device reports about the sound hardware: A3DCAPS_HARDWARE.
struct MEA3DHardwareCaps { // SIZE 0x24
    DWORD m_size;          // 0x00
    DWORD m_flags;         // 0x04
    DWORD m_reserved[2];   // 0x08
    DWORD m_outputChannels; // 0x10
    DWORD m_minSampleRate; // 0x14
    DWORD m_maxSampleRate; // 0x18
    DWORD m_max2DBuffers;  // 0x1c
    DWORD m_max3DBuffers;  // 0x20, zero when there is no hardware
};

struct IA3d5 : public IUnknown {
    virtual HRESULT __stdcall SetOutputMode() = 0; // vtable+0x0c
    virtual HRESULT __stdcall GetOutputMode() = 0; // vtable+0x10
    virtual HRESULT __stdcall SetResourceManagerMode() = 0; // vtable+0x14
    virtual HRESULT __stdcall GetResourceManagerMode() = 0; // vtable+0x18
    virtual HRESULT __stdcall SetHFAbsorbFactor() = 0; // vtable+0x1c
    virtual HRESULT __stdcall GetHFAbsorbFactor() = 0; // vtable+0x20
    virtual HRESULT __stdcall RegisterVersion() = 0; // vtable+0x24
    virtual HRESULT __stdcall GetSoftwareCaps() = 0; // vtable+0x28
    virtual HRESULT __stdcall GetHardwareCaps(MEA3DHardwareCaps* p_caps) = 0; // vtable+0x2c, reads the hardware caps
    virtual HRESULT __stdcall Clear() = 0; // vtable+0x30
    virtual HRESULT __stdcall Flush() = 0; // vtable+0x34
    virtual HRESULT __stdcall Compat() = 0; // vtable+0x38
    virtual HRESULT __stdcall Init(GUID* p_driver, DWORD p_features, DWORD p_quality) = 0; // vtable+0x3c, starts the device
    virtual HRESULT __stdcall IsFeatureAvailable() = 0; // vtable+0x40
    virtual HRESULT __stdcall NewSource(DWORD p_flags, IA3dSource2** p_source) = 0; // vtable+0x44, makes a source
    virtual HRESULT __stdcall DuplicateSource(IA3dSource2* p_source, IA3dSource2** p_copy) = 0; // vtable+0x48, copies a source
    virtual HRESULT __stdcall SetCooperativeLevel() = 0; // vtable+0x4c
    virtual HRESULT __stdcall GetCooperativeLevel() = 0; // vtable+0x50
    virtual HRESULT __stdcall SetMaxReflectionDelayTime() = 0; // vtable+0x54
    virtual HRESULT __stdcall GetMaxReflectionDelayTime() = 0; // vtable+0x58
    virtual HRESULT __stdcall SetCoordinateSystem(DWORD p_system) = 0; // vtable+0x5c, 1 is left-handed
    virtual HRESULT __stdcall GetCoordinateSystem() = 0; // vtable+0x60
    virtual HRESULT __stdcall SetOutputGain(float p_volume) = 0; // vtable+0x64, sets the volume
    virtual HRESULT __stdcall GetOutputGain(float* p_out) = 0; // vtable+0x68, reads the volume
    virtual HRESULT __stdcall SetNumFallbackSources(DWORD p_count) = 0; // vtable+0x6c
    virtual HRESULT __stdcall GetNumFallbackSources() = 0; // vtable+0x70
    virtual HRESULT __stdcall SetRMPriorityBias() = 0; // vtable+0x74
    virtual HRESULT __stdcall GetRMPriorityBias() = 0; // vtable+0x78
    virtual HRESULT __stdcall DisableViewer() = 0; // vtable+0x7c
    virtual HRESULT __stdcall SetUnitsPerMeter() = 0; // vtable+0x80
    virtual HRESULT __stdcall GetUnitsPerMeter() = 0; // vtable+0x84
    virtual HRESULT __stdcall SetDopplerScale() = 0; // vtable+0x88
    virtual HRESULT __stdcall GetDopplerScale() = 0; // vtable+0x8c
    virtual HRESULT __stdcall SetDistanceModelScale() = 0; // vtable+0x90
    virtual HRESULT __stdcall GetDistanceModelScale() = 0; // vtable+0x94
    virtual HRESULT __stdcall SetEq() = 0; // vtable+0x98
    virtual HRESULT __stdcall GetEq() = 0; // vtable+0x9c
    virtual HRESULT __stdcall Shutdown() = 0; // vtable+0xa0, the manager's destructor calls it before letting go
    virtual HRESULT __stdcall RegisterApp() = 0; // vtable+0xa4
    virtual HRESULT __stdcall InitEx(GUID* p_driver, DWORD p_features, DWORD p_quality, HWND p_hwnd, DWORD p_level) = 0; // vtable+0xa8, starts the device for the window
    virtual HRESULT __stdcall NewReverb() = 0; // vtable+0xac
    virtual HRESULT __stdcall BindReverb() = 0; // vtable+0xb0
    virtual HRESULT __stdcall GetStreamingProperties(DWORD* p_length, DWORD*) = 0; // vtable+0xb4, reads the streaming buffer length
    virtual HRESULT __stdcall SetStreamingProperties(DWORD p_length, DWORD) = 0; // vtable+0xb8, sets the streaming buffer length
};

// The A3D sound buffer behind a 3D source. Only the slots it calls have their
// arguments filled in.
struct IA3dSource2 : public IUnknown {
    virtual HRESULT __stdcall LoadWaveFile() = 0; // vtable+0x0c
    virtual HRESULT __stdcall LoadWaveData() = 0; // vtable+0x10
    virtual HRESULT __stdcall AllocateAudioData() = 0; // vtable+0x14
    virtual HRESULT __stdcall FreeAudioData() = 0; // vtable+0x18
    virtual HRESULT __stdcall SetAudioFormat() = 0; // vtable+0x1c
    virtual HRESULT __stdcall GetAudioFormat() = 0; // vtable+0x20
    virtual HRESULT __stdcall GetAudioSize() = 0; // vtable+0x24
    virtual HRESULT __stdcall GetType() = 0; // vtable+0x28
    virtual HRESULT __stdcall Lock() = 0; // vtable+0x2c
    virtual HRESULT __stdcall Unlock() = 0; // vtable+0x30
    virtual HRESULT __stdcall Play(DWORD) = 0; // vtable+0x34
    virtual HRESULT __stdcall Stop() = 0; // vtable+0x38
    virtual HRESULT __stdcall Rewind() = 0; // vtable+0x3c
    virtual HRESULT __stdcall SetPlayTime(float p_seconds) = 0; // vtable+0x40
    virtual HRESULT __stdcall GetPlayTime() = 0; // vtable+0x44
    virtual HRESULT __stdcall SetPlayPosition() = 0; // vtable+0x48
    virtual HRESULT __stdcall GetPlayPosition() = 0; // vtable+0x4c
    virtual HRESULT __stdcall SetPosition3f(float, float, float) = 0; // vtable+0x50
    virtual HRESULT __stdcall GetPosition3f(float*, float*, float*) = 0; // vtable+0x54, reads the position
    virtual HRESULT __stdcall SetPosition3fv() = 0; // vtable+0x58
    virtual HRESULT __stdcall GetPosition3fv() = 0; // vtable+0x5c
    virtual HRESULT __stdcall SetOrientationAngles3f() = 0; // vtable+0x60
    virtual HRESULT __stdcall GetOrientationAngles3f() = 0; // vtable+0x64
    virtual HRESULT __stdcall SetOrientationAngles3fv() = 0; // vtable+0x68
    virtual HRESULT __stdcall GetOrientationAngles3fv() = 0; // vtable+0x6c
    virtual HRESULT __stdcall SetOrientation6f(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ) = 0; // vtable+0x70
    virtual HRESULT __stdcall GetOrientation6f() = 0; // vtable+0x74
    virtual HRESULT __stdcall SetOrientation6fv() = 0; // vtable+0x78
    virtual HRESULT __stdcall GetOrientation6fv() = 0; // vtable+0x7c
    virtual HRESULT __stdcall SetVelocity3f(float, float, float) = 0; // vtable+0x80
    virtual HRESULT __stdcall GetVelocity3f() = 0; // vtable+0x84
    virtual HRESULT __stdcall SetVelocity3fv() = 0; // vtable+0x88
    virtual HRESULT __stdcall GetVelocity3fv() = 0; // vtable+0x8c
    virtual HRESULT __stdcall SetCone() = 0; // vtable+0x90
    virtual HRESULT __stdcall GetCone() = 0; // vtable+0x94
    virtual HRESULT __stdcall SetMinMaxDistance(float p_min, float p_max, DWORD p_mute) = 0; // vtable+0x98
    virtual HRESULT __stdcall GetMinMaxDistance() = 0; // vtable+0x9c
    virtual HRESULT __stdcall SetGain(float p_gain) = 0; // vtable+0xa0
    virtual HRESULT __stdcall GetGain() = 0; // vtable+0xa4
    virtual HRESULT __stdcall SetPitch(float) = 0; // vtable+0xa8
    virtual HRESULT __stdcall GetPitch(float*) = 0; // vtable+0xac
    virtual HRESULT __stdcall SetDopplerScale(float p_scale) = 0; // vtable+0xb0
    virtual HRESULT __stdcall GetDopplerScale() = 0; // vtable+0xb4
    virtual HRESULT __stdcall SetDistanceModelScale(float) = 0; // vtable+0xb8
    virtual HRESULT __stdcall GetDistanceModelScale() = 0; // vtable+0xbc
    virtual HRESULT __stdcall SetEq() = 0; // vtable+0xc0
    virtual HRESULT __stdcall GetEq() = 0; // vtable+0xc4
    virtual HRESULT __stdcall SetPriority(float p_priority) = 0; // vtable+0xc8
    virtual HRESULT __stdcall GetPriority() = 0; // vtable+0xcc
    virtual HRESULT __stdcall SetRenderMode() = 0; // vtable+0xd0
    virtual HRESULT __stdcall GetRenderMode() = 0; // vtable+0xd4
    virtual HRESULT __stdcall GetAudibility() = 0; // vtable+0xd8
    virtual HRESULT __stdcall GetOcclusionFactor() = 0; // vtable+0xdc
    virtual HRESULT __stdcall GetStatus(DWORD* p_status) = 0; // vtable+0xe0, reads the play status
    virtual HRESULT __stdcall SetPanValues(DWORD p_count, float* p_values) = 0; // vtable+0xe4, sets the pan
    virtual HRESULT __stdcall GetPanValues() = 0; // vtable+0xe8
    virtual HRESULT __stdcall SetPlayEvent() = 0; // vtable+0xec
    virtual HRESULT __stdcall ClearPlayEvents() = 0; // vtable+0xf0
    virtual HRESULT __stdcall SetTransformMode() = 0; // vtable+0xf4
    virtual HRESULT __stdcall GetTransformMode() = 0; // vtable+0xf8
    virtual HRESULT __stdcall SetReflectionDelayScale() = 0; // vtable+0xfc
    virtual HRESULT __stdcall GetReflectionDelayScale() = 0; // vtable+0x100
    virtual HRESULT __stdcall SetReflectionGainScale() = 0; // vtable+0x104
    virtual HRESULT __stdcall GetReflectionGainScale() = 0; // vtable+0x108
    virtual HRESULT __stdcall SetVolumetricBounds() = 0; // vtable+0x10c
    virtual HRESULT __stdcall GetVolumetricBounds() = 0; // vtable+0x110
    virtual HRESULT __stdcall SetVolumetricDamping() = 0; // vtable+0x114
    virtual HRESULT __stdcall GetVolumetricDamping() = 0; // vtable+0x118
    virtual HRESULT __stdcall SetReverbMix() = 0; // vtable+0x11c
    virtual HRESULT __stdcall GetReverbMix() = 0; // vtable+0x120
    virtual HRESULT __stdcall NewManualReflection() = 0; // vtable+0x124
    virtual HRESULT __stdcall FreeManualReflections() = 0; // vtable+0x128
    virtual HRESULT __stdcall GetNumManualReflections() = 0; // vtable+0x12c
    virtual HRESULT __stdcall LoadFile(const char* p_file, DWORD p_flags) = 0; // vtable+0x130, loads a sound file
};

// The A3D listener object.
struct IA3dListener : public IUnknown {
    virtual HRESULT __stdcall SetPosition3f(float, float, float) = 0; // vtable+0x0c
    virtual HRESULT __stdcall GetPosition3f() = 0; // vtable+0x10
    virtual HRESULT __stdcall SetPosition3fv() = 0; // vtable+0x14
    virtual HRESULT __stdcall GetPosition3fv() = 0; // vtable+0x18
    virtual HRESULT __stdcall SetOrientationAngles3f() = 0; // vtable+0x1c
    virtual HRESULT __stdcall GetOrientationAngles3f() = 0; // vtable+0x20
    virtual HRESULT __stdcall SetOrientationAngles3fv() = 0; // vtable+0x24
    virtual HRESULT __stdcall GetOrientationAngles3fv() = 0; // vtable+0x28
    virtual HRESULT __stdcall SetOrientation6f(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ) = 0; // vtable+0x2c
    virtual HRESULT __stdcall GetOrientation6f() = 0; // vtable+0x30
    virtual HRESULT __stdcall SetOrientation6fv() = 0; // vtable+0x34
    virtual HRESULT __stdcall GetOrientation6fv() = 0; // vtable+0x38
    virtual HRESULT __stdcall SetVelocity3f(float, float, float) = 0; // vtable+0x3c
};

// The A3D class and interface IDs, in mea3daudio.cpp. The names are
// those of the A3D SDK.
extern const GUID CLSID_A3dApi;
extern const GUID IID_IA3d5;
extern const GUID IID_IA3dListener;

// Helpers of the A3D SDK, compiled into the game; see ia3dutil.cpp.
HRESULT A3dRegister();
int A3dDetectHardware();  // 0 none, 1 A3D, 2 generic audio hardware

// VTABLE: GRACHTEN 0x004eee6c
// SIZE 0x08
class MEA3DListener : public MEListener {
public:
    // FUNCTION: GRACHTEN 0x004a47c0
    // MEA3DListener::`scalar deleting destructor'
    virtual ~MEA3DListener();
    MEA3DListener(IA3dListener* p_listener) { m_listener = p_listener; }

    void SetPosition(float p_x, float p_y, float p_z); // vtable+0x04
    void SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ); // vtable+0x08
    void SetVelocity(float p_x, float p_y, float p_z); // vtable+0x0c

    IA3dListener* m_listener; // 0x04, the manager passes its member at 0x3c
};

// VTABLE: GRACHTEN 0x004eee34
// SIZE 0x40
class MEA3DAudioManager : public MEAudioManager {
public:
    // FUNCTION: GRACHTEN 0x004a39a0
    // MEA3DAudioManager::`scalar deleting destructor'
    MEA3DAudioManager(HWND p_hwnd, const char* p_configFile);
    virtual ~MEA3DAudioManager();
    CString GetName(); // vtable+0x04
    MEListener* GetListener(); // vtable+0x08
    void SetVolume(float p_volume); // vtable+0x0c
    float GetVolume(); // vtable+0x10
    void SetNumFallbackSources(DWORD p_count); // vtable+0x14
    void Clear(); // vtable+0x1c
    void Flush(); // vtable+0x20
    ME3DAudioSource* Create3DSource(const char* p_name, MEObject* p_object); // vtable+0x24
    ME3DAudioSource* Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object); // vtable+0x28
    MEStereoAudioSource* CreateStereoSource(const char* p_name, MEObject* p_object, bool p_streamed); // vtable+0x2c
    MEStereoAudioSource* CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object); // vtable+0x30

    HRESULT Init(HWND p_hwnd); // starts A3D for the window

    IA3d5* m_device; // 0x38, released in the constructor when starting fails
    IA3dListener* m_a3dListener; // 0x3c, handed to the listener
};

// The class chain comes from the RTTI. Only the destructor is declared so far.
// VTABLE: GRACHTEN 0x004eeed4
class MEA3DStereoAudioSource : public MEStereoAudioSource {
public:
    MEA3DStereoAudioSource(MEA3DStereoAudioSource* p_source, MEObject* p_object); // a copy that plays for p_object
    MEA3DStereoAudioSource(const char* p_name, MEObject* p_object, bool p_streamed);
    bool SetName(const char* p_name); // vtable+0x04
    void SetPan(float p_left, float p_right); // vtable+0x34
    // FUNCTION: GRACHTEN 0x004a4050
    // MEA3DStereoAudioSource::`scalar deleting destructor'
    virtual ~MEA3DStereoAudioSource();
    void SetPriority(float p_priority); // vtable+0x0c
    void SetVolume(float p_volume); // vtable+0x10
    void SetPitch(float p_pitch); // vtable+0x14
    float GetPitch(); // vtable+0x18
    void Play(bool p_loop); // vtable+0x1c
    bool IsPlaying(); // vtable+0x20
    void Stop(); // vtable+0x24
    void SetPlayTime(float p_seconds); // vtable+0x28

    IA3dSource2* m_source; // 0x10
};

// GLOBAL: GRACHTEN 0x005115b0
// ??_R0?AVMEA3DStereoAudioSource@@@8

// GLOBAL: GRACHTEN 0x00511588
// ??_R0?AVMEA3D3DAudioSource@@@8

// VTABLE: GRACHTEN 0x004eee80
class MEA3D3DAudioSource : public ME3DAudioSource {
public:
    MEA3D3DAudioSource(const char* p_name, MEObject* p_object);
    bool SetName(const char* p_name); // vtable+0x04
    MEA3D3DAudioSource(MEA3D3DAudioSource* p_source, MEObject* p_object); // a copy that plays for p_object
    // FUNCTION: GRACHTEN 0x004a4410
    // MEA3D3DAudioSource::`scalar deleting destructor'
    virtual ~MEA3D3DAudioSource();
    void SetPriority(float p_priority); // vtable+0x0c
    void SetVolume(float p_volume); // vtable+0x10
    void SetPitch(float p_pitch); // vtable+0x14
    float GetPitch(); // vtable+0x18
    void Play(bool p_loop); // vtable+0x1c
    bool IsPlaying(); // vtable+0x20
    void Stop(); // vtable+0x24
    void SetPlayTime(float p_seconds); // vtable+0x28
    void SetPosition(float p_x, float p_y, float p_z); // vtable+0x34
    void GetPosition(MEVector3& p_position); // vtable+0x38
    void SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ); // vtable+0x3c
    void SetVelocity(float p_x, float p_y, float p_z); // vtable+0x40
    void SetDopplerScale(float p_scale); // vtable+0x44
    void SetMinMaxDistance(float p_min, float p_max, bool p_audible); // vtable+0x48
    void SetDistanceScale(float p_scale); // vtable+0x4c

    IA3dSource2* m_source; // 0x10
};

inline MEA3D3DAudioSource::MEA3D3DAudioSource(MEA3D3DAudioSource* p_source, MEObject* p_object)
    : ME3DAudioSource(p_source, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device) {
        manager->m_device->DuplicateSource(p_source->m_source, &m_source);
    }
}


// The same shape as MEA3D3DAudioSource's copy; slot 0x30 of the manager inlines it.
inline MEA3DStereoAudioSource::MEA3DStereoAudioSource(MEA3DStereoAudioSource* p_source, MEObject* p_object)
    : MEStereoAudioSource(p_source, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device) {
        manager->m_device->DuplicateSource(p_source->m_source, &m_source);
    }
}

#endif // MEA3DAUDIO_H
