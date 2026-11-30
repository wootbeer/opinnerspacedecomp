/* GPU effects on SDL 3.4's GPU renderer (effects.h).  The shaders are in
 * src/shaders, compiled by glslc into SPIR-V words at build time. */
#include "effects.h"

static const Uint32 bright_spv[] = {
#include "bright.frag.h"
};
static const Uint32 blur_spv[] = {
#include "blur.frag.h"
};

enum { BRIGHT, BLUR_X, BLUR_Y, PASSES };

static struct {
    SDL_Renderer *renderer;
    SDL_GPUShader *bright, *blur;
    SDL_GPURenderState *pass[PASSES];
    SDL_Texture *a, *b;         /* the bright pass and the blur, at half the picture's size */
    int w, h;
} fx;

int effects_possible(void)
{
    static int known, possible;

    if (!known) {
        possible = SDL_GPUSupportsShaderFormats(SDL_GPU_SHADERFORMAT_SPIRV, "vulkan");
        known = 1;
    }
    return possible;
}

static SDL_GPUShader *shader(SDL_GPUDevice *device, const Uint32 *code, size_t size, Uint32 uniforms)
{
    SDL_GPUShaderCreateInfo info;

    SDL_zero(info);
    info.code = (const Uint8 *)code;
    info.code_size = size;
    info.entrypoint = "main";
    info.format = SDL_GPU_SHADERFORMAT_SPIRV;
    info.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
    info.num_samplers = 1;
    info.num_uniform_buffers = uniforms;
    return SDL_CreateGPUShader(device, &info);
}

static SDL_GPURenderState *state(SDL_GPUShader *s)
{
    SDL_GPURenderStateCreateInfo info;

    SDL_zero(info);
    info.fragment_shader = s;
    return s ? SDL_CreateGPURenderState(fx.renderer, &info) : NULL;
}

SDL_Renderer *effects_open(SDL_Window *window)
{
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_GPUDevice *device;
    int i;

    SDL_SetStringProperty(props, SDL_PROP_RENDERER_CREATE_NAME_STRING, "gpu");
    SDL_SetPointerProperty(props, SDL_PROP_RENDERER_CREATE_WINDOW_POINTER, window);
    SDL_SetBooleanProperty(props, SDL_PROP_RENDERER_CREATE_GPU_SHADERS_SPIRV_BOOLEAN, true);
    fx.renderer = effects_possible() ? SDL_CreateRendererWithProperties(props) : NULL;
    SDL_DestroyProperties(props);
    device = fx.renderer ? SDL_GetGPURendererDevice(fx.renderer) : NULL;
    if (!device)
        return NULL;
    fx.bright = shader(device, bright_spv, sizeof bright_spv, 0);
    fx.blur = shader(device, blur_spv, sizeof blur_spv, 1);
    fx.pass[BRIGHT] = state(fx.bright);
    fx.pass[BLUR_X] = state(fx.blur);
    fx.pass[BLUR_Y] = state(fx.blur);
    for (i = 0; i < PASSES; i++)
        if (!fx.pass[i]) {
            SDL_Log("effects: %s", SDL_GetError());
            effects_close();
            SDL_DestroyRenderer(fx.renderer);
            return fx.renderer = NULL;
        }
    return fx.renderer;
}

void effects_close(void)
{
    SDL_GPUDevice *device = fx.renderer ? SDL_GetGPURendererDevice(fx.renderer) : NULL;
    int i;

    for (i = 0; i < PASSES; i++)
        SDL_DestroyGPURenderState(fx.pass[i]);
    if (device) {
        SDL_ReleaseGPUShader(device, fx.bright);
        SDL_ReleaseGPUShader(device, fx.blur);
    }
    SDL_DestroyTexture(fx.a);
    SDL_DestroyTexture(fx.b);
    SDL_zero(fx);
}

static SDL_Texture *target(int w, int h)
{
    SDL_Texture *t = SDL_CreateTexture(fx.renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, w, h);

    SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_NONE);
    return t;
}

/* The blur's textures for a picture of w x h. */
static int size_for(int w, int h)
{
    float x[4] = {0}, y[4] = {0};

    w = SDL_max(w / 2, 1);
    h = SDL_max(h / 2, 1);
    if (fx.a && fx.b && fx.w == w && fx.h == h)
        return 1;
    SDL_DestroyTexture(fx.a);
    SDL_DestroyTexture(fx.b);
    fx.a = target(w, h);
    fx.b = target(w, h);
    fx.w = w;
    fx.h = h;
    x[0] = 1.0f / w;
    y[1] = 1.0f / h;
    return fx.a && fx.b && SDL_SetGPURenderStateFragmentUniforms(fx.pass[BLUR_X], 0, x, sizeof x) &&
           SDL_SetGPURenderStateFragmentUniforms(fx.pass[BLUR_Y], 0, y, sizeof y);
}

static void pass(int which, SDL_Texture *from, SDL_Texture *to)
{
    SDL_SetRenderTarget(fx.renderer, to);
    SDL_SetGPURenderState(fx.renderer, fx.pass[which]);
    SDL_RenderTexture(fx.renderer, from, NULL, NULL);
}

void effects_bloom(SDL_Texture *pic, const SDL_FRect *dst, float strength)
{
    SDL_Texture *screen;
    SDL_BlendMode blend;

    if (!fx.renderer || strength <= 0 || !size_for(pic->w, pic->h))
        return;
    screen = SDL_GetRenderTarget(fx.renderer);
    SDL_GetTextureBlendMode(pic, &blend);
    SDL_SetTextureBlendMode(pic, SDL_BLENDMODE_NONE);
    SDL_SetTextureScaleMode(pic, SDL_SCALEMODE_LINEAR);
    pass(BRIGHT, pic, fx.a);
    pass(BLUR_X, fx.a, fx.b);
    pass(BLUR_Y, fx.b, fx.a);
    SDL_SetGPURenderState(fx.renderer, NULL);
    SDL_SetRenderTarget(fx.renderer, screen);
    SDL_SetTextureBlendMode(pic, blend);
    SDL_SetTextureBlendMode(fx.a, SDL_BLENDMODE_ADD);
    SDL_SetTextureColorModFloat(fx.a, strength, strength, strength);
    SDL_RenderTexture(fx.renderer, fx.a, NULL, dst);
    SDL_SetTextureBlendMode(fx.a, SDL_BLENDMODE_NONE);
}
