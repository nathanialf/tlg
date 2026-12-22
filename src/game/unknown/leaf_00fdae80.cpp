/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axisturn00fdae80.h"

/* derived name: a rotation set to a turn about one axis (0 x, 1 y, 2 z)
 * from the sine and the cosine of its angle (setAxisTurn). Its callers
 * (FUN_00fce150 and four more) pass _FSin's two results.
 * Kept out of line (NOINLINE, docs/DECISIONS-2.md D106), checked against
 * the decision's criterion (round 2178D): the marked body is the base's at
 * its address (a row), and each of the nine sites is a call (three in
 * FUN_00fce150, three in FUN_0141f490, one each in FUN_010b7c20,
 * FUN_0113f6f0 and FUN_012c3a90). FUN_00fbd3b0, which holds the same steps in
 * line, does not call it: it takes them from setAxisTurn. */
NOINLINE void FUN_00fdae80(Float4A &rotation, int axis, float sine, float cosine) /* derived name */
{
    setAxisTurn(rotation, axis, sine, cosine);
}
