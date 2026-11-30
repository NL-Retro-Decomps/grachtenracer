#include "mea3daudio.h"

DECOMP_SIZE_ASSERT(MEA3DAudioManager, 0x40)

// FUNCTION: GRACHTEN 0x004a3970
CString MEA3DAudioManager::GetName()
{
    return "Aureal A3D Audiomanager";
}

// STUB: GRACHTEN 0x004a39c0
MEA3DAudioManager::~MEA3DAudioManager()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004a3a40
void MEA3DAudioManager::VTable0x1c()
{
    if (m_device) {
        m_device->VTable0x30();
    }
}

// FUNCTION: GRACHTEN 0x004a3a50
void MEA3DAudioManager::VTable0x20()
{
    if (m_device) {
        m_device->VTable0x34();
    }
}

// FUNCTION: GRACHTEN 0x004a3a60
MEListener* MEA3DAudioManager::GetListener()
{
    if (!m_listener) {
        m_listener = new MEA3DListener(m_unk0x3c);
    }
    return m_listener;
}

// FUNCTION: GRACHTEN 0x004a3aa0
void MEA3DAudioManager::VTable0x14(undefined4 p_unk)
{
    m_device->VTable0x6c(p_unk);
}

// FUNCTION: GRACHTEN 0x004a3ac0
void MEA3DAudioManager::SetVolume(float p_volume)
{
    if (p_volume < 0.0f) {
        p_volume = 0.0f;
    }
    else if (p_volume > 1.0f) {
        p_volume = 1.0f;
    }
    m_device->VTable0x64(p_volume);
    Update();
}

// FUNCTION: GRACHTEN 0x004a3b10
float MEA3DAudioManager::GetVolume()
{
    float volume;
    m_device->VTable0x68(&volume);
    return volume;
}

// STUB: GRACHTEN 0x004a3cd0
MEA3DStereoAudioSource::MEA3DStereoAudioSource(const char* p_name, MEObject* p_object) : MEStereoAudioSource(p_name, p_object)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004a4070
MEA3DStereoAudioSource::~MEA3DStereoAudioSource()
{
    if (m_source) {
        m_source->VTable0x38();
        m_source->Release();
    }
}

// STUB: GRACHTEN 0x004a4360
MEA3D3DAudioSource::MEA3D3DAudioSource(const char* p_name, MEObject* p_object) : ME3DAudioSource(p_name, p_object)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004a4430
MEA3D3DAudioSource::~MEA3D3DAudioSource()
{
    if (m_source) {
        m_source->VTable0x38();
        m_source->Release();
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
