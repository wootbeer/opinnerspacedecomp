#version 450
#extension GL_GOOGLE_include_directive : require
// Bloom's bright pass: what is near white, the rest and the UI black.

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec2 v_uv;
layout(location = 0) out vec4 o_color;
layout(set = 2, binding = 0) uniform sampler2D u_texture;
#include "ui.glsl"

void main()
{
    vec3 c = texture(u_texture, v_uv).rgb;

    o_color = vec4(in_ui(v_uv) ? vec3(0.0) : c * smoothstep(0.6, 1.0, max(c.r, max(c.g, c.b))), 1.0);
}
