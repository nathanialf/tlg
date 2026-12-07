/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: the renderer (the object at 0x5835fb0) as FUN_00bc2620
 * reads it: its device context at +0x2d8, the targets at +0x838, +0xde8 and
 * +0xe78, the states at +0x3bc8 and +0x3be8, its blend states from +0x3c78
 * and the render target view FUN_00bc2400 makes at +0x4048
 * (RendererDev_Setup.cpp) */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x838 - 0x2e0];
    JsUnknown *target838; /* +0x838 */
    u8 unknown840[0xde8 - 0x840];
    JsUnknown *targetde8; /* +0xde8 */
    u8 unknowndf0[0xe78 - 0xdf0];
    JsUnknown *targete78; /* +0xe78 */
    u8 unknowne80[0x3bc8 - 0xe80];
    void *state3bc8; /* +0x3bc8 */
    u8 unknown3bd0[0x3be8 - 0x3bd0];
    void *state3be8; /* +0x3be8 */
    u8 unknown3bf0[0x3c78 - 0x3bf0];
    JsUnknown *blendStates[24]; /* +0x3c78 */
    u8 unknown3d38[0x4048 - 0x3d38];
    void *targetView; /* +0x4048 */
};

/* derived names: what FUN_00bc2620 draws from: its size, a kind (1 picks
 * the renderer's +0xde8) and the texture it reads; the rest is not traced */
struct Source00bc2620 { /* derived name */
    u8 unknown0[0x2c];
    u32 width;  /* +0x2c */
    u32 height; /* +0x30 */
    u8 unknown34[0x3c - 0x34];
    int kind; /* +0x3c */
    u8 unknown40[0x48 - 0x40];
    void *texture; /* +0x48 */
};

/* RendererDev_Setup.cpp */
void FUN_00bc2400(Object05835fb0 *renderer, u32 width, u32 height);
/* derived name: the context's draw of `count` vertices from `start`
 * (leaf_00e5ab20.cpp) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived names: the source's texture drawn (three vertices) into the
 * renderer's target made at the source's size, with the renderer's states,
 * its first blend state with every factor 1, the targets at +0x838 and
 * +0xde8 or +0xe78, and bits 16 to 21 of the context's +0x46a8 set to 8
 * around the draw */
// NONMATCHING: 3 compiles, 2 places: the target for +0x4690 picked by address and loaded once
// (the base loads it in each arm: if/else and a default with an override give the same picked
// address, so the two fields are likely of different types), and the texture at +0x48 loaded
// after the context, where the base loads it first
void FUN_00bc2620(Object05835fb0 *renderer, Source00bc2620 *source) /* derived name */
{
    const u32 width = source->width;
    const u32 height = source->height;
    FUN_00bc2400(renderer, width, height);
    renderer->context->setState46c8(renderer->state3bc8);
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    renderer->context->setBlendState(renderer->blendStates[0], factor, 0xffffffff);
    renderer->context->setState46e0(renderer->state3be8, 0);
    renderer->context->setShader68(0);
    renderer->context->setTopology(5);
    void *targets[4] = {renderer->targetView, 0, 0, 0};
    renderer->context->setRenderTargets(4, targets, 0);
    const JsViewport viewport = {0.0f, 0.0f, float(width), float(height), 0.0f, 1.0f};
    renderer->context->setViewports(1, &viewport);
    renderer->context->setUnknown4698(renderer->target838);
    renderer->context->setUnknown4690(source->kind == 1 ? renderer->targetde8
                                                        : renderer->targete78);
    renderer->context->setUnknown46a8(8);
    renderer->context->setUnknown980(source->texture);
    FUN_01312480(renderer->context, 3, 0);
    renderer->context->setUnknown980(0);
    renderer->context->setUnknown46a8(0);
}
