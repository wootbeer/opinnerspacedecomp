#version 450
#extension GL_GOOGLE_include_directive : require
// Bloom's glow, added over the picture: the blur times the colour
// (its strength), none on the UI.

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec2 v_uv;
layout(location = 0) out vec4 o_color;
layout(set = 2, binding = 0) uniform sampler2D u_texture;
#include "ui.glsl"

void main()
{
    o_color = in_ui(v_uv) ? vec4(0.0) : vec4(texture(u_texture, v_uv).rgb * v_color.rgb, 1.0);
}
