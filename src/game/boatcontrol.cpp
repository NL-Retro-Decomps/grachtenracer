#include "boatcontrol.h"

#include "aicontroller.h"
#include "game.h"
#include "gameinfo.h"
#include "engine/memath.h"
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

// GLOBAL: GRACHTEN 0x00520cc4
static float g_unk0x520cc4 = sin(MEDegToRad(45.0f));

// GLOBAL: GRACHTEN 0x00520cc0
static float g_unk0x520cc0 = sin(3.1415927f * 0.2f);

// FUNCTION: GRACHTEN 0x00430b60
void ResetBoatCameraOffset() // name guessed
{
    g_unk0x520ce8.m_x = 0.0f;
    g_unk0x520ce8.m_y = -0.2f;
    g_unk0x520ce8.m_z = 3.4f;
}

// STUB: GRACHTEN 0x00430be0
CBoatControl::CBoatControl(undefined4 p_a, CController* p_b)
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

// FUNCTION: GRACHTEN 0x00432b30
void CBoatControl::FUN_00432b30(bool p_on)
{
    if (p_on && p_on != m_unk0x154) {
        m_unk0x158 = g_game->m_time;
    }
    m_unk0x154 = p_on;
}

// FUNCTION: GRACHTEN 0x00432b60
void CBoatControl::SetUnk0xd0(CBoatControlUnk0xd0* p_unk) // name guessed
{
    delete m_unk0xd0;
    m_unk0xd0 = p_unk;
}

// FUNCTION: GRACHTEN 0x00433330
void ReadVector(CGameInfoParams& p_params, MEVector3* p_out) // name guessed
{
    ReadParamValue(p_params, &p_out->m_x);
    ReadParamValue(p_params, &p_out->m_y);
    ReadParamValue(p_params, &p_out->m_z);
}

// FUNCTION: GRACHTEN 0x00433360
void WriteVector(CGameInfoParams& p_params, const MEVector3* p_vector) // name guessed
{
    WriteParamValue(p_params, p_vector->m_x);
    WriteParamValue(p_params, p_vector->m_y);
    WriteParamValue(p_params, p_vector->m_z);
}
