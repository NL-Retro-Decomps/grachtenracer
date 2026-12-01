#include "mea3daudio.h"

#include "engine/meutil.h"

#include <stdio.h>
#include <string.h>

extern char g_unk0x520028[];

// The A3D class and interface IDs. Names guessed after the A3D SDK; the
// messages call the device interface IID_IA3d5.

// GLOBAL: GRACHTEN 0x004eed30
static const GUID CLSID_A3dApi = {0x92fa2c24, 0x253c, 0x11d2, {0x90, 0xfb, 0x00, 0x60, 0x08, 0xa1, 0xf4, 0x41}};

// GLOBAL: GRACHTEN 0x004eed80
static const GUID IID_IA3d5 = {0x9ae07221, 0x8ac4, 0x11d3, {0xb6, 0xaa, 0x00, 0x60, 0x08, 0x79, 0xf3, 0xee}};

// GLOBAL: GRACHTEN 0x004eedd0
static const GUID IID_IA3dListener = {0xc398e563, 0xd90b, 0x11d1, {0x90, 0xfb, 0x00, 0x60, 0x08, 0xa1, 0xf4, 0x41}};

DECOMP_SIZE_ASSERT(MEA3DAudioManager, 0x40)

// FUNCTION: GRACHTEN 0x004a38c0
MEA3DAudioManager::MEA3DAudioManager(HWND p_hwnd, const char* p_configFile)
    : MEAudioManager(p_configFile), m_device(NULL)
{
    if (Init(p_hwnd) < 0) {
        MEDebugPrint("A3DAudio::Failed to initialize audio.\n");
        m_ready = false;
        delete m_listener;
        m_listener = NULL;
        if (m_device) {
            m_device->VTable0xa0();
            m_device = NULL;
        }
    }
    delete g_audioManager;
    g_audioManager = this;
}

// FUNCTION: GRACHTEN 0x004a3970
CString MEA3DAudioManager::GetName()
{
    return "Aureal A3D Audiomanager";
}

// FUNCTION: GRACHTEN 0x004a39c0
MEA3DAudioManager::~MEA3DAudioManager()
{
    DeleteSources();
    delete m_listener;
    m_listener = NULL;
    if (m_device) {
        m_device->VTable0xa0();
        m_device = NULL;
    }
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

// FUNCTION: GRACHTEN 0x004a3b30
ME3DAudioSource* MEA3DAudioManager::Create3DSource(const char* p_name, MEObject* p_object)
{
    return new MEA3D3DAudioSource(p_name, p_object);
}

// FUNCTION: GRACHTEN 0x004a3ba0
ME3DAudioSource* MEA3DAudioManager::Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object)
{
    MEA3D3DAudioSource* source = dynamic_cast<MEA3D3DAudioSource*>(p_source);
    if (source) {
        return new MEA3D3DAudioSource(source, p_object);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004a3c60
MEStereoAudioSource* MEA3DAudioManager::CreateStereoSource(const char* p_name, MEObject* p_object, bool p_unk)
{
    return new MEA3DStereoAudioSource(p_name, p_object, p_unk);
}

// FUNCTION: GRACHTEN 0x004a3cd0
MEStereoAudioSource* MEA3DAudioManager::CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object)
{
    MEA3DStereoAudioSource* source = dynamic_cast<MEA3DStereoAudioSource*>(p_source);
    if (source) {
        return new MEA3DStereoAudioSource(source, p_object);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004a3d90
HRESULT MEA3DAudioManager::Init(HWND p_hwnd)
{
    HRESULT result = S_OK; // name guessed
    try {
        switch (A3dDetectHardware()) {
        case 0:
            MEDebugPrint("A3DAudio::No audio hardware found\n");
            break;
        case 1:
            MEDebugPrint("A3DAudio::A3D audio hardware found\n");
            break;
        case 2:
            MEDebugPrint("A3DAudio::Generic audio hardware found\n");
            break;
        }

        result = A3dRegister();
        if (FAILED(result)) {
            throw "Failed to register the A3D library";
        }

        result = CoCreateInstance(CLSID_A3dApi, NULL, CLSCTX_INPROC_SERVER, IID_IA3d5, (void**) &m_device);
        if (FAILED(result)) {
            switch (result) {
            case REGDB_E_CLASSNOTREG:
                MEDebugPrint("A3DAudio::A specified class is not registered in the registration database\n");
                break;
            case CLASS_E_NOAGGREGATION:
                MEDebugPrint("A3DAudio::This class cannot be created as part of an aggregate\n");
                break;
            case E_NOINTERFACE:
                MEDebugPrint("A3DAudio::The specified class does not implement the requested interface\n");
                break;
            }
            throw "Failed to CoCreate() IID_IA3d5 interface";
        }

        if (p_hwnd == NULL) {
            throw "Unable to retrieve the window handle";
        }

        result = m_device->VTable0xa8(0, 0, 0, p_hwnd, 1);
        if (FAILED(result)) {
            throw "Failed to Initialize IID_IA3d5 interface";
        }

        result = m_device->QueryInterface(IID_IA3dListener, (void**) &m_unk0x3c);
        if (FAILED(result)) {
            throw "Failed to create listener";
        }

        DWORD bufferLength = 0; // name guessed
        DWORD unk = 0;          // name guessed
        result = m_device->VTable0xb4(&bufferLength, &unk);
        if (FAILED(result)) {
            throw "Failed to get streaming properties";
        }
        printf("CA3DAudioManager::AudioInit() info - Default streaming buffer length: %d\n", bufferLength);

        result = m_device->VTable0xb8(bufferLength, 1);
        if (FAILED(result)) {
            MEDebugPrint(
                "A3DAudio::CA3DAudioManager::AudioInit() warning - Failed to set the streaming properties.  Continuing "
                "anyways.\n"
            );
        }
    }
    catch (const char* p_error) {
        MEDebugPrint("A3DAudio::CA3DAudioManager:AudioInit() error - %s.\n", p_error);
    }

    if (m_device) {
        m_device->VTable0x5c(1);
    }
    return result;
}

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
void MEA3D3DAudioSource::VTable0x10(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0xa0(p_unk);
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

void MEA3DStereoAudioSource::VTable0x10(undefined4 p_unk)
{
    if (m_source) {
        m_source->VTable0xa0(p_unk);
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
