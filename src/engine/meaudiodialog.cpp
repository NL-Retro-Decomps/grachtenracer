#include <afxwin.h>

#include "engine/medialog.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "game/sound.h"

// 96.80%: the original keeps &m_entries in a register from its constructor
// on and walks the names loop through it; ours reloads it from this.
// FUNCTION: GRACHTEN 0x004a1160
MEAudioDialog::MEAudioDialog(int p_track, const char* p_testSound, HWND p_parent, int p_devices) :
    MEDialog(p_parent, 300, 335, g_stringTable.GetString(200)), m_unk0x48(NULL)
{
    CWaitCursor wait; // name guessed
    m_unk0x34 = p_track;
    m_unk0x38 = p_testSound;
    if (p_devices & 1) {
        m_entries.push_back(MEAudioDialogEntry(g_stringTable.GetString(205), 0));
    }
    if (p_devices & 2) {
        m_entries.push_back(MEAudioDialogEntry(g_stringTable.GetString(206), 1));
    }
    CreateLabel(0x3e8, 15, 15, 270, 18, false, g_stringTable.GetString(201));
    CreateComboBox(0x3e9, 15, 33, 270, 100);
    {
        std::vector<const char*> names; // name guessed
        for (std::vector<MEAudioDialogEntry>::iterator it = m_entries.begin(); it != m_entries.end(); it++) {
            names.push_back(it->m_unk0x00);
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
    delete m_unk0x48;
    m_unk0x48 = NULL;
    MEDeleteAudioManager();
}

// FUNCTION: GRACHTEN 0x004a1610
void MEAudioDialog::VTable0x08(int p_id)
{
    m_config.m_unk0x00 = m_entries[GetComboSelection(0x3e9)].m_unk0x04;
    m_config.m_unk0x04 = GetSliderPos(0x3eb);
    m_config.m_unk0x08 = GetSliderPos(0x3ee) * 0.01f;
    m_config.m_unk0x0c = GetSliderPos(0x3f1) * 0.01f;
    if (p_id == 0x3e9) {
        bool silent = m_entries[GetComboSelection(0x3e9)].m_unk0x04 == 0; // name guessed
        EnableItem(0x3eb, !silent);
        EnableItem(0x3ec, !silent);
        EnableItem(0x3f1, !silent);
        EnableItem(0x3f2, !silent);
        delete m_unk0x48;
        m_unk0x48 = NULL;
        MEDeleteAudioManager();
        m_config.CreateManager(m_hwnd, NULL);
    }
}

// A slider moved: shows its value under it, sets the CD volume for slider
// 0x3ee, and plays the test sound at the volume of slider 0x3f1. names guessed
// Effective match: the original keeps the entries in ebx and &m_config in edi,
// ours the other way round. NULL comparisons, an if chain (64%) and an inline
// helper for the four config lines did not change it.
// FUNCTION: GRACHTEN 0x004a1710
void MEAudioDialog::VTable0x10(int p_id)
{
    CString text; // name guessed
    m_config.m_unk0x00 = m_entries[GetComboSelection(0x3e9)].m_unk0x04;
    m_config.m_unk0x04 = GetSliderPos(0x3eb);
    m_config.m_unk0x08 = GetSliderPos(0x3ee) * 0.01f;
    m_config.m_unk0x0c = GetSliderPos(0x3f1) * 0.01f;
    switch (p_id) {
    case 0x3eb:
        text.Format(g_stringTable.GetString(208), GetSliderPos(0x3eb));
        SetItemText(0x3ec, text);
        break;
    case 0x3ee:
        text.Format(g_stringTable.GetString(207), GetSliderPos(0x3ee));
        SetItemText(0x3ef, text);
        MESetVolume(2, m_config.m_unk0x08);
        break;
    case 0x3f1:
        text.Format(g_stringTable.GetString(207), GetSliderPos(0x3f1));
        SetItemText(0x3f2, text);
        if (!g_audioManager) {
            m_config.CreateManager(m_hwnd, NULL);
        }
        if (!m_unk0x48 || !m_unk0x48->IsPlaying()) {
            delete m_unk0x48;
            m_unk0x48 = NULL;
            m_unk0x48 = g_audioManager->GetStereoSource(m_unk0x38, NULL, false);
            m_unk0x48->VTable0x1c(false);
        }
        g_audioManager->SetVolume(m_config.m_unk0x0c);
        break;
    }
}

// FUNCTION: GRACHTEN 0x004a1920
void MEAudioDialog::VTable0x04(int p_id)
{
    switch (p_id) {
    case 0x3f3:
        m_config.m_unk0x00 = m_entries[GetComboSelection(0x3e9)].m_unk0x04;
        m_config.m_unk0x04 = GetSliderPos(0x3eb);
        m_config.m_unk0x08 = GetSliderPos(0x3ee) * 0.01f;
        m_config.m_unk0x0c = GetSliderPos(0x3f1) * 0.01f;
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
    float volume = MEGetVolume(2); // name guessed
    bool muted = MEIsMuted(2);     // name guessed
    {
        CWaitCursor wait; // name guessed
        MEDeleteAudioManager();
        MESetVolume(2, m_config.m_unk0x08);
        MESetMuted(2, false);
        m_music.Load(m_unk0x34);
        m_music.Play();
        SetComboSelection(0x3e9, 0);
        for (unsigned int i = 0; i < m_entries.size(); i++) {
            if (m_entries[i].m_unk0x04 == m_config.m_unk0x00) {
                SetComboSelection(0x3e9, i);
                break;
            }
        }
        SetSliderPos(0x3eb, m_config.m_unk0x04);
        SetSliderPos(0x3ee, m_config.m_unk0x08 * 100.0f);
        SetSliderPos(0x3f1, m_config.m_unk0x0c * 100.0f);
        VTable0x08(0x3e9);
        VTable0x10(0x3eb);
        VTable0x10(0x3ee);
        VTable0x10(0x3f1);
    }
    int result = MEDialog::Run(); // name guessed
    {
        CWaitCursor wait; // name guessed
        m_music.Stop();
        MESetVolume(2, volume);
        MESetMuted(2, muted);
    }
    return result;
}
