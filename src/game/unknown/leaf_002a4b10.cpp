/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_hks.h"
#include "tlg_math.h"

/* derived names: a reader of the frame's arguments for FUN_00c8edb0 (as
 * leaf_002a50a0.cpp's), its index the argument's offset from the first
 * less the count of arguments. */
struct ArgumentReader00c8edb0 { /* derived name */

    ArgumentReader00c8edb0(lua_State *state_, int argument)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

void FUN_00c8edb0(ArgumentReader00c8edb0 *reader, Float4A *vector); /* derived name */

/* derived names: a script C function beside "Ai2GetDistanceXZ"
 * (leaf_002a50a0.cpp): reads its first two arguments as vectors
 * (FUN_00c8edb0) and pushes the angle between them in degrees (acosf of the
 * dot product of the two made unit, each scale 0 for a length within
 * 1e-10, clamped to [-1, 1]); returns 1. */
// NONMATCHING: 84/100, 437 bytes for 439 (two compiles): (a) the first squared length is
// rewritten (x*x + z*z) + y*y by the MachineCombiner where the base keeps (y*y + x*x) + z*z
// (cookbook 3265's class; the second length is rewritten in both); (b) the cosine's product
// is (toScale * fromScale) * dot here, (dot * fromScale) * toScale in the base (Reassociate's
// ranks: the dot's loads sit in the last block here); the dot computed before the scales is
// worse (32/100, its products scheduled in the entry).
int FUN_002a4b10(lua_State *state) /* derived name */
{
    Float4A from;
    ArgumentReader00c8edb0 fromReader(state, 0);
    FUN_00c8edb0(&fromReader, &from);
    Float4A to;
    ArgumentReader00c8edb0 toReader(state, 1);
    FUN_00c8edb0(&toReader, &to);
    const float fromSquared = from.x * from.x + from.y * from.y + from.z * from.z;
    const float fromScale = fromSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(fromSquared) : 0.0f;
    const float toSquared = to.x * to.x + to.y * to.y + to.z * to.z;
    const float toScale = toSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(toSquared) : 0.0f;
    const float cosine = (to.x * from.x + to.y * from.y + to.z * from.z) * fromScale * toScale;
    pushNumber(state, acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f);
    return 1;
}
