/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menullaudio.h"

DECOMP_SIZE_ASSERT(MENullListener, 0x04)
DECOMP_SIZE_ASSERT(MENull3DAudioSource, 0x1c)
DECOMP_SIZE_ASSERT(MENullStereoAudioSource, 0x10)
DECOMP_SIZE_ASSERT(MENullAudioManager, 0x3c)

// FUNCTION: GRACHTEN 0x004a3350
MENullAudioManager::MENullAudioManager(HWND p_hwnd, const char* p_configFile)
    : MEAudioManager(p_configFile), m_volume(1.0f)
{
    delete g_audioManager;
    g_audioManager = this;
}

// FUNCTION: GRACHTEN 0x004a33c0
CString MENullAudioManager::GetName()
{
    return "Null Audiomanager";
}

// FUNCTION: GRACHTEN 0x004a33f0
void MENullAudioManager::SetVolume(float p_volume)
{
    if (p_volume < 0.0f) {
        m_volume = 0.0f;
    }
    else if (p_volume > 1.0f) {
        m_volume = 1.0f;
    }
    else {
        m_volume = p_volume;
    }
}

// FUNCTION: GRACHTEN 0x004a3430
float MENullAudioManager::GetVolume()
{
    return m_volume;
}

// FUNCTION: GRACHTEN 0x004a3460
MENullAudioManager::~MENullAudioManager()
{
    DeleteSources();
}

// FUNCTION: GRACHTEN 0x004a34b0
MEListener* MENullAudioManager::GetListener()
{
    if (m_listener == NULL) {
        m_listener = new MENullListener;
    }
    return m_listener;
}

// FUNCTION: GRACHTEN 0x004a34e0
ME3DAudioSource* MENullAudioManager::Create3DSource(const char* p_name, MEObject* p_object)
{
    return new MENull3DAudioSource(p_name, p_object);
}

// FUNCTION: GRACHTEN 0x004a3580
ME3DAudioSource* MENullAudioManager::Clone3DSource(ME3DAudioSource* p_source, MEObject* p_object)
{
    MENull3DAudioSource* source = dynamic_cast<MENull3DAudioSource*>(p_source);
    if (source != NULL) {
        return new MENull3DAudioSource(source, p_object);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004a3620
MEStereoAudioSource* MENullAudioManager::CreateStereoSource(const char* p_name, MEObject* p_object, bool p_streamed)
{
    return new MENullStereoAudioSource(p_name, p_object);
}

// FUNCTION: GRACHTEN 0x004a3690
MEStereoAudioSource* MENullAudioManager::CloneStereoSource(MEStereoAudioSource* p_source, MEObject* p_object)
{
    MENullStereoAudioSource* source = dynamic_cast<MENullStereoAudioSource*>(p_source);
    if (source != NULL) {
        return new MENullStereoAudioSource(source, p_object);
    }
    return NULL;
}
