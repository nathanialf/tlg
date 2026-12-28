/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"

/* derived name: the path's move onto the other path from its current point
 * (leaf_00521d20.cpp) */
int FUN_005206b0(Object016ab1d8 *path, PathPoint0051b980 *point, int flag, float *distance,
                 int *index);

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

/* derived name: the move onto another path: the four lengths held first,
 * the path moved onto the other one from its current point (FUN_005206b0
 * with 1, 0x521f26). Where that is not done and length is left, the rest is
 * walked along the path's own points (FUN_0051afa0). Else the current point
 * is moved by the length covered, BasePos and BaseDir set there as
 * FUN_00521a80 sets them, the path cut to its lengths and turned. Its caller
 * is FUN_003aa2c0 (twice). */
int FUN_00521ea0(Object016ab1d8 *path, Object016ab1d8 *other, int *index, float distance)
{
    path->holdLengths();
    float left = distance;
    if (!FUN_005206b0(path, other->unknown270, 1, &left, index) && left > 0.0f)
        return FUN_0051afa0(path, left, 0, 0);
    int result = 0;
    float offset;
    if (PathPoint0051b980 *point =
            pointAlong(path->unknown270, distance - left + path->unknown278, offset)) {
        const Float4A &from = point->direction30;
        const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0);
        Float4 direction;
        if (next) {
            const Float4 to(next->direction30);
            direction = Float4(offset * (to.x - from.x) + from.x, offset * (to.y - from.y) + from.y,
                               offset * (to.z - from.z) + from.z, from.w);
        } else {
            direction = from;
        }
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
        result = 1;
    }
    return FUN_00517010(path, 0.0f, 0) & result;
}
