/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/memixer.h"
#include "engine/meutil.h"

DECOMP_SIZE_ASSERT(MEMixerLine, 0x158)

// The lines the game sets: the master volume (0x100b, see Open), the wave
// output and the CD. name guessed
// GLOBAL: GRACHTEN 0x0050ee68
DWORD g_mixerLines[] = {0x100b, MIXERLINE_COMPONENTTYPE_SRC_WAVEOUT, MIXERLINE_COMPONENTTYPE_SRC_COMPACTDISC};

// The original multiplies the size for new by 4 with lea into edx.
// FUNCTION: GRACHTEN 0x00471a40
bool MEMixerLine::Open(DWORD p_destination, DWORD p_source, DWORD p_controlType)
{
    Close();

    if (mixerOpen(&m_mixer, 0, 0, 0, 0) != MMSYSERR_NOERROR) {
        MEDebugPrint("MIXER: Could not open mixer device\n");
        return false;
    }

    MIXERCAPS caps;
    MIXERLINE* line = &m_line;
    int destination = -1;
    if (mixerGetDevCaps((UINT) m_mixer, &caps, sizeof(caps)) == MMSYSERR_NOERROR) {
        for (UINT i = 0; i < caps.cDestinations; i++) {
            line->cbStruct = sizeof(MIXERLINE);
            line->dwSource = 0;
            line->dwDestination = i;
            if (mixerGetLineInfo((HMIXEROBJ) m_mixer, line, MIXER_GETLINEINFOF_DESTINATION) != MMSYSERR_NOERROR) {
                break;
            }
            if (line->dwComponentType == p_destination) {
                destination = i;
                break;
            }
        }
    }
    if (destination == -1) {
        MEDebugPrint("MIXER: Destination line was not found\n");
        return false;
    }

    if (p_source != 0x100b) {
        int connections = line->cConnections;
        int source = -1;
        for (int j = 0; j < connections; j++) {
            line->cbStruct = sizeof(MIXERLINE);
            line->dwSource = j;
            if (mixerGetLineInfo((HMIXEROBJ) m_mixer, line, MIXER_GETLINEINFOF_SOURCE) != MMSYSERR_NOERROR) {
                break;
            }
            if (line->dwComponentType == p_source) {
                source = j;
                break;
            }
        }
        if (source == -1) {
            MEDebugPrint("MIXER: Source line was not found\n");
            return false;
        }
    }

    if (m_line.cControls == 0) {
        MEDebugPrint("MIXER: No controls available for this audio line\n");
        return false;
    }

    MIXERLINECONTROLS controls;
    controls.cbStruct = sizeof(controls);
    controls.dwLineID = m_line.dwLineID;
    controls.dwControlType = p_controlType;
    controls.cControls = 1;
    controls.cbmxctrl = sizeof(m_control);
    controls.pamxctrl = &m_control;
    if (mixerGetLineControls((HMIXEROBJ) m_mixer, &controls, MIXER_GETLINECONTROLSF_ONEBYTYPE) != MMSYSERR_NOERROR) {
        MEDebugPrint("MIXER: mixerGetLineControls failed\n");
        return false;
    }

    m_details.cbStruct = sizeof(m_details);
    m_details.dwControlID = m_control.dwControlID;
    m_details.cMultipleItems = m_control.cMultipleItems;
    if (m_control.fdwControl & MIXERCONTROL_CONTROLF_UNIFORM) {
        m_details.cChannels = 1;
    }
    else {
        m_details.cChannels = m_line.cChannels;
    }
    if (m_details.cChannels <= 0) {
        MEDebugPrint("MIXER: no channels found\n");
        return false;
    }

    switch (m_control.dwControlType & MIXERCONTROL_CT_UNITS_MASK) {
    case MIXERCONTROL_CT_UNITS_BOOLEAN:
    case MIXERCONTROL_CT_UNITS_SIGNED:
    case MIXERCONTROL_CT_UNITS_UNSIGNED:
    case MIXERCONTROL_CT_UNITS_DECIBELS:
    case MIXERCONTROL_CT_UNITS_PERCENT:
        break;
    default:
        MEDebugPrint("MIXER: Mixer uses unknown units\n");
        return false;
    }

    m_details.cbDetails = sizeof(DWORD);
    DWORD count = m_details.cChannels *
                  (m_control.fdwControl & MIXERCONTROL_CONTROLF_MULTIPLE ? m_control.cMultipleItems : 1); // name guessed
    m_details.paDetails = new DWORD[count];
    return true;
}

