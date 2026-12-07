/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: the target FUN_00bb0f30 draws into: its view at +0x50
 * (the callers hand the same +0x50 to FUN_0130e040 first) */
struct Target00bb0f30 { /* derived name */
    u8 unknown0[0x50];
    void *view; /* +0x50 */
};

/* derived names: the renderer (the object at 0x5835fb0, written out in
 * leaf_00e5ab20.cpp) as FUN_00bb0f30 reads it: its device context at
 * +0x2d8, two targets (+0x7b8, +0xc18), the states it sets at +0x3bc0 and
 * +0x3c38, its blend states from +0x3c78 with the mode at +0x43d0
 * choosing one, two shaders (+0x3d38, +0x3fe8) and the pointer at +0x4180 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x7b8 - 0x2e0];
    JsUnknown *target7b8; /* +0x7b8 */
    u8 unknown7c0[0xc18 - 0x7c0];
    JsUnknown *targetc18; /* +0xc18 */
    u8 unknownc20[0x3bc0 - 0xc20];
    void *state3bc0; /* +0x3bc0 */
    u8 unknown3bc8[0x3c38 - 0x3bc8];
    void *state3c38; /* +0x3c38 */
    u8 unknown3c40[0x3c78 - 0x3c40];
    JsUnknown *blendStates[24]; /* +0x3c78 */
    void *shader3d38;           /* +0x3d38 */
    u8 unknown3d40[0x3fe8 - 0x3d40];
    void *shader3fe8; /* +0x3fe8 */
    u8 unknown3ff0[0x4180 - 0x3ff0];
    void *unknown4180; /* +0x4180 */
    u8 unknown4188[0x43d0 - 0x4188];
    u32 mode; /* +0x43d0 */
};

/* derived name: the context's draw of `count` vertices from `start`
 * (leaf_00e5ab20.cpp) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived names: when enabled (the callers' word at +0x334), a draw of
 * four vertices into the target's view with the depth target, the
 * renderer's states, the blend state of its mode with every factor 1, its
 * two shaders, the targets at +0x7b8 and +0xc18 and the texture with the
 * pointer at +0x4180 at the context's +0x980, all of those cleared after
 * it */
void FUN_00bb0f30(Object05835fb0 *renderer, Target00bb0f30 *target, void *depth, void *texture,
                  int enabled) /* derived name */
{
    if (!enabled)
        return;
    void *view = target->view; /* derived name */
    const u32 mode = renderer->mode;
    renderer->context->setRenderTargets(1, &view, depth);
    renderer->context->setState46c8(renderer->state3bc0);
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    renderer->context->setBlendState(renderer->blendStates[mode + 8], factor, 0xffffffff);
    renderer->context->setState46e0(renderer->state3c38, 0x80);
    renderer->context->setShader70(renderer->shader3fe8, 0x10, 0);
    renderer->context->setShader68(renderer->shader3d38);
    renderer->context->setTopology(5);
    renderer->context->setUnknown4698(renderer->target7b8);
    renderer->context->setUnknown4690(renderer->targetc18);
    renderer->context->setUnknown980(texture, renderer->unknown4180);
    FUN_01312480(renderer->context, 4, 0);
    renderer->context->clearUnknown980();
}
