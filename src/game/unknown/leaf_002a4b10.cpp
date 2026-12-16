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
// NONMATCHING: 76/100, 439 bytes as the base (round 1874S, two compiles). Each point's lanes read
// once (the from lanes before the first scale, the to lanes after it): the cosine is now the base's,
// to * from products in the last block summed and multiplied (dot * fromScale) * toScale (0x2a4c46
// to 0x2a4c69: Reassociate ranks the to lanes above the from lanes and the dot below toScale). Left:
// the loads' order and the registers that follow: the base loads from's z after the first add
// (0x2a4bb2) and to's lanes x, z, y (0x2a4bf5..0x2a4bff); here all three in turn ahead of the
// squares. Read at each use (92/100 under the 2026-12-13 compiler) the squares are the base's and the
// cosine is (toScale * fromScale) * dot (the dot's loads in the last block outrank toScale); the dot
// written between the two scales keeps its products in the middle block.
int FUN_002a4b10(lua_State *state) /* derived name */
{
    Float4A from;
    ArgumentReader00c8edb0 fromReader(state, 0);
    FUN_00c8edb0(&fromReader, &from);
    Float4A to;
    ArgumentReader00c8edb0 toReader(state, 1);
    FUN_00c8edb0(&toReader, &to);
    const float fromX = from.x, fromY = from.y, fromZ = from.z;
    const float fromSquared = fromX * fromX + fromY * fromY + fromZ * fromZ;
    const float fromScale = fromSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(fromSquared) : 0.0f;
    const float toX = to.x, toY = to.y, toZ = to.z;
    const float toSquared = toX * toX + toY * toY + toZ * toZ;
    const float toScale = toSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(toSquared) : 0.0f;
    const float cosine = (toX * fromX + toY * fromY + toZ * fromZ) * fromScale * toScale;
    pushNumber(state, acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f);
    return 1;
}
