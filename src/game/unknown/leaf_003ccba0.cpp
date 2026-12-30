/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_distancexz.h"
#include "tlg_game_ground003cc8f0.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

int FUN_003cc8f0(const Float4 *point, const Float4 *direction, const PathPoint0051b980 *path,
                 Float4 *hit, float travelled, float limit, float radius); /* derived name */

/* derived names: twice the area, with its sign, of the triangle a, b, c on the
 * ground: made three times in FUN_003ccba0 (0x3cd0cb in each of the two lanes,
 * 0x3cd100) */
static inline float signedAreaXZ(const Float4A &a, const Float4A &b, const Float4A &c)
{
    return (a.x - c.x) * (c.z - b.z) + (a.z - c.z) * (b.x - c.x);
}

/* derived names: the point up to `count` points further along a path, short of
 * `stop` where the path comes to it first: made twice in FUN_003ccba0 (0x3cd009
 * and 0x3cd3a0) */
static inline PathPoint0051b980 *stepAhead(PathPoint0051b980 *point, unsigned count,
                                           const PathPoint0051b980 *stop)
{
    for (unsigned i = 0; i < count && point->next0 && point->next0 != stop; ++i)
        point = static_cast<PathPoint0051b980 *>(point->next0);
    return point;
}

/* derived names: whether the path, followed from its current point, comes back
 * to the walker's line or over itself. The points ahead are walked one by one
 * while they head the walker's way; the first that turns back and whose line
 * is reached (FUN_003cc8f0) starts the second walk, four points at a time:
 * each such step is held against the steps of the path from its head on, the
 * two crossing where the areas of the triangles they make have opposite
 * signs. The crossing is taken when the way to it is within reach, or when it
 * lies ahead of the walker. With bit 8 of "dispFlags" each step is recorded
 * in the generator. Returns 1 when a line was reached or a crossing taken. */
// NONMATCHING: a draft; the run before this text (r1140): 2,242 bytes for 2,165, 39 of 453.
int FUN_003ccba0(Holder00301740 *generator, Object016ab1d8 *path) /* derived name */
{
    if (!path || !generator->unknown450)
        return 0;
    const int recorded = generator->flags & 0x100;
    if (recorded) {
        generator->unknown3b98 = 0;
        generator->unknown3b9c = 0;
        generator->unknown3ba0 = 0;
        generator->array3b80.removeAll();
    }
    PathPoint0051b980 *point = path->unknown270;
    if (!point)
        return 0;
    const Vector4 position(point->point.unaligned());
    const Float4 direction = groundDirection(point->direction30).unaligned();
    const float radius = generator->totalBackLen + 1.0f;
    const float limit = generator->cutFrontLen * 2.0f;
    Float4A hit;
    int found = 0;
    float travelled = 0.0f;
    for (;;) {
        const Float4A heading = groundDirection(point->direction30);
        if (heading.x * direction.x + heading.z * direction.z < 0.0f) {
            found = FUN_003cc8f0(&position.floats().unaligned(), &direction, point,
                                 &hit.unaligned(), travelled, limit, radius);
            if (recorded) {
                const Record003d1e80 record(0, point->point.unaligned(),
                                            point->direction30.unaligned(), found, hit);
                generator->array3b80.push(record);
            }
            if (found)
                break;
        }
        PathPoint0051b980 *next = static_cast<PathPoint0051b980 *>(point->next0);
        if (!next)
            return 0;
        travelled += point->length10;
        point = next;
    }
    int crossed = 0;
    while (point) {
        PathPoint0051b980 *end = stepAhead(point, found ? 4 : 1, nullptr);
        crossed = 0;
        if (end == point)
            break;
        if (found) {
            float walked = 0.0f;
            PathPoint0051b980 *at = path->head280;
            while (at) {
                PathPoint0051b980 *to = stepAhead(at, 4, point);
                if (to == at)
                    break;
                const Float4A &a = to->point;
                const Float4A &b = at->point;
                const Float4A &c = point->point;
                const Float4A &d = end->point;
                const float toEnd = signedAreaXZ(a, b, d);
                const float toPoint = signedAreaXZ(a, b, c);
                if (toPoint * toEnd < 0.0f) {
                    const float before = signedAreaXZ(c, d, a);
                    const float behind = before + (toPoint - toEnd);
                    if (before * behind < 0.0f) {
                        const float along = before / (before - behind);
                        const Float4A cross(a.x + (b.x - a.x) * along, a.y + (b.y - a.y) * along,
                                            a.z + (b.z - a.z) * along, a.w);
                        if (!(walked + distanceXZ(b, cross) > generator->cutFrontLen + radius) ||
                            !((cross.z - position.floats().z) * direction.z +
                                  (cross.x - position.floats().x) * direction.x <
                              0.0f))
                            crossed = 1;
                        if (recorded) {
                            const Record003d1e80 record(1, b.unaligned(), a.unaligned(), crossed,
                                                        cross);
                            generator->array3b80.push(record);
                        }
                        break;
                    }
                }
                walked += distanceXZ(a, b);
                at = to;
            }
        }
        found = FUN_003cc8f0(&position.floats().unaligned(), &direction, end, &hit.unaligned(),
                             travelled, limit, radius);
        if (recorded) {
            const Record003d1e80 record(0, end->point.unaligned(), end->direction30.unaligned(),
                                        found, hit);
            generator->array3b80.push(record);
        }
        if (crossed)
            break;
        point = end;
    }
    return found ? 1 : crossed;
}
