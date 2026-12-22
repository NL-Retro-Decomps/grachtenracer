#include "aicontroller.h"
#include "engine/mecontrol.h"

// The controller starts without the boat it steers.
// FUNCTION: GRACHTEN 0x0045a020
CController::CController() : m_control(NULL) {}
