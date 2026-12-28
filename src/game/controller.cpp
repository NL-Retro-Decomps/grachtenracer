/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "aicontroller.h"
#include "engine/mecontrol.h"

// The controller starts without the boat it steers.
// FUNCTION: GRACHTEN 0x0045a020
CController::CController() : m_control(NULL) {}
