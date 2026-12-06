/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jsdevicecontext.h"

/* derived names: the renderer (the object at 0x5835fb0): its device context
 * at +0x2c8 and the states, shaders and targets FUN_00e5ab20 draws with */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2d8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x868 - 0x2e0];
    JsUnknown *target868; /* +0x868 */
    u8 unknown870[0xf28 - 0x870];
    JsUnknown *targetf28; /* +0xf28 */
    u8 unknownf30[0x3c80 - 0xf30];
    JsUnknown *blendState3c80; /* +0x3c80 */
    u8 unknown3c88[0x3d38 - 0x3c88];
    void *shader3d38; /* +0x3d38 */
    u8 unknown3d40[0x3fe8 - 0x3d40];
    void *shader3fe8; /* +0x3fe8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: the chain FUN_00e5ab20 reads the pointer it hands the
 * context from (+0x2a0, then +0x28, then +0x48; not traced further) */
struct Inner00e5ab20 {
    u8 unknown0[0x48];
    void *value; /* +0x48 */
};

struct Middle00e5ab20 {
    u8 unknown0[0x28];
    Inner00e5ab20 *inner; /* +0x28 */
};

struct Pass00e5ab20 {
    u8 unknown0[0x2a0];
    Middle00e5ab20 *middle; /* +0x2a0 */
};

/* derived name: the context's draw of `count` vertices from `start` (the
 * target at +0x4698 checked first) */
void FUN_01312480(JsDeviceContext *self, u32 count, u32 start);

/* derived name: a full-screen pass: the blend state at +0x3c80 with a factor
 * of 1 and every sample, the shaders at +0x3fe8 and +0x3d38, the topology 5
 * (a strip), the pass's pointer, the targets at +0x868 and +0xf28, a draw of
 * four vertices, and the pointer cleared again */
// NONMATCHING: 414 bytes against 386 (round 1081S, single unit). The base never reloads D_5835fb0
// after the context's stores (it reads it again only on the path through Release and AddRef, at
// 0xe5ac26), so its alias analysis knew those stores cannot reach the variable: the link's
// GlobalsModRef on a variable the program defined and internalised, address never taken. Here
// D_5835fb0 is an undefined external, every store may alias it, and it is read again after each
// (`mov rax, [rip]` at +0x47). A local copy of the pointer instead keeps it in a callee-saved
// register (push r12, 384 bytes): the base re-reads the global after the calls. Everything else
// (the setters' stores, the two counted references, the draw) is in the base's order.
// Round 1085S: this source is equal (386 bytes) in a two-unit module with D_5835fb0 given internal
// linkage after llvm-link and one writer (scratch-archive/s1085/probe3.py --local); the gate's
// module keeps every unlisted definition external, so the row waits on that link-stage step.
void FUN_00e5ab20(Pass00e5ab20 *pass)
{
    JsDeviceContext *context = D_5835fb0->context;
    const float factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    context->setBlendState(D_5835fb0->blendState3c80, factor, 0xffffffff);
    D_5835fb0->context->setShader70(D_5835fb0->shader3fe8, 0x10, 0);
    D_5835fb0->context->setTopology(5);
    D_5835fb0->context->setShader68(D_5835fb0->shader3d38);
    context->setUnknown980(pass->middle->inner->value);
    context->setUnknown4698(D_5835fb0->target868);
    context->setUnknown4690(D_5835fb0->targetf28);
    FUN_01312480(context, 4, 0);
    context->setUnknown980(nullptr);
}
