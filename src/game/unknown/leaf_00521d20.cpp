/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* derived name: the path's move onto the other path from its current point
 * (`distance` the length to go, reduced by what it covers; 1 when it is
 * done there) */
int FUN_005206b0(Object016ab1d8 *path, PathPoint0051b980 *point, int flag, float *distance,
                 int *index);

/* derived name: the step towards another path: the four lengths at +0x330
 * held at 0.01 or more (+0x330 and +0x334 at +0x338 or more), the move onto
 * the other path made (FUN_005206b0) and what it leaves walked from the
 * tail, then the turn (FUN_00517010) when that ends within the path's
 * length. Returns 1 when the step was made. */
int FUN_00521d20(Object016ab1d8 *path, Object016ab1d8 *other, int *index, float distance)
{
    path->holdLengths();
    float left = distance;
    if (FUN_005206b0(path, other->unknown270, 0, &left, index) || left <= 0.0f)
        return 1;
    int result = walkFromTail(path, left);
    if (!(path->FrontLen > path->FrontRest))
        result = result ? FUN_00517010(path, 0.0f, 0) : 0;
    return result;
}
