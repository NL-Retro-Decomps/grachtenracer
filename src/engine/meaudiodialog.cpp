#include "engine/medialog.h"
#include "engine/audio/meaudio.h"

// STUB: GRACHTEN 0x004a1160
MEAudioDialog::MEAudioDialog(undefined4 p_a, const char* p_testSound, HWND p_parent, undefined4 p_d) : MEDialog(0, 0, 0, 0)
{
    // TODO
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

// STUB: GRACHTEN 0x004a19b0
int MEAudioDialog::Run()
{
    // TODO
    return 0;
}
