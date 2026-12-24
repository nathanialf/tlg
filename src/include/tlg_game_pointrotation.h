/* src/include/tlg_game_pointrotation.h: a point turned by a rotation (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_POINTROTATION_H
#define TLG_GAME_POINTROTATION_H

#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a point turned by a rotation, written to its first argument as a whole point, its w the point's
 * (0x1343bc3: `mov eax, [rsi+0xc]`, stored at +0xc of the result). No value is handed back: the function never writes
 * rax, where a value's hidden pointer is left (0x136afe7 in FUN_0136afd0, 0x13d0203 in FUN_013d01e0) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q);

/* derived name; INFERRED: the same as a value. Of the callee's 695 calls in the base 315 give it a slot of their own,
 * read once behind the call (0x773e0b: the result's 16 bytes copied with `vmovaps`; 0x777c36: its x, y and z added):
 * a value's slot, and the callee hands none back */
inline Float4A turnedPoint(const Float4A &point, const Float4A &rotation)
{
    Float4A turned;
    FUN_01343bb0(&turned, point, rotation);
    return turned;
}

#endif
