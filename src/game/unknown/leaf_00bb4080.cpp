/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: the renderer (the object at 0x5835fb0, written out in
 * leaf_00e5ab20.cpp) as FUN_00bb4080 and FUN_00bafc90 read it: its device
 * context at +0x2d8, three targets (+0x838, +0xe18, +0xe28), the states set
 * from +0x3bc8 and
 * +0x3bf0 and its blend states from +0x3c78 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x838 - 0x2e0];
    JsUnknown *target838; /* +0x838 */
    u8 unknown840[0xe18 - 0x840];
    JsUnknown *targete18; /* +0xe18 */
    u8 unknowne20[0x8];
    JsUnknown *targete28; /* +0xe28 */
    u8 unknowne30[0x3bc8 - 0xe30];
    void *state3bc8; /* +0x3bc8 */
    u8 unknown3bd0[0x3bf0 - 0x3bd0];
    void *state3bf0; /* +0x3bf0 */
    u8 unknown3bf8[0x3c78 - 0x3bf8];
    JsUnknown *blendStates[24]; /* +0x3c78 */
};

/* derived name: the context's draw of `count` vertices from `start`
 * (leaf_00e5ab20.cpp) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived names: a draw of three vertices into the depth target alone (one
 * render target, none given), a viewport of the size, the renderer's
 * states, its first blend state with every factor 1, the targets at +0x838
 * and +0xe28 and the texture at the context's +0x980, cleared after it */
void FUN_00bb4080(Object05835fb0 *renderer, void *depth, void *texture, u32 width,
                  u32 height) /* derived name */
{
    void *target = 0; /* derived name */
    renderer->context->setRenderTargets(1, &target, depth);
    const JsViewport viewport = {0.0f, 0.0f, float(width), float(height), 0.0f, 1.0f};
    renderer->context->setViewports(1, &viewport);
    renderer->context->setState46c8(renderer->state3bc8);
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    renderer->context->setBlendState(renderer->blendStates[0], factor, 0xffffffff);
    renderer->context->setState46e0(renderer->state3bf0, 0);
    renderer->context->setUnknown4698(renderer->target838);
    renderer->context->setUnknown4690(renderer->targete28);
    renderer->context->setUnknown980(texture);
    renderer->context->setShader68(0);
    renderer->context->setTopology(5);
    FUN_01312480(renderer->context, 3, 0);
    renderer->context->setUnknown980(0);
}

/* derived name: the renderer */
extern Object05835fb0 *D_5835fb0;

/* derived names: the same draw on a context of its own, square: a viewport
 * of the size, the renderer's states and its first blend state with every
 * factor 1 (set on the renderer's context), no render target, the depth
 * target, the targets at +0x838 and +0xe18, the texture at +0x980 cleared
 * after the draw */
void FUN_00bafc90(JsDeviceContext *context, u32 size, void *depth, void *texture) /* derived name */
{
    const JsViewport viewport = {0.0f, 0.0f, float(size), float(size), 0.0f, 1.0f};
    context->setViewports(1, &viewport);
    context->setState46c8(D_5835fb0->state3bc8);
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    D_5835fb0->context->setBlendState(D_5835fb0->blendStates[0], factor, 0xffffffff);
    context->setState46e0(D_5835fb0->state3bf0, 0);
    context->setShader68(0);
    context->setTopology(5);
    context->setRenderTargets(0, 0, depth);
    context->setUnknown4698(D_5835fb0->target838);
    context->setUnknown4690(D_5835fb0->targete18);
    context->setUnknown980(texture);
    FUN_01312480(context, 3, 0);
    context->setUnknown980(0);
}
