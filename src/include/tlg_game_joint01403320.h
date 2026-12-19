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

void FUN_01401f60(void *out, const void *from, const Float4 &to); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4A &turn); /* derived name: the product, in place */

#endif
