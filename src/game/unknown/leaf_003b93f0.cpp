/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_distancexz.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

/* derived names: the way over the condor's navigation mesh from a point to
 * a goal: its points put into the list and its length; 0 without one
 * (0x3bd7e0, not written) */
int FUN_003bd7e0(Object016a8430 *condor, const Float4A *from, const Float4A *goal,
                 Array01343a80<Float4A> *points, float *length); /* derived name */

/* derived names: whether the path's end is worth more than the point `along`
 * it: both have a way to the goal, the path between them shortens that way by
 * less than its own length times the factor at 0x14d4748, and the end is
 * farther than `distance` from `place` in x and z. Called three times by
 * FUN_003b7680. */
// NONMATCHING: 243 of 245 instructions, 1083 bytes against 1083 (round 2994D, a mini of 108 units). Left: one
// pair in the other order, the base has `xor edx, edx` (0x3b9423) ahead of `vxorps xmm3` (0x3b9425).
// Refuted: a point and an offset for each place (r869); the place found by a helper called twice (r870)
// and the direction named ahead of the point (r873, round 2996D)
int FUN_003b93f0(Object016a8430 *condor, Object016ab1d8 *path, const Float4A *goal,
                 const Float4A *place, float distance, float along) /* derived name */
{
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(along, offset);
    const PathPoint0051b980 near = FUN_0051e210(path, point, offset, along >= 0.0f);
    const float rest = path->FrontRest;
    point = path->pointAtLength(rest, offset);
    const PathPoint0051b980 end = FUN_0051e210(path, point, offset, rest >= 0.0f);
    Array01343a80<Float4A> nearPoints;
    float nearLength = 0.0f;
    const int nearFound = FUN_003bd7e0(condor, &near.point, goal, &nearPoints, &nearLength);
    Array01343a80<Float4A> endPoints;
    float endLength = 0.0f;
    const int endFound = FUN_003bd7e0(condor, &end.point, goal, &endPoints, &endLength);
    int better = 0;
    if (nearFound && endFound) {
        const float gain = (path->FrontRest - along) * 0.4f; /* derived name */
        if (nearLength - endLength < gain && distanceXZ(end.point, *place) > distance)
            better = 1;
    }
    return better;
}
