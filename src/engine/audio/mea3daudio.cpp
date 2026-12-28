/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mea3daudio.h"

#include "engine/meutil.h"

#include <stdio.h>
#include <string.h>

// GLOBAL: GRACHTEN 0x004eed30
extern const GUID CLSID_A3dApi = {0x92fa2c24, 0x253c, 0x11d2, {0x90, 0xfb, 0x00, 0x60, 0x08, 0xa1, 0xf4, 0x41}};

// GLOBAL: GRACHTEN 0x004eed80
extern const GUID IID_IA3d5 = {0x9ae07221, 0x8ac4, 0x11d3, {0xb6, 0xaa, 0x00, 0x60, 0x08, 0x79, 0xf3, 0xee}};

// GLOBAL: GRACHTEN 0x004eedd0
extern const GUID IID_IA3dListener = {0xc398e563, 0xd90b, 0x11d1, {0x90, 0xfb, 0x00, 0x60, 0x08, 0xa1, 0xf4, 0x41}};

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
            m_device->Shutdown();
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
        m_device->Shutdown();
        m_device = NULL;
    }
}

// FUNCTION: GRACHTEN 0x004a3a40
void MEA3DAudioManager::Clear()
{
    if (m_device) {
        m_device->Clear();
    }
}

// FUNCTION: GRACHTEN 0x004a3a50
void MEA3DAudioManager::Flush()
{
    if (m_device) {
        m_device->Flush();
    }
}

// FUNCTION: GRACHTEN 0x004a3a60
MEListener* MEA3DAudioManager::GetListener()
{
    if (!m_listener) {
        m_listener = new MEA3DListener(m_a3dListener);
    }
    return m_listener;
}

// FUNCTION: GRACHTEN 0x004a3aa0
void MEA3DAudioManager::SetNumFallbackSources(DWORD p_count)
{
    m_device->SetNumFallbackSources(p_count);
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
    m_device->SetOutputGain(p_volume);
    Update();
}

// FUNCTION: GRACHTEN 0x004a3b10
float MEA3DAudioManager::GetVolume()
{
    float volume;
    m_device->GetOutputGain(&volume);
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
MEStereoAudioSource* MEA3DAudioManager::CreateStereoSource(const char* p_name, MEObject* p_object, bool p_streamed)
{
    return new MEA3DStereoAudioSource(p_name, p_object, p_streamed);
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
    HRESULT result = S_OK;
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

        result = m_device->InitEx(0, 0, 0, p_hwnd, 1);
        if (FAILED(result)) {
            throw "Failed to Initialize IID_IA3d5 interface";
        }

        result = m_device->QueryInterface(IID_IA3dListener, (void**) &m_a3dListener);
        if (FAILED(result)) {
            throw "Failed to create listener";
        }

        DWORD bufferLength = 0;
        DWORD unk = 0;
        result = m_device->GetStreamingProperties(&bufferLength, &unk);
        if (FAILED(result)) {
            throw "Failed to get streaming properties";
        }
        printf("CA3DAudioManager::AudioInit() info - Default streaming buffer length: %d\n", bufferLength);

        result = m_device->SetStreamingProperties(bufferLength, 1);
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
        m_device->SetCoordinateSystem(1);
    }
    return result;
}
