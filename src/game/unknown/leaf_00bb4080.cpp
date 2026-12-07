/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: the renderer (the object at 0x5835fb0, written out in
 * leaf_00e5ab20.cpp) as FUN_00bb4080 reads it: its device context at
 * +0x2d8, two targets (+0x838, +0xe28), the states it sets at +0x3bc8 and
 * +0x3bf0 and its blend states from +0x3c78 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x838 - 0x2e0];
    JsUnknown *target838; /* +0x838 */
    u8 unknown840[0xe28 - 0x840];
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
