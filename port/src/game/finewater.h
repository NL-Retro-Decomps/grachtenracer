/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef FINEWATER_H
#define FINEWATER_H

class CWaterControl;
class METransform;

// The water of the enhanced game. The original gives only the nearest 60 blocks waves, and the
// ones behind them are flat. Here all of them have waves, and the surface has more detail.
//
// The boats feel the same waves, so the blocks may not keep the new ones: they borrow them from
// a patch of water that goes on for ever, and give them back when they are drawn.
//
// It takes the place of the last part of CWaterControl::Draw, and gets what that has worked out:
// the cells as seen by the camera, how many steps the ripples make this frame, and how far the
// current step has run, out of 256.
void PortDrawFineWater(CWaterControl* p_water, const METransform& p_view, int p_steps, int p_phase);

#endif // FINEWATER_H
