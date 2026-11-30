#include "engine/melight.h"
#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MELight, 0x14)

// FUNCTION: GRACHTEN 0x004a8a20
MELight::MELight(undefined4 p_a, undefined4 p_b, MEControl* p_control)
    : m_control(p_control), m_unk0x08(p_a), m_unk0x0c(p_b), m_world(g_world)
{
    if (m_world) {
        m_world->AddLight(this);
    }
}

// The original inlines this body into MELight's deleting destructor
// (0x004a8a60) but calls it from the lights' destructor. Here the deleting
// destructor calls it too.
// FUNCTION: GRACHTEN 0x004a8a90
MELight::~MELight()
{
    if (m_world) {
        m_world->RemoveLight(this);
    }
}

// FUNCTION: GRACHTEN 0x004a8ab0
void MELight::Attach()
{
    if (!m_world) {
        m_world = g_world;
        if (m_world) {
            m_world->AddLight(this);
        }
    }
}

// FUNCTION: GRACHTEN 0x004a8ad0
void MELight::Detach()
{
    m_world = NULL;
}
