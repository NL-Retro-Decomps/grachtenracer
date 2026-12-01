#include "boatcontrol.h"

#include "aicontroller.h"
#include "engine/mevector3.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520cf8
static MEVector3 g_unk0x520cf8 = MEVector3(0.0f, -0.4f, 3.4f);

// GLOBAL: GRACHTEN 0x00520ce8
static MEVector3 g_unk0x520ce8 = MEVector3(0.0f, -0.2f, 3.4f);

// GLOBAL: GRACHTEN 0x00520cd8
static MEVector3 g_unk0x520cd8 = MEVector3(0.0f, -0.5f, -2.5f);

// GLOBAL: GRACHTEN 0x00520cc8
static MEVector3 g_unk0x520cc8 = MEVector3(0.0f, -0.5f, 4.0f);

// STUB: GRACHTEN 0x00430be0
CBoatControl::CBoatControl(undefined4 p_a, undefined4 p_b)
{
    // TODO
}

// STUB: GRACHTEN 0x004311c0
CBoatControl::~CBoatControl()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00432ae0
void CBoatControl::SetController(CController* p_controller) // name guessed
{
    delete m_controller;
    m_controller = p_controller;
    if (p_controller) {
        p_controller->m_control = this;
        m_userControlled = dynamic_cast<CUserController*>(p_controller) != NULL;
    }
}
