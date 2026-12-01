#ifndef PICKUPCONTROL_H
#define PICKUPCONTROL_H

#include "engine/audio/meaudio.h"
#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004ee2c4
class CPickUpControl : public MEModelControl {
public:
    CPickUpControl(const METransform& p_matrix, int p_type);
    // FUNCTION: GRACHTEN 0x00463e50
    // CPickUpControl::`scalar deleting destructor'
    virtual ~CPickUpControl();

    int m_type;                       // 0xb8, name guessed: 0 turbo, 1 torpedo, 2 missile, 3 mines, 4 spring, 5 random
    undefined m_unk0xbc[0x04];        // 0xbc
    MEStereoAudioSource* m_unk0xc0;   // 0xc0, the pick-up sound; deleted by the destructor
    undefined4 m_unk0xc4;             // 0xc4
};

#endif // PICKUPCONTROL_H
