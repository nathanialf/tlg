/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"

/* derived name: the path made towards the points given (0x1007 bytes, not
 * written): `points` is read as an array (its block at +0x0, its count at
 * +0x8), `step` taken along from the current point; returns 0 or 1 */
int FUN_00520a70(Object016ab1d8 *path, const Array01343a80<Float4A> *points, void *unknown,
                 float distance, float step);

/* derived name: the point `along` lies on, walked by the points' lengths
 * from `point` ahead (along above 0) or behind it (below 0), `offset` set
 * to where on that point's length it lies. 0 when the points end first. */
static PathPoint0051b980 *pointAlong(PathPoint0051b980 *point, float along, float &offset)
{
    if (!point)
        return 0;
    if (along == 0.0f) {
        offset = 0.0f;
        return point;
    }
    if (along > 0.0f) {
        for (; point; point = point->next0) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
    } else {
        along = -along;
        for (point = point->previous8; point; point = point->previous8) {
            if (!(along > point->length10)) {
                offset = point->length10 - along;
                return point;
            }
            along -= point->length10;
        }
    }
    return 0;
}

/* derived name: the path made towards the points given (FUN_00520a70) with
 * its four lengths held first, then moved along its points by `distance`
 * (by no more than FrontRest when it was not made and FrontRest and Interval
 * fall short of it): the point and the offset reached kept, BasePos set
 * there and BaseDir to the direction between that point's and the next
 * one's, scaled to length 1, the path cut to its lengths (FUN_0051b380),
 * then the turn (FUN_00517010). Returns 1 when it was made, moved and
 * turned. Its caller is FUN_003c42d0 (twice). */
// NONMATCHING: 118/146 single-unit, 664 bytes as the base's (round 1571B, 3 compiles). Everything is
// the base's but the two classes FUN_0051afa0's draft has at the same code (the base's two copies
// are identical, register for register): (1) the next point's lerp schedules the from-z load early
// and next-z late where the base has next-z early, from-z late and the offset's `vmovd` third
// (the offset read first in the source moves the x pair first instead); (2) the squared length is
// reassociated y*y + (x*x + z*z) (cookbook 3265: the sum's first use is the load-folded add);
// with `1.0f / sqrtf` computed above the test the sum and every register after the join are the
// base's, but CodeGenPrepare sinks the one-use fdiv alone into a branch (vcmpeqss/vandnps for the
// sqrt, then a vdivss). The base needs the select kept to the DAG with its compare used twice
// (X86 LowerSELECT forms the diamond only for a compare of more than one use).
int FUN_00521a80(Object016ab1d8 *path, const Array01343a80<Float4A> *points, void *unknown,
                 float distance, float step)
{
    path->holdLengths();
    const int made = FUN_00520a70(path, points, unknown, distance, step);
    float move = distance;
    if (!made && path->FrontRest + path->Interval < distance)
        move = path->FrontRest;
    int result = 0;
    float offset;
    if (PathPoint0051b980 *point = pointAlong(path->unknown270, move + path->unknown278, offset)) {
        const Float4A &from = point->direction30;
        const PathPoint0051b980 *next = point->next0;
        const Float4 direction =
            next ? Float4((next->direction30.x - from.x) * offset + from.x,
                          (next->direction30.y - from.y) * offset + from.y,
                          (next->direction30.z - from.z) * offset + from.z, from.w)
                 : Float4(from);
        path->unknown270 = point;
        path->unknown278 = offset;
        path->BasePos = Float4(offset * from.x + point->point.x, offset * from.y + point->point.y,
                               offset * from.z + point->point.z, point->point.w);
        const float epsilon = 1e-5f;
        const float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        const float scale =
            lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        path->BaseDir =
            Float4(scale * direction.x, scale * direction.y, scale * direction.z, direction.w);
        FUN_0051b380(path);
        result = made;
    }
    return FUN_00517010(path, 0.0f, 0) & result;
}
