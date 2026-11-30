#version 450
// One direction of a 9-tap Gaussian blur (sigma about 2 texels) in five
// linear fetches.

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec2 v_uv;
layout(location = 0) out vec4 o_color;
layout(set = 2, binding = 0) uniform sampler2D u_texture;
layout(set = 3, binding = 0) uniform Blur {
    vec4 u_step;                // xy: one texel along the blur
};

void main()
{
    vec2 d1 = u_step.xy * 1.3846153846, d2 = u_step.xy * 3.2307692308;
    vec3 c = texture(u_texture, v_uv).rgb * 0.2270270270;

    c += (texture(u_texture, v_uv + d1).rgb + texture(u_texture, v_uv - d1).rgb) * 0.3162162162;
    c += (texture(u_texture, v_uv + d2).rgb + texture(u_texture, v_uv - d2).rgb) * 0.0702702703;
    o_color = vec4(c, 1.0);
}
