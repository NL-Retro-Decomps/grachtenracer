#include "engine/medialog.h"
#include "engine/audio/meaudio.h"

// STUB: GRACHTEN 0x004a1160
MEAudioDialog::MEAudioDialog(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d) : MEDialog(0, 0, 0, 0)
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

// FUNCTION: GRACHTEN 0x004a1920
void MEAudioDialog::VTable0x04(int p_id)
{
    switch (p_id) {
    case 0x3f3:
        m_unk0x24 = m_entries[GetComboSelection(0x3e9)].m_unk0x04;
        m_unk0x28 = GetSliderPos(0x3eb);
        m_unk0x2c = GetSliderPos(0x3ee) * 0.01f;
        m_unk0x30 = GetSliderPos(0x3f1) * 0.01f;
        End(1);
        break;
    case 0x3f4:
        End(0);
        break;
    }
}
