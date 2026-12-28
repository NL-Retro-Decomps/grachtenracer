/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "meaudio.h"

#include "engine/meutil.h"
#include "engine/metransform.h"
#include "game/game.h"
#include "game/gameinfo.h" // the IFF reader

DECOMP_SIZE_ASSERT(MEAudioSetting, 0x0c)
DECOMP_SIZE_ASSERT(MEAudioManager, 0x38)
DECOMP_SIZE_ASSERT(MEAudioSource, 0x10)
DECOMP_SIZE_ASSERT(MEStereoAudioSource, 0x10)
DECOMP_SIZE_ASSERT(ME3DAudioSource, 0x10)
DECOMP_SIZE_ASSERT(MEListener, 0x04)

// GLOBAL: GRACHTEN 0x00522ae8
MEAudioManager* g_audioManager;

// The original compares against its own copies of the two IDs (0x00522aac
// and 0x00522a98, see iffids/ids_00473420.cpp); these are the shared ones.
extern MEIffID g_idAUSS;
extern MEIffID g_idITEM;

// Looks like the compiler's `scalar deleting destructor', but the destructor
// it calls stores no vtable pointer, so the class is not polymorphic. The
// shape is reproduced with an explicit helper and operator delete.
// FUNCTION: GRACHTEN 0x0041c420
void* MEAudioSetting::Delete(int p_flags)
{
    this->MEAudioSetting::~MEAudioSetting();
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: GRACHTEN 0x0042c9c0
void MEListener::SetVelocity(const MEVector3& p_velocity)
{
    SetVelocity(p_velocity.m_x, p_velocity.m_y, p_velocity.m_z);
}

// Reads the per-sound settings: an AUSS chunk with one ITEM per sound, each
// the sound's name and two values.
// FUNCTION: GRACHTEN 0x00473880
MEAudioManager::MEAudioManager(const char* p_configFile)
    : m_ready(true), m_listener(NULL), m_muted(false)
{
    if (p_configFile) {
        MEIFFReader reader(GetModulePath() + CString("\\") + p_configFile);
        if (reader.m_ok) {
            MEIFFReadChunk root(reader);
            if (root.m_isGroup && root.m_id.m_id == g_idAUSS.m_id) {
                while (root.NextChunk()) {
                    MEIFFReadChunk item(reader);
                    m_settings.push_back(MEAudioSetting());
                    MEAudioSetting& setting = m_settings.back();
                    if (!item.m_isGroup && item.m_id.m_id == g_idITEM.m_id) {
                        ReadIffString(reader, setting.m_name);
                        setting.m_name = MENormalizeName(setting.m_name);
                        ReadIffFloat(reader, &setting.m_distanceScale);
                        ReadIffFloat(reader, &setting.m_dopplerScale);
                    }
                    // The original calls 0x00465b90 twice here. Maybe two
                    // functions with the same body that the linker folded.
                    item.Close();
                    item.Close();
                }
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00473b40
MEAudioManager::~MEAudioManager()
{
    if (this == g_audioManager) {
        g_audioManager = NULL;
    }
}

// FUNCTION: GRACHTEN 0x00473be0
void MEAudioManager::DeleteSources()
{
    unsigned int i;
    for (i = 0; i < m_sources.size(); i++) {
        if (m_sources[i] != NULL && m_sources[i]->m_released) {
            delete m_sources[i];
            i--;
        }
    }

    if (m_sources.size() > 0) {
        MEDebugPrint("MEAudio::Warning MEAudiomanager has %d sources left on exit. Will be removed now\n", m_sources.size());
        while (m_sources.size() > 0) {
            MEDebugPrint("\tSource: %s\n", (const char*) m_sources[0]->GetName());
            delete m_sources[0];
        }
    }

    while (!m_sources.empty()) {
        delete m_sources.back();
        m_sources.back() = NULL;
        m_sources.pop_back();
    }

    if (m_listener != NULL) {
        MEDebugPrint("MEAudio::Warning: MEAudiomanager has listener on exit. Will be removed now\n");
    }
    delete m_listener;
    m_listener = NULL;
}

// FUNCTION: GRACHTEN 0x00473d40
void MEAudioManager::Update()
{
    m_updateTimer += g_game->m_frameTime;
    if (m_updateTimer > 66) {
        m_updateTimer = 0;
        Clear();

        unsigned int i;
        for (i = 0; i < m_sources.size(); i++) {
            if (m_sources[i] != NULL) {
                m_sources[i]->Update();
            }
        }

        Flush();

        for (i = 0; i < m_sources.size(); i++) {
            if (m_sources[i] != NULL && m_sources[i]->m_released && !m_sources[i]->IsPlaying()) {
                delete m_sources[i];
                i--;
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00473de0
void MEAudioManager::SetMute(bool p_mute)
{
    if (m_muted != p_mute) {
        m_muted = p_mute;
        if (p_mute) {
            m_volumeBeforeMute = GetVolume();
            SetVolume(0.0f);
        }
        else {
            SetVolume(m_volumeBeforeMute);
        }
    }
}

// Only Get3DSource reads these two settings. Keep the accessors here so the
// listener overload does not change the menu files' declaration counts.
static inline float GetDistanceScale(const MEAudioSetting& p_setting)
{
    return p_setting.m_distanceScale;
}

static inline float GetDopplerScale(const MEAudioSetting& p_setting)
{
    return p_setting.m_dopplerScale;
}

// FUNCTION: GRACHTEN 0x00473e20
ME3DAudioSource* MEAudioManager::Get3DSource(const char* p_name, MEObject* p_object)
{
    ME3DAudioSource* source = NULL;

    for (std::vector<MEAudioSource*>::iterator it = m_sources.begin(); it != m_sources.end(); it++) {
        ME3DAudioSource* match;
        if ((*it)->GetName() == MENormalizeName(p_name) && (match = dynamic_cast<ME3DAudioSource*>(*it)) != NULL) {
            source = Clone3DSource(match, p_object);
            break;
        }
    }

    if (source == NULL) {
        source = Create3DSource(p_name, p_object);
    }

    if (source != NULL) {
        for (std::vector<MEAudioSetting>::iterator s = m_settings.begin(); s != m_settings.end(); s++) {
            if (s->m_name == source->GetName()) {
                source->SetDistanceScale(GetDistanceScale(*s));
                source->SetDopplerScale(GetDopplerScale(*s));
                break;
            }
        }
    }

    return source;
}

// FUNCTION: GRACHTEN 0x00473fe0
MEStereoAudioSource* MEAudioManager::GetStereoSource(const char* p_name, MEObject* p_object, bool p_streamed)
{
    MEStereoAudioSource* source = NULL;

    for (std::vector<MEAudioSource*>::iterator it = m_sources.begin(); it != m_sources.end(); it++) {
        MEStereoAudioSource* match;
        if ((*it)->GetName() == MENormalizeName(p_name) && (match = dynamic_cast<MEStereoAudioSource*>(*it)) != NULL) {
            source = CloneStereoSource(match, p_object);
            break;
        }
    }

    if (source == NULL) {
        source = CreateStereoSource(p_name, p_object, p_streamed);
    }

    return source;
}

// FUNCTION: GRACHTEN 0x00474120
MEAudioSource::MEAudioSource(const char* p_name, MEObject* p_object)
    : m_object(p_object), m_name(p_name), m_released(false)
{
    m_name.MakeUpper();
    m_name.Replace('/', '\\');
    MEAudioManager* manager = g_audioManager;
    if (manager != NULL) {
        manager->m_sources.push_back(this);
    }
}

// FUNCTION: GRACHTEN 0x00474350
void MEAudioSource::Rewind()
{
    SetPlayTime(0);
}

// FUNCTION: GRACHTEN 0x00474380
MEAudioSource::MEAudioSource(MEAudioSource* p_source, MEObject* p_object)
    : m_object(p_object), m_name(p_source->GetName()), m_released(false)
{
    MEAudioManager* manager = g_audioManager;
    if (manager != NULL) {
        manager->m_sources.push_back(this);
    }
}

// FUNCTION: GRACHTEN 0x004745a0
MEAudioSource::~MEAudioSource()
{
    MEAudioManager* manager = g_audioManager;
    if (manager != NULL) {
        for (std::vector<MEAudioSource*>::iterator it = manager->m_sources.begin();
             it != manager->m_sources.end(); it++) {
            if (*it == this) {
                manager->m_sources.erase(it);
                break;
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00474610
bool MEAudioSource::SetName(const char* p_name)
{
    if (p_name != NULL) {
        m_name = MENormalizeName(p_name);
    }
    else {
        m_name = "";
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004746b0
void MEAudioSource::Release(bool p_keepObject)
{
    if (!p_keepObject) {
        Update();
        m_object = NULL;
    }
    m_released = true;
}

// FUNCTION: GRACHTEN 0x004746d0
void ME3DAudioSource::Update()
{
    if (m_object != NULL) {
        MEVector3 position = m_object->GetPosition();
        SetPosition(position.m_x, position.m_y, position.m_z);
        MEVector3 velocity = m_object->GetVelocity();
        SetVelocity(velocity.m_x, velocity.m_y, velocity.m_z);
    }
    else {
        MEVector3 position;
        GetPosition(position);
        SetPosition(position.m_x, position.m_y, position.m_z);
        SetVelocity(0.0f, 0.0f, 0.0f);
    }
}

// The listener's position from the transform's fourth column, and its
// orientation from the third and second columns.
// FUNCTION: GRACHTEN 0x00474780
void MEListener::UpdateFromTransform(const METransform& p_transform)
{
    MEVector3 position = p_transform.GetPosition();
    SetPosition(position.m_x, position.m_y, position.m_z);
    MEVector3 axisZ = p_transform.GetAxisZ();
    MEVector3 axisY(p_transform.m_values[1], p_transform.m_values[5], p_transform.m_values[9]);
    SetOrientation(axisZ.m_x, axisZ.m_y, axisZ.m_z, axisY.m_x, axisY.m_y, axisY.m_z);
}
