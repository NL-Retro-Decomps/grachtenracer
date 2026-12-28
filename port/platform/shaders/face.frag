#version 450
/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */

layout(set = 2, binding = 0) uniform sampler2D u_texture; // white for a face without one

layout(set = 3, binding = 0) uniform Material {
    vec4 u_fogColour;
    float u_alphaTest; // the least alpha that is drawn
};

layout(location = 0) centroid in vec4 v_colour;
layout(location = 1) centroid in vec2 v_texCoord;
layout(location = 2) centroid in float v_clear;

layout(location = 0) out vec4 o_colour;

void main()
{
    vec4 colour = texture(u_texture, v_texCoord) * v_colour;
    if (colour.a < u_alphaTest) {
        discard;
    }
    o_colour = vec4(mix(u_fogColour.rgb, colour.rgb, v_clear), colour.a);
}
