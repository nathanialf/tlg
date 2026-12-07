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
// NONMATCHING: 69/88 single-unit, 372 bytes as the base's (round 1467S: the turn's result
// taken only when the walk ends, `result ? ... : 0`, keeps the two tests apart in the base's
// order: the 0 is the phi's constant, so SimplifyCFG cannot fold them into one `and`, which
// Reassociate's rank had put result first). Left: (1) the base loads the 0.01 first and stores
// the distance for the call after the four clamps (the build stores it at the entry); (2) the
// distance's test `vucomiss d, 0; jbe` in the base, `vucomiss 0, d; jae` here (an early
// `if (!(distance > 0.0f)) return 1;` gives the same).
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
        if (!(path->unknown330 > path->length348))
            result = result ? FUN_00517010(path, 0.0f, 0) : 0;
    }
    return result;
}