// FUNCTION: GRACHTEN 0x00471d10
float MEMixerLine::GetValue(int p_channel)
{
    if (mixerGetControlDetails((HMIXEROBJ) m_mixer, &m_details, MIXER_GETCONTROLDETAILSF_VALUE) != MMSYSERR_NOERROR) {
        MEDebugPrint("MIXER: mixerGetControlDetails failed\n");
        return 1.0f;
    }

    switch (m_control.dwControlType & MIXERCONTROL_CT_UNITS_MASK) {
    case MIXERCONTROL_CT_UNITS_BOOLEAN:
        if (((LONG*) m_details.paDetails)[p_channel]) {
            return 1.0f;
        }
        return 0.0f;
    case MIXERCONTROL_CT_UNITS_SIGNED:
    case MIXERCONTROL_CT_UNITS_PERCENT:
        return (float) (((LONG*) m_details.paDetails)[p_channel] - m_control.Bounds.lMinimum) /
               (m_control.Bounds.lMaximum - m_control.Bounds.lMinimum);
    case MIXERCONTROL_CT_UNITS_UNSIGNED:
    case MIXERCONTROL_CT_UNITS_DECIBELS:
        return (float) (((DWORD*) m_details.paDetails)[p_channel] - m_control.Bounds.dwMinimum) /
               (m_control.Bounds.dwMaximum - m_control.Bounds.dwMinimum);
    default:
        MEDebugPrint("MIXER: Mixer uses unknown units\n");
        return 1.0f;
    }
}

// FUNCTION: GRACHTEN 0x00471e40
void MEMixerLine::SetValue(int p_channel, float p_value)
{
    if (mixerGetControlDetails((HMIXEROBJ) m_mixer, &m_details, MIXER_GETCONTROLDETAILSF_VALUE) != MMSYSERR_NOERROR) {
        MEDebugPrint("MIXER: mixerGetControlDetails failed\n");
        return;
    }

    switch (m_control.dwControlType & MIXERCONTROL_CT_UNITS_MASK) {
    case MIXERCONTROL_CT_UNITS_BOOLEAN:
        ((LONG*) m_details.paDetails)[p_channel] = p_value > 0.5f ? 1 : 0;
        break;
    case MIXERCONTROL_CT_UNITS_SIGNED:
    case MIXERCONTROL_CT_UNITS_PERCENT:
        ((LONG*) m_details.paDetails)[p_channel] =
            (m_control.Bounds.lMaximum - m_control.Bounds.lMinimum) * p_value + m_control.Bounds.lMinimum;
        break;
    case MIXERCONTROL_CT_UNITS_UNSIGNED:
    case MIXERCONTROL_CT_UNITS_DECIBELS:
        ((DWORD*) m_details.paDetails)[p_channel] =
            (m_control.Bounds.dwMaximum - m_control.Bounds.dwMinimum) * p_value + m_control.Bounds.dwMinimum;
        break;
    default:
        MEDebugPrint("MIXER: Mixer uses unknown units\n");
        return;
    }

    if (mixerSetControlDetails((HMIXEROBJ) m_mixer, &m_details, MIXER_SETCONTROLDETAILSF_VALUE) != MMSYSERR_NOERROR) {
        MEDebugPrint("MIXER: mixerSetControlDetails failed\n");
    }
}

// FUNCTION: GRACHTEN 0x00471fa0
float MEGetVolume(int p_line)
{
    MEMixerLine mixer;
    if (!mixer.Open(MIXERLINE_COMPONENTTYPE_DST_SPEAKERS, g_mixerLines[p_line], MIXERCONTROL_CONTROLTYPE_VOLUME)) {
        return 1.0f;
    }
    float total = 0.0f;
    for (int i = 0; i < mixer.GetChannels(); i++) {
        total += mixer.GetValue(i);
    }
    return total / mixer.GetChannels();
}

// FUNCTION: GRACHTEN 0x00472100
void MESetVolume(int p_line, float p_volume)
{
    MEMixerLine mixer;
    if (!mixer.Open(MIXERLINE_COMPONENTTYPE_DST_SPEAKERS, g_mixerLines[p_line], MIXERCONTROL_CONTROLTYPE_VOLUME)) {
        return;
    }
    for (int i = 0; i < mixer.GetChannels(); i++) {
        mixer.SetValue(i, p_volume);
    }
}

// FUNCTION: GRACHTEN 0x004721f0
bool MEIsMuted(int p_line)
{
    MEMixerLine mixer;
    if (!mixer.Open(MIXERLINE_COMPONENTTYPE_DST_SPEAKERS, g_mixerLines[p_line], MIXERCONTROL_CONTROLTYPE_MUTE)) {
        return false;
    }
    return mixer.GetValue(0) > 0.5f;
}

// FUNCTION: GRACHTEN 0x004722f0
void MESetMuted(int p_line, bool p_muted)
{
    MEMixerLine mixer;
    if (!mixer.Open(MIXERLINE_COMPONENTTYPE_DST_SPEAKERS, g_mixerLines[p_line], MIXERCONTROL_CONTROLTYPE_MUTE)) {
        return;
    }
    mixer.SetValue(0, p_muted ? 1.0f : 0.0f);
}
