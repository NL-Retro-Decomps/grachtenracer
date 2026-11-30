#include "engine/menavigator.h"
#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MENavigator, 0x0c)

// FUNCTION: GRACHTEN 0x004a8b00
MENavigator::MENavigator(MEControl* p_control) : m_control(p_control), m_world(g_world)
{
    if (m_world) {
        m_world->AddNavigator(this);
    }
    if (p_control) {
        p_control->VTable0x38(this);
    }
}

// FUNCTION: GRACHTEN 0x004a8b90
void MENavigator::Attach()
{
    if (!m_world) {
        m_world = g_world;
        if (m_world) {
            m_world->AddNavigator(this);
        }
    }
}

// FUNCTION: GRACHTEN 0x004a8bb0
void MENavigator::Detach()
{
    m_world = NULL;
}
