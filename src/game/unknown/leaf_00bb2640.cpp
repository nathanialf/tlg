/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"

/* derived names: the device context as far as read here: a flag at
 * +0x44c8, the command buffer at +0x47c0 and a 64-bit word at +0x130e0 */
struct Context00bb2640 { /* derived name */
    u8 unknown0[0x44c8];
    bool unknown44c8; /* +0x44c8 */
    u8 unknown44c9[0x47c0 - 0x44c9];
    CommandBuffer01496a80 commands; /* +0x47c0 */
    u8 unknown47e8[0x130e0 - 0x47e8];
    u64 unknown130e0; /* +0x130e0 */
};

/* derived name: a target whose 64-bit word at +0x60 the context takes */
struct Target00bb2640 { /* derived name */
    u8 unknown0[0x60];
    u64 unknown60; /* +0x60 */
};

struct Object00bb2640 { /* derived name */
    u8 unknown0[0x2d8];
    Context00bb2640 *context; /* +0x2d8 */
    u8 unknown2e0[0x8900 - 0x2e0];
    Target00bb2640 *targets[2]; /* +0x8900 */
};

extern int D_58b6178; /* derived name: the target chosen, 0 or 1 */

/* derived name: the context's value set from the float given (0.5 or -0.5 here) */
void FUN_00bb47a0(Context00bb2640 *context, float value); /* derived name */

/* derived name: with a first target, the chosen target's word given to the
 * context, the context registers 0x20d (2) and 0x2a6 (1) written and the
 * context's value set to 0.5 for target 1, -0.5 for target 0 */
// NONMATCHING: 312 bytes against the base's 308 (round 1027E, 1 compile): every instruction equal but the end: the base
// keeps `call FUN_00bb47a0` with the early return's epilogue shared after it, this build a sibling call (the call
// marked tail at the unit stage, CodeGenPrepare's return duplication). Lead: a local's address leaving the function at
// the unit stage (cookbook 6641), e.g. FUN_00bb47a0 taking the value as `const float &` and the link's argument
// promotion making it a register (its only other caller is FUN_00b9ced0, six calls). Round 1032E, read, nothing
// compiled: argument promotion runs in the unit pipeline only at -O3 (PassManagerBuilder.cpp:225) and needs local
// linkage (ArgumentPromotion.cpp:209), and the module never makes an external definition local
// (tools/game_module.py step 3a): the callee must be static beside FUN_00b9ced0 (0x12cbf bytes) or an inline
// definition, and with this as its only caller the link inlines it. Needs FUN_00b9ced0 written first.
void FUN_00bb2640(Object00bb2640 *self) /* derived name */
{
    if (!self->targets[0])
        return;
    Context00bb2640 *context = self->context;
    context->unknown130e0 = self->targets[D_58b6178]->unknown60;
    context->unknown44c8 = true;
    self->context->commands.setContextRegister(0x20d, 2);
    self->context->commands.setContextRegister(0x2a6, 1);
    FUN_00bb47a0(self->context, D_58b6178 ? 0.5f : -0.5f);
}
