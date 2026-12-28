/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef BOXLAYOUT_H
#define BOXLAYOUT_H

#include "textboxcontrol.h"

// Height divided by width, for vertical distances on screen. name guessed
static inline float ViewportHeightRatio(const RECT& p_viewport)
{
    return (float) (p_viewport.bottom - p_viewport.top) / (p_viewport.right - p_viewport.left);
}

// Size the border in viewport coordinates. name guessed
static inline void SetBoxBorder(CTextBoxControl* p_box, const RECT& p_viewport, float p_border)
{
    MEVector2 border;
    border.m_y = p_border / ViewportHeightRatio(p_viewport);
    border.m_x = p_border;
    p_box->m_border = border;
}

// name guessed
static inline void SetLineSpace(CTextBoxControl* p_box, float p_space)
{
    p_box->m_lineSpace = p_space;
}

// Copy the position as a vector. SetPosition copies each component separately.
// name guessed
static inline void PlaceBox(CTextBoxControl* p_box, const MEVector2& p_position)
{
    p_box->m_changed = true;
    p_box->m_position = p_position;
}

// The room the screen leaves beside a box. name guessed
static inline float RoomBeside(CTextBoxControl* p_box)
{
    return 1.0f - p_box->GetSize().m_x;
}

// VC6 evaluates the left margin first. Passing both margins in one call
// keeps the two GetSize results in separate slots. Copying the position
// as a vector sends both products through the stack here. The shared
// SetPosition copies the components separately for other callers.
// names guessed
static inline void CenterResults(CTextBoxControl* p_box, float p_top, float p_left)
{
    MEVector2 position;
    position.m_x = (p_left * 0.5f);
    position.m_y = p_top * 0.5f;
    PlaceBox(p_box, position);
}

#endif
