/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"

/* derived name: the point `along` lies on, walked by the points' steps from
 * `point` ahead (along above 0) or behind it (below 0), `offset` set to
 * where on that point's length it lies. 0 when the points end first. */
static PathPoint0051b980 *pointAlongSteps(PathPoint0051b980 *point, float along, float &offset)
{
    if (!point)
        return 0;
    if (along == 0.0f) {
        offset = 0.0f;
        return point;
    }
    if (along > 0.0f) {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->step14)) {
                offset = along / point->step14 * point->length10;
                return point;
            }
            along -= point->step14;
        }
    } else {
        along = -along;
        for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
             point = static_cast<PathPoint0051b980 *>(point->previous8)) {
            if (!(along > point->step14)) {
                offset = (1.0f - along / point->step14) * point->length10;
                return point;
            }
            along -= point->step14;
        }
    }
    return 0;
}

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

/* derived name: the path moved along its points by `distance` from its
 * current point (+0x270, at +0x278 along it), by the points' steps when
 * `bySteps` is set, else by their lengths: its four lengths held at 0.01
 * or more, the turn (FUN_00517010) before and after, the point and the
 * offset reached kept, BasePos set there and BaseDir to the direction
 * between that point's and the next one's, scaled to length 1, and the path
 * cut to its lengths (FUN_0051b380). TestReset -1 empties it first, 1 makes
 * it again (FUN_00515cd0); then drawn (FUN_0051b500). Returns 1 when the
 * move and both turns were made. */
int FUN_0051afa0(Object016ab1d8 *path, float distance, int bySteps, int flag)
{
    if (!path->Navmesh.get())
        return 0;
    path->holdLengths();
    int result = 1;
    switch (path->TestReset) {
    case 1:
        result &= FUN_00515cd0(path);
        break;
    case -1:
        path->unknown270 = 0;
        path->unknown278 = 0.0f;
        path->FrontRest = 0.0f;
        path->BackRest = 0.0f;
        path->unknown2a0 = 0;
        FUN_005154c0(path);
        FUN_00516610(path);
        result &= FUN_00517010(path, 0.0f, 0);
        break;
    case 0: {
        result &= FUN_00517010(path, distance, flag);
        float offset;
        PathPoint0051b980 *point =
            bySteps ? pointAlongSteps(path->unknown270, distance + path->unknown278, offset)
                    : pointAlong(path->unknown270, distance + path->unknown278, offset);
        if (point) {
            const Float4A &from = point->direction30;
            const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0);
            Float4 direction;
            if (next) {
                const Float4 to(next->direction30);
                direction =
                    Float4(offset * (to.x - from.x) + from.x, offset * (to.y - from.y) + from.y,
                           offset * (to.z - from.z) + from.z, from.w);
            } else {
                direction = from;
            }
            path->unknown270 = point;
            path->unknown278 = offset;
            path->BasePos =
                Float4(offset * from.x + point->point.x, offset * from.y + point->point.y,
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
        } else {
            result = 0;
        }
        result &= FUN_00517010(path, 0.0f, flag);
        break;
    }
    default:
        break;
    }
    FUN_0051b500(path, 0xff00ffff, 0xfff433ff);
    return result;
}
