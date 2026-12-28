/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mea3daudio.h"

#include "engine/meutil.h"

#include <stdio.h>
#include <string.h>

// FUNCTION: GRACHTEN 0x004a3fa0
MEA3DStereoAudioSource::MEA3DStereoAudioSource(const char* p_name, MEObject* p_object, bool p_streamed)
    : MEStereoAudioSource(p_name, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device && manager->m_device->NewSource((p_streamed ? 4 : 0) | 1, &m_source) >= 0 && p_name) {
        SetName(GetName());
    }
}

// FUNCTION: GRACHTEN 0x004a4070
MEA3DStereoAudioSource::~MEA3DStereoAudioSource()
{
    if (m_source) {
        m_source->Stop();
        m_source->Release();
    }
}

// FUNCTION: GRACHTEN 0x004a40e0
bool MEA3DStereoAudioSource::SetName(const char* p_name)
{
    MEAudioSource::SetName(p_name);
    if (strcmp(GetName(), "") == 0) {
        return true;
    }
    if (m_source) {
        m_source->Stop();
        m_source->FreeAudioData();
        CString name = GetName();
        name.MakeUpper();
        // Neither .mp3 nor .wav leaves the result unset; the original reads
        // whatever is in its stack slot.
        HRESULT result;
        if (name.Find(".MP3") >= 0) {
            result = m_source->LoadFile(GetName(), 0x10002);
        }
        else if (name.Find(".WAV") >= 0) {
            result = m_source->LoadFile(GetName(), 1);
        }
        if (result < 0) {
            MEDebugPrint("A3DAudio::Could not load %s into audio source\n", p_name);
        }
        return result >= 0;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x004a4270
void MEA3DStereoAudioSource::SetPan(float p_left, float p_right)
{
    if (p_left < 0.0) {
        p_left = 0.0f;
    }
    else if (p_left > 1.0) {
        p_left = 1.0f;
    }
    if (p_right < 0.0) {
        p_right = 0.0f;
    }
    else if (p_right > 1.0) {
        p_right = 1.0f;
    }
    float values[2];
    values[0] = p_left;
    values[1] = p_right;
    m_source->SetPanValues(2, values);
}

// FUNCTION: GRACHTEN 0x004a4300
void MEA3D3DAudioSource::Play(bool p_loop)
{
    if (m_source) {
        if (p_loop) {
            m_source->Play(1);
        }
        else {
            m_source->Play(0);
        }
    }
}

// FUNCTION: GRACHTEN 0x004a4330
bool MEA3D3DAudioSource::IsPlaying()
{
    DWORD status;
    if (m_source && m_source->GetStatus(&status) >= 0) {
        return status != 0;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x004a4360
MEA3D3DAudioSource::MEA3D3DAudioSource(const char* p_name, MEObject* p_object) : ME3DAudioSource(p_name, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device && manager->m_device->NewSource(0, &m_source) >= 0 && p_name) {
        SetName(GetName());
    }
}

// FUNCTION: GRACHTEN 0x004a4430
MEA3D3DAudioSource::~MEA3D3DAudioSource()
{
    if (m_source) {
        m_source->Stop();
        m_source->Release();
    }
}

// FUNCTION: GRACHTEN 0x004a44a0
bool MEA3D3DAudioSource::SetName(const char* p_name)
{
    MEAudioSource::SetName(p_name);
    if (strcmp(GetName(), "") == 0) {
        return true;
    }
    if (m_source) {
        m_source->Stop();
        m_source->FreeAudioData();
        HRESULT result = m_source->LoadFile(GetName(), 1);
        return result >= 0;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x004a45b0
void MEA3D3DAudioSource::SetPriority(float p_priority)
{
    if (m_source) {
        m_source->SetPriority(p_priority);
    }
}

// FUNCTION: GRACHTEN 0x004a45d0
void MEA3D3DAudioSource::SetPitch(float p_pitch)
{
    if (m_source) {
        m_source->SetPitch(p_pitch);
    }
}

// FUNCTION: GRACHTEN 0x004a45f0
float MEA3D3DAudioSource::GetPitch()
{
    if (m_source) {
        float value;
        m_source->GetPitch(&value);
        return value;
    }
    return -1.0f;
}

// FUNCTION: GRACHTEN 0x004a4620
void MEA3D3DAudioSource::Stop()
{
    if (m_source) {
        m_source->Stop();
    }
}

// FUNCTION: GRACHTEN 0x004a4630
void MEA3D3DAudioSource::SetPlayTime(float p_seconds)
{
    if (m_source) {
        m_source->SetPlayTime(p_seconds);
    }
}

// FUNCTION: GRACHTEN 0x004a4650
void MEA3D3DAudioSource::SetVolume(float p_volume)
{
    if (m_source) {
        m_source->SetGain(p_volume);
    }
}

// FUNCTION: GRACHTEN 0x004a4670
void MEA3D3DAudioSource::SetDopplerScale(float p_scale)
{
    if (m_source) {
        m_source->SetDopplerScale(p_scale);
    }
}

// FUNCTION: GRACHTEN 0x004a4690
void MEA3D3DAudioSource::SetPosition(float p_x, float p_y, float p_z)
{
    if (m_source) {
        m_source->SetPosition3f(p_x, p_y, p_z);
    }
}

// FUNCTION: GRACHTEN 0x004a46b0
void MEA3D3DAudioSource::GetPosition(MEVector3& p_position)
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    if (m_source) {
        m_source->GetPosition3f(&x, &y, &z);
    }
    p_position.m_x = x;
    p_position.m_y = y;
    p_position.m_z = z;
}

// FUNCTION: GRACHTEN 0x004a4710
void MEA3D3DAudioSource::SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ)
{
    if (m_source) {
        m_source->SetOrientation6f(p_frontX, p_frontY, p_frontZ, p_upX, p_upY, p_upZ);
    }
}

// FUNCTION: GRACHTEN 0x004a4740
void MEA3D3DAudioSource::SetVelocity(float p_x, float p_y, float p_z)
{
    if (m_source) {
        m_source->SetVelocity3f(p_x, p_y, p_z);
    }
}

// FUNCTION: GRACHTEN 0x004a4770
void MEA3D3DAudioSource::SetMinMaxDistance(float p_min, float p_max, bool p_audible)
{
    if (m_source) {
        m_source->SetMinMaxDistance(p_min, p_max, !p_audible);
    }
}

// FUNCTION: GRACHTEN 0x004a47a0
void MEA3D3DAudioSource::SetDistanceScale(float p_scale)
{
    if (m_source) {
        m_source->SetDistanceModelScale(p_scale);
    }
}

// FUNCTION: GRACHTEN 0x004a47e0
MEA3DListener::~MEA3DListener()
{
    if (m_listener) {
        m_listener->Release();
    }
}

// FUNCTION: GRACHTEN 0x004a4840
void MEA3DListener::SetPosition(float p_x, float p_y, float p_z)
{
    if (m_listener) {
        m_listener->SetPosition3f(p_x, p_y, p_z);
    }
}

// FUNCTION: GRACHTEN 0x004a4860
void MEA3DListener::SetOrientation(float p_frontX, float p_frontY, float p_frontZ, float p_upX, float p_upY, float p_upZ)
{
    if (m_listener) {
        m_listener->SetOrientation6f(p_frontX, p_frontY, p_frontZ, p_upX, p_upY, p_upZ);
    }
}

// FUNCTION: GRACHTEN 0x004a4890
void MEA3DListener::SetVelocity(float p_x, float p_y, float p_z)
{
    if (m_listener) {
        m_listener->SetVelocity3f(p_x, p_y, p_z);
    }
}

// The stereo source has the same code as the 3D source for these slots. The
// linker folded the two copies into one function, which is annotated on
// the MEA3D3DAudioSource copy.
void MEA3DStereoAudioSource::SetPriority(float p_priority)
{
    if (m_source) {
        m_source->SetPriority(p_priority);
    }
}

void MEA3DStereoAudioSource::SetVolume(float p_volume)
{
    if (m_source) {
        m_source->SetGain(p_volume);
    }
}

void MEA3DStereoAudioSource::SetPitch(float p_pitch)
{
    if (m_source) {
        m_source->SetPitch(p_pitch);
    }
}

float MEA3DStereoAudioSource::GetPitch()
{
    if (m_source) {
        float value;
        m_source->GetPitch(&value);
        return value;
    }
    return -1.0f;
}

void MEA3DStereoAudioSource::Play(bool p_loop)
{
    if (m_source) {
        if (p_loop) {
            m_source->Play(1);
        }
        else {
            m_source->Play(0);
        }
    }
}

bool MEA3DStereoAudioSource::IsPlaying()
{
    DWORD status;
    if (m_source && m_source->GetStatus(&status) >= 0) {
        return status != 0;
    }
    return false;
}

void MEA3DStereoAudioSource::Stop()
{
    if (m_source) {
        m_source->Stop();
    }
}

void MEA3DStereoAudioSource::SetPlayTime(float p_seconds)
{
    if (m_source) {
        m_source->SetPlayTime(p_seconds);
    }
}
