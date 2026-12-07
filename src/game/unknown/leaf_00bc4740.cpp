/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object00b89eb0.h"

/* derived names: a target of the pass below: the surface at +0x30 that
 * FUN_0130b300 hands the context */
struct Target00bc4740 { /* derived name */
    u8 unknown0[0x30];
    void *surface; /* +0x30 */
};

/* derived names: the texture holder at +0x58 of the pass */
struct Texture00bc4740 { /* derived name */
    u8 unknown0[0x48];
    void *texture; /* +0x48 */
};

/* derived names: the object at +0x3a8 or +0x3b0 of the renderer that
 * FUN_00b9ced0 hands the renderer's context to: a depth target at +0x20, a
 * source target at +0x28 (none when null) and the texture holder at +0x58 */
struct Pass00bc4740 { /* derived name */
    u8 unknown0[0x20];
    Target00bc4740 *depth;  /* +0x20 */
    Target00bc4740 *source; /* +0x28 */
    u8 unknown30[0x28];
    Texture00bc4740 *texture; /* +0x58 */
};

/* derived names: a target's surface made ready on the context (0x130b300,
 * not written); the context's draw of `count` vertices from `start`
 * (leaf_00bb4080.cpp, leaf_00e5ab20.cpp) */
void FUN_0130b300(JsDeviceContext *context, void *surface);
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived names: with a source target, a draw of three vertices into the
 * depth target alone (no render target), the renderer's states, its first
 * blend state with every factor 1 on the renderer's own context, its two
 * references and the pass's texture at the context's +0x980, cleared after
 * it with the targets; then the depth target's surface made ready */
// NONMATCHING: 556 bytes against 552 (single unit, 2 compiles, round 1443D): the class of
// leaf_00e5ab20.cpp: the base reads D_5835fb0 once before the states and again only on the path
// through Release (0xbc4891), never after the context's stores; here it is an undefined external read
// again before the blend state, +0x3bf0 and +0x838. Left besides: the depth target's address taken as
// `r14 + 0x20` on both paths into the last call here (`add r14, 0x20`), `mov rax, [r14+0x20]` in the base
void FUN_00bc4740(Pass00bc4740 *pass, JsDeviceContext *context)
{
    if (pass->source) {
        FUN_0130b300(context, pass->source->surface);
        context->setState46c8(D_5835fb0->state3bc8);
        const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
        D_5835fb0->context->setBlendState(D_5835fb0->blendStates[0], factor, 0xffffffff);
        context->setState46e0(D_5835fb0->state3bf0, 0);
        context->setShader68(0);
        context->setTopology(4);
        context->setRenderTargets(0, 0, pass->depth);
        context->setUnknown4698(D_5835fb0->target838);
        context->setUnknown4690(D_5835fb0->targete48);
        context->setUnknown980(pass->texture->texture);
        FUN_01312480(context, 3, 0);
        context->setUnknown980(0);
        context->setRenderTargets(0, 0, 0);
    }
    FUN_0130b300(context, pass->depth->surface);
}
