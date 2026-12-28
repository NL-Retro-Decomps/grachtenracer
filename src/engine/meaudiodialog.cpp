/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <afxwin.h>

#include "engine/medialog.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "game/sound.h"

// FUNCTION: GRACHTEN 0x004a1160
MEAudioDialog::MEAudioDialog(int p_track, const char* p_testSound, HWND p_parent, int p_devices) :
    MEDialog(p_parent, 300, 335, g_stringTable.GetString(200)), m_testSound(NULL)
{
    CWaitCursor wait;
    m_track = p_track;
    m_testSoundFile = p_testSound;
    std::vector<MEAudioDialogEntry>* entries = &m_entries;
    if (p_devices & 1) {
        entries->push_back(MEAudioDialogEntry(g_stringTable.GetString(205), 0));
    }
    if (p_devices & 2) {
        entries->push_back(MEAudioDialogEntry(g_stringTable.GetString(206), 1));
    }
    CreateLabel(0x3e8, 15, 15, 270, 18, false, g_stringTable.GetString(201));
    CreateComboBox(0x3e9, 15, 33, 270, 100);
    {
        std::vector<const char*> names;
        for (std::vector<MEAudioDialogEntry>::iterator it = entries->begin(); it != entries->end(); it++) {
            names.push_back(it->m_name);
        }
        FillComboBox(0x3e9, names);
    }
    CreateLabel(0x3ea, 15, 63, 270, 18, false, g_stringTable.GetString(202));
    CreateSlider(0x3eb, 15, 81, 270, 30);
    CreateLabel(0x3ec, 15, 111, 270, 18, true, "x");
    SetupSlider(0x3eb, 4, 64, 1);
    CreateLabel(0x3ed, 15, 129, 270, 18, false, g_stringTable.GetString(203));
    CreateSlider(0x3ee, 15, 147, 270, 30);
    CreateLabel(0x3ef, 15, 177, 270, 18, true, "x");
    SetupSlider(0x3ee, 0, 100, 10);
    CreateLabel(0x3f0, 15, 195, 270, 18, false, g_stringTable.GetString(204));
    CreateSlider(0x3f1, 15, 213, 270, 30);
    CreateLabel(0x3f2, 15, 243, 270, 18, true, "x");
    SetupSlider(0x3f1, 0, 100, 10);
    CreateButton(0x3f3, 15, 276, 80, 20, g_stringTable.GetString(0));
    CreateButton(0x3f4, 205, 276, 80, 20, g_stringTable.GetString(1));
}

// FUNCTION: GRACHTEN 0x004a1550
MEAudioDialog::~MEAudioDialog()
{
    delete m_testSound;
    m_testSound = NULL;
    MEDeleteAudioManager();
}

// FUNCTION: GRACHTEN 0x004a1610
void MEAudioDialog::OnComboBox(int p_id)
{
    m_config.m_driver = m_entries[GetComboSelection(0x3e9)].m_driver;
    m_config.m_voices = GetSliderPos(0x3eb);
    m_config.m_musicVolume = GetSliderPos(0x3ee) * 0.01f;
    m_config.m_effectsVolume = GetSliderPos(0x3f1) * 0.01f;
    if (p_id == 0x3e9) {
        bool silent = m_entries[GetComboSelection(0x3e9)].m_driver == 0;
        EnableItem(0x3eb, !silent);
        EnableItem(0x3ec, !silent);
        EnableItem(0x3f1, !silent);
        EnableItem(0x3f2, !silent);
        delete m_testSound;
        m_testSound = NULL;
        MEDeleteAudioManager();
        m_config.CreateManager(m_hwnd, NULL);
    }
}

// A slider moved: shows its value under it, sets the CD volume for slider
// 0x3ee, and plays the test sound at the volume of slider 0x3f1.
// FUNCTION: GRACHTEN 0x004a1710
void MEAudioDialog::OnSlider(int p_id)
{
    CString text;
    const MEAudioDialogEntry* entries = m_entries.begin();
    m_config.m_driver = entries[GetComboSelection(0x3e9)].m_driver;
    m_config.m_voices = GetSliderPos(0x3eb);
    m_config.m_musicVolume = GetSliderPos(0x3ee) * 0.01f;
    m_config.m_effectsVolume = GetSliderPos(0x3f1) * 0.01f;
    switch (p_id) {
    case 0x3eb:
        text.Format(g_stringTable.GetString(208), GetSliderPos(0x3eb));
        SetItemText(0x3ec, text);
        break;
    case 0x3ee:
        text.Format(g_stringTable.GetString(207), GetSliderPos(0x3ee));
        SetItemText(0x3ef, text);
        MESetVolume(2, m_config.m_musicVolume);
        break;
    case 0x3f1:
        text.Format(g_stringTable.GetString(207), GetSliderPos(0x3f1));
        SetItemText(0x3f2, text);
        if (!g_audioManager) {
            HWND hwnd = m_hwnd;
            m_config.CreateManager(hwnd, NULL);
        }
        if (!m_testSound || !m_testSound->IsPlaying()) {
            delete m_testSound;
            m_testSound = NULL;
            m_testSound = g_audioManager->GetStereoSource(m_testSoundFile, NULL, false);
            m_testSound->Play(false);
        }
        g_audioManager->SetVolume(m_config.m_effectsVolume);
        break;
    }
}

// FUNCTION: GRACHTEN 0x004a1920
void MEAudioDialog::OnButton(int p_id)
{
    switch (p_id) {
    case 0x3f3:
        m_config.m_driver = m_entries[GetComboSelection(0x3e9)].m_driver;
        m_config.m_voices = GetSliderPos(0x3eb);
        m_config.m_musicVolume = GetSliderPos(0x3ee) * 0.01f;
        m_config.m_effectsVolume = GetSliderPos(0x3f1) * 0.01f;
        End(1);
        break;
    case 0x3f4:
        End(0);
        break;
    }
}

// Plays the CD track while the dialog is open, so the volume can be tried,
// and puts the mixer's CD line back afterwards.
// FUNCTION: GRACHTEN 0x004a19b0
int MEAudioDialog::Run()
{
    float volume = MEGetVolume(2);
    bool muted = MEIsMuted(2);
    {
        CWaitCursor wait;
        MEDeleteAudioManager();
        MESetVolume(2, m_config.m_musicVolume);
        MESetMuted(2, false);
        m_music.Load(m_track);
        m_music.Play();
        SetComboSelection(0x3e9, 0);
        for (unsigned int i = 0; i < m_entries.size(); i++) {
            if (m_entries[i].m_driver == m_config.m_driver) {
                SetComboSelection(0x3e9, i);
                break;
            }
        }
        SetSliderPos(0x3eb, m_config.m_voices);
        SetSliderPos(0x3ee, m_config.m_musicVolume * 100.0f);
        SetSliderPos(0x3f1, m_config.m_effectsVolume * 100.0f);
        OnComboBox(0x3e9);
        OnSlider(0x3eb);
        OnSlider(0x3ee);
        OnSlider(0x3f1);
    }
    int result = MEDialog::Run();
    {
        CWaitCursor wait;
        m_music.Stop();
        MESetVolume(2, volume);
        MESetMuted(2, muted);
    }
    return result;
}
