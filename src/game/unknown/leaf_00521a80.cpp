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
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
    } else {
        along = -along;
        for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
             point = static_cast<PathPoint0051b980 *>(point->previous8)) {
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
// NONMATCHING: 130/144 single-unit, 664 bytes as the base's (round 2174D). The squared length and the scaling
// are the base's with x, y and z named after the length. Left: the next point's lerp: the base reads next's y, from's y, the
// offset, next's x, from's x, next's z, and from's z only after y's sum (0x521bbd to 0x521c0b); here from's
// z is read with next's. 7,000 orders of the block's final IR through the code generator: none gives it.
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
        const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0);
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
        const float x = direction.x;
        const float y = direction.y;
        const float z = direction.z;
        const float scale =
            lengthSquared - epsilon * epsilon > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        path->BaseDir = Float4(scale * x, scale * y, scale * z, direction.w);
        FUN_0051b380(path);
        result = made;
    }
    return FUN_00517010(path, 0.0f, 0) & result;
}
