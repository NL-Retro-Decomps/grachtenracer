#include "boatcontrol.h"

#include "aicontroller.h"
#include "game.h"
#include "gameinfo.h"
#include "engine/memath.h"
#include "engine/audio/meaudio.h"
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

// The speeds of a bump, in km/h. names guessed
// GLOBAL: GRACHTEN 0x004ed150
static const float g_softBumpSpeed = 7.5f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed154
static const float g_hardBumpSpeed = 15.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed158
static const float g_loudestBumpSpeed = 50.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed15c
static const float g_scrapeTime = 0.1f;

// GLOBAL: GRACHTEN 0x004ed160
static const float g_scrapeSpeed = 10.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed164
static const float g_loudestScrapeSpeed = 100.0f / 3.6f;

// The next of the bump sounds to play. names guessed
// GLOBAL: GRACHTEN 0x00520f20
unsigned int g_hardBumpIndex = 0;

// GLOBAL: GRACHTEN 0x00520f24
unsigned int g_softBumpIndex = 0;

// The boat hit something: p_hit's 0x0c is the normal. Fast into it plays one
// of the bump sounds, louder with the speed; along it plays the scrape.
// FUNCTION: GRACHTEN 0x004319f0
void CBoatControl::VTable0x10(const MEHit& p_hit, const MEVector3& p_velocity)
{
    float speed = -p_hit.m_unk0x0c.Dot(p_velocity); // name guessed
    if (speed > g_softBumpSpeed) {
        MEAudioSource* sound; // name guessed
        float volume;         // name guessed
        if (speed < g_hardBumpSpeed) {
#pragma inline_depth(0)
            if (m_softBumps.size() == 0) {
                return;
            }
#pragma inline_depth()
            g_softBumpIndex++;
            if (g_softBumpIndex >= m_softBumps.size()) {
                g_softBumpIndex = 0;
            }
            sound = m_softBumps[g_softBumpIndex];
            if (sound == NULL) {
                return;
            }
            volume = min(1.0f, ((speed - g_softBumpSpeed) / (g_hardBumpSpeed - g_softBumpSpeed) + 1.0f) * 0.5f);
        }
        else {
#pragma inline_depth(0)
            if (m_hardBumps.size() == 0) {
                return;
            }
#pragma inline_depth()
            g_hardBumpIndex++;
            if (g_hardBumpIndex >= m_hardBumps.size()) {
                g_hardBumpIndex = 0;
            }
            sound = m_hardBumps[g_hardBumpIndex];
            if (sound == NULL) {
                return;
            }
            volume = min(1.0f, ((speed - g_hardBumpSpeed) / (g_loudestBumpSpeed - g_hardBumpSpeed) + 1.0f) * 0.5f);
        }
        sound->VTable0x10(volume);
        sound->VTable0x24();
        sound->VTable0x2c();
        sound->VTable0x1c(false);
    }
    else {
        MEVector3 slide = p_hit.m_unk0x0c * speed + p_velocity; // name guessed
        float length = slide.Length();                            // name guessed
        if (length > g_scrapeSpeed) {
            m_scrape->VTable0x10(min(1.0f, (length - g_scrapeSpeed) / g_loudestScrapeSpeed));
            m_scrape->VTable0x1c(true);
            m_unk0xfc = g_scrapeTime;
        }
    }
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

// The exe keeps std::list<CBoatControlAnim>::clear (0x00433100) out of line,
// although no function in it calls clear; the game was built with a newer STL
// than VC6 SP4's. This unused call keeps the build emitting that copy until
// the day something of the boat's does clear it. It stays at 87.32%: the
// newer STL frees its heap-allocated sentinel node at the end, where VC6's
// embedded one heals itself, and the newer STL destroys the name with its own
// out-of-line std::string destructor. name guessed
#pragma inline_depth(0)
void FUN_anims_clear_holder(std::list<CBoatControlAnim>& p_list) // name guessed
{
    p_list.clear();
}
#pragma inline_depth()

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

// The boat's constructor (0x00430be0) inlines the m_anims list constructor,
// which calls std::list<CBoatControlAnim>::_Buynode (0x004331c0) out of line
// for the sentinel node, with both default arguments pushed as zero. Nothing
// in the decompiled code calls it yet; this unused call keeps the build
// emitting that copy. The derived class is only there so the protected member
// can be named. names guessed
struct CBoatAnimListHolder : std::list<CBoatControlAnim> { // name guessed
    void KeepNode(); // name guessed
};

#pragma inline_depth(0)
void CBoatAnimListHolder::KeepNode() // name guessed
{
    _Buynode();
}
#pragma inline_depth()
