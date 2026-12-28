#version 450
/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */

// A corner of a face, moved to the screen. The fog is worked out per corner,
// as the Direct3D renderer of the original does.

layout(set = 1, binding = 0) uniform Transform {
    mat4 u_matrix;    // from the model to the screen
    vec4 u_depthRow;  // from the model to the distance in front of the camera
    vec4 u_fog;       // mode, start, end, density
};

layout(location = 0) in vec3 a_position;
layout(location = 1) in vec4 a_colour; // blue, green, red, alpha
layout(location = 2) in vec2 a_texCoord;

// centroid: with several samples a pixel, a corner of a shape would else read outside its
// part of the texture.
layout(location = 0) centroid out vec4 v_colour;
layout(location = 1) centroid out vec2 v_texCoord;
layout(location = 2) centroid out float v_clear; // 1 without fog, 0 when the fog hides it

void main()
{
    vec4 position = vec4(a_position, 1.0);
    gl_Position = u_matrix * position;
    v_colour = a_colour.bgra;
    v_texCoord = a_texCoord;

    float distance = dot(u_depthRow, position);
    float clear = 1.0;
    if (u_fog.x == 1.0) {
        clear = (u_fog.z - distance) / max(u_fog.z - u_fog.y, 0.0001);
    }
    else if (u_fog.x == 2.0) {
        clear = exp(-distance * u_fog.w);
    }
    else if (u_fog.x == 3.0) {
        clear = exp(-distance * u_fog.w * distance * u_fog.w);
    }
    v_clear = clamp(clear, 0.0, 1.0);
}
