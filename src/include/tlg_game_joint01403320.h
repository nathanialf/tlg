/* src/include/tlg_game_joint01403320.h: the two functions FUN_01403320 and
 * its copies call to turn a frame toward a point. Every name here is
 * derived. */
#ifndef TLG_GAME_JOINT01403320_H
#define TLG_GAME_JOINT01403320_H

#include "tlg_math.h"
#include "tlg_game_frame.h"
#include "tlg_game_vector.h"

/* The frames FUN_01403320 turns are Frame016c1128 (tlg_game_frame.h): a
 * position at +0x0 read as floats (`vsubss xmm0, xmm0, [r13+rbx]` at
 * 0x140338e) and a rotation at +0x10 handed to FUN_01353470 (0x140334d), 32
 * bytes each; FUN_01402e30 hands it an entry's Frame016c1128 frames. */

/* derived name: a position handed over by value: a copy of its own, made
 * whole (one aligned 16-byte move into the caller's slot, from a parameter
 * too: `vmovaps xmm0, [r14]` at 0x13ff837, where Float4A's lane by lane copy
 * is two 64-bit loads split into four stores) */
struct Position01403320 : Float4A { /* derived name */

    Position01403320(const Float4A &o)
    {
        Float4A::operator=(o);
    }

    Position01403320(const Position01403320 &o)
    {
        Float4A::operator=(o);
    }
};

/* derived names: a frame of an array turned toward a point: the copies the
 * track classes call (leaf_<address>.cpp each) */
void FUN_01403320(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_01411710(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_01413ca0(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_0141ba60(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_014341e0(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_01444400(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_01455d80(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_014621a0(Frame016c1128 *frames, unsigned index, Position01403320 target);
void FUN_0146f6d0(Frame016c1128 *frames, unsigned index, Position01403320 target);

void FUN_01401f60(void *out, const void *from, const Float4 &to); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn); /* derived name: the product, in place */

#endif
