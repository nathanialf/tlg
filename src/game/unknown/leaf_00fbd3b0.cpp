/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_axisturn00fdae80.h"

/* derived name: the rotation multiplied on the right by another, in place
 * (leaf_00616e70.cpp) */
void FUN_00616e70(Float4A *q, const Float4A *r);

/* derived name: the turn by value, handed back as an axis is
 * (tlg_game_axis01353470.h: read as two qwords, stored lane by lane,
 * 0xfbd497) */
static inline AxisValue01353470 axisTurn(int axis, float sine, float cosine) /* derived name */
{
    Float4A turn;
    setAxisTurn(turn, axis, sine, cosine);
    return turn;
}

/* derived names: a rotation multiplied in place by the turn about one axis
 * (0 x, 1 y, 2 z) given by its angle's sine and cosine */
/* kept out of line (NOINLINE): the base calls it at all 88 sites in 58 functions (callctx.py) and
 * holds no inlined copy of its body in any function (twin24.py: no host at 0.40 or more); this build
 * inlined it (cost 330 to 340 against 393) */
NOINLINE void FUN_00fbd3b0(Float4A *rotation, float sine, float cosine, int axis) /* derived name */
{
    const Float4A turn = axisTurn(axis, sine, cosine);
    FUN_00616e70(rotation, &turn);
}
