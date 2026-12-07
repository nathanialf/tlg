/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* derived name: the path's move onto the other path from its current point
 * (`distance` the length to go, reduced by what it covers; 1 when it is
 * done there) */
int FUN_005206b0(Object016ab1d8 *path, PathPoint0051b980 *point, int flag, float *distance,
                 int *index);

/* derived name: the larger of two values */
template <class T> static inline T maximum(T a, T b)
{
    return a > b ? a : b;
}

/* derived name: the step towards another path: the four lengths at +0x330
 * held at 0.01 or more (+0x330 and +0x334 at +0x338 or more), the move onto
 * the other path made (FUN_005206b0) and what it leaves walked from the
 * tail, then the turn (FUN_00517010) when that ends within the path's
 * length. Returns 1 when the step was made. */
// NONMATCHING: 42/88, 367 bytes for 372: the walk's result is tested before the length compare (the base
// compares +0x330 with +0x348 first and tests the result after, as in FUN_003b0f80's draft; written
// `result && ...` the result's constants are threaded through: 16/88); the distance's spill and the
// 0.01's load scheduled after the call's argument moves.
int FUN_00521d20(Object016ab1d8 *path, Object016ab1d8 *other, int *index, float distance)
{
    path->unknown33c = maximum(0.01f, path->unknown33c);
    path->unknown338 = maximum(0.01f, path->unknown338);
    path->unknown330 = maximum(path->unknown338, path->unknown330);
    path->unknown334 = maximum(path->unknown338, path->unknown334);
    if (FUN_005206b0(path, other->unknown270, 0, &distance, index))
        return 1;
    int result = 1;
    if (distance > 0.0f) {
        result = walkFromTail(path, distance);
        if (!(path->unknown330 > path->length348) && result)
            result = FUN_00517010(path, 0.0f, 0);
    }
    return result;
}
