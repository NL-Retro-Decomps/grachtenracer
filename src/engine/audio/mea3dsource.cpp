#include "mea3daudio.h"

#include "engine/meutil.h"

#include <stdio.h>
#include <string.h>

extern char g_unk0x520028[];

// FUNCTION: GRACHTEN 0x004a3fa0
MEA3DStereoAudioSource::MEA3DStereoAudioSource(const char* p_name, MEObject* p_object, bool p_unk)
    : MEStereoAudioSource(p_name, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device && manager->m_device->VTable0x44((p_unk ? 4 : 0) | 1, &m_source) >= 0 && p_name) {
        SetName(GetName());
    }
}

// FUNCTION: GRACHTEN 0x004a4070
MEA3DStereoAudioSource::~MEA3DStereoAudioSource()
{
    if (m_source) {
        m_source->VTable0x38();
        m_source->Release();
    }
}

// FUNCTION: GRACHTEN 0x004a40e0
bool MEA3DStereoAudioSource::SetName(const char* p_name)
{
    MEAudioSource::SetName(p_name);
    if (strcmp(GetName(), g_unk0x520028) == 0) {
        return true;
    }
    if (m_source) {
        m_source->VTable0x38();
        m_source->VTable0x18();
        CString name = GetName(); // name guessed
        name.MakeLower();
        // Neither .mp3 nor .wav leaves the result unset; the original reads
        // whatever is in its stack slot.
        HRESULT result; // name guessed
        if (name.Find(".MP3") >= 0) {
            result = m_source->VTable0x130(GetName(), 0x10002);
        }
        else if (name.Find(".WAV") >= 0) {
            result = m_source->VTable0x130(GetName(), 1);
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
    m_source->VTable0xe4(2, values);
}

// FUNCTION: GRACHTEN 0x004a4300
void MEA3D3DAudioSource::VTable0x1c(bool p_on)
{
    if (m_source) {
        if (p_on) {
            m_source->VTable0x34(1);
        }
        else {
            m_source->VTable0x34(0);
        }
    }
}

// FUNCTION: GRACHTEN 0x004a4330
bool MEA3D3DAudioSource::IsPlaying()
{
    DWORD status;
    if (m_source && m_source->VTable0xe0(&status) >= 0) {
        return status != 0;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x004a4360
MEA3D3DAudioSource::MEA3D3DAudioSource(const char* p_name, MEObject* p_object) : ME3DAudioSource(p_name, p_object)
{
    m_source = NULL;
    MEA3DAudioManager* manager = (MEA3DAudioManager*) g_audioManager;
    if (manager && manager->m_device && manager->m_device->VTable0x44(0, &m_source) >= 0 && p_name) {
        SetName(GetName());
    }
}

// FUNCTION: GRACHTEN 0x004a4430
MEA3D3DAudioSource::~MEA3D3DAudioSource()
{
    if (m_source) {
        m_source->VTable0x38();
        m_source->Release();
    }
}

// FUNCTION: GRACHTEN 0x004a44a0
bool MEA3D3DAudioSource::SetName(const char* p_name)
{
    MEAudioSource::SetName(p_name);
    if (strcmp(GetName(), g_unk0x520028) == 0) {
        return true;
    }
    if (m_source) {
        m_source->VTable0x38();
        m_source->VTable0x18();
        HRESULT result = m_source->VTable0x130(GetName(), 1); // name guessed
        return result >= 0;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x004a45b0
void MEA3D3DAudioSource::VTable0x0c(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0xc8(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x004a45d0
void MEA3D3DAudioSource::VTable0x14(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0xa8(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x004a45f0
float MEA3D3DAudioSource::VTable0x18()
{
    if (m_source) {
        float value;
        m_source->VTable0xac(&value);
        return value;
    }
    return -1.0f;
}

// FUNCTION: GRACHTEN 0x004a4620
void MEA3D3DAudioSource::VTable0x24()
{
    if (m_source) {
        m_source->VTable0x38();
    }
}

// FUNCTION: GRACHTEN 0x004a4630
void MEA3D3DAudioSource::VTable0x28(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0x40(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x004a4650
void MEA3D3DAudioSource::VTable0x10(float p_volume)
{
    if (m_source) {
        m_source->VTable0xa0(p_volume);
    }
}

// FUNCTION: GRACHTEN 0x004a4670
void MEA3D3DAudioSource::VTable0x44(float p_value)
{
    if (m_source) {
        m_source->VTable0xb0(p_value);
    }
}

// FUNCTION: GRACHTEN 0x004a4690
void MEA3D3DAudioSource::SetPosition(float p_x, float p_y, float p_z)
{
    if (m_source) {
        m_source->VTable0x50(p_x, p_y, p_z);
    }
}

// FUNCTION: GRACHTEN 0x004a46b0
void MEA3D3DAudioSource::GetPosition(MEVector3& p_position)
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    if (m_source) {
        m_source->VTable0x54(&x, &y, &z);
    }
    p_position.m_x = x;
    p_position.m_y = y;
    p_position.m_z = z;
}

// FUNCTION: GRACHTEN 0x004a4710
void MEA3D3DAudioSource::VTable0x3c(float p_a, float p_b, float p_c, float p_d, float p_e, float p_f)
{
    if (m_source) {
        m_source->VTable0x70(p_a, p_b, p_c, p_d, p_e, p_f);
    }
}

// FUNCTION: GRACHTEN 0x004a4740
void MEA3D3DAudioSource::SetVelocity(float p_x, float p_y, float p_z)
{
    if (m_source) {
        m_source->VTable0x80(p_x, p_y, p_z);
    }
}

// FUNCTION: GRACHTEN 0x004a4770
void MEA3D3DAudioSource::VTable0x48(undefined4 p_a, undefined4 p_b, bool p_c)
{
    if (m_source) {
        m_source->VTable0x98(p_a, p_b, !p_c);
    }
}

// FUNCTION: GRACHTEN 0x004a47a0
void MEA3D3DAudioSource::VTable0x4c(float p_value)
{
    if (m_source) {
        m_source->VTable0xb8(p_value);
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
        m_listener->VTable0x0c(p_x, p_y, p_z);
    }
}

// FUNCTION: GRACHTEN 0x004a4860
void MEA3DListener::VTable0x08(float p_a, float p_b, float p_c, float p_d, float p_e, float p_f)
{
    if (m_listener) {
        m_listener->VTable0x2c(p_a, p_b, p_c, p_d, p_e, p_f);
    }
}

// FUNCTION: GRACHTEN 0x004a4890
void MEA3DListener::SetVelocity(float p_x, float p_y, float p_z)
{
    if (m_listener) {
        m_listener->VTable0x3c(p_x, p_y, p_z);
    }
}

// The stereo source has the same code as the 3D source for these slots. The
// linker folded the two copies into one function, which is annotated on
// the MEA3D3DAudioSource copy.
void MEA3DStereoAudioSource::VTable0x0c(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0xc8(p_unk);
    }
}

void MEA3DStereoAudioSource::VTable0x10(float p_volume)
{
    if (m_source) {
        m_source->VTable0xa0(p_volume);
    }
}

void MEA3DStereoAudioSource::VTable0x14(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0xa8(p_unk);
    }
}

float MEA3DStereoAudioSource::VTable0x18()
{
    if (m_source) {
        float value;
        m_source->VTable0xac(&value);
        return value;
    }
    return -1.0f;
}

void MEA3DStereoAudioSource::VTable0x1c(bool p_on)
{
    if (m_source) {
        if (p_on) {
            m_source->VTable0x34(1);
        }
        else {
            m_source->VTable0x34(0);
        }
    }
}

bool MEA3DStereoAudioSource::IsPlaying()
{
    DWORD status;
    if (m_source && m_source->VTable0xe0(&status) >= 0) {
        return status != 0;
    }
    return false;
}

void MEA3DStereoAudioSource::VTable0x24()
{
    if (m_source) {
        m_source->VTable0x38();
    }
}

void MEA3DStereoAudioSource::VTable0x28(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0x40(p_unk);
    }
}
