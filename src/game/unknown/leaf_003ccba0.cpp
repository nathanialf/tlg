/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_distancexz.h"
#include "tlg_game_ground003cc8f0.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_math.h"

int FUN_003cc8f0(const Float4 *point, const Float4 *direction, const PathPoint0051b980 *path,
                 Float4 *hit, float travelled, float limit, float radius); /* derived name */

/* derived names: whether the path, followed from its current point, comes back
 * to the walker's line or over itself. The points ahead are walked one by one
 * while they head the walker's way; the first that turns back and whose line
 * is reached (FUN_003cc8f0) starts the second walk, four points at a time:
 * each such step is held against the steps of the path from its head on, the
 * two crossing where the areas of the triangles they make have opposite
 * signs. The crossing is taken when the way to it is within reach, or when it
 * lies ahead of the walker. With bit 8 of "dispFlags" each step is recorded
 * in the generator. Returns 1 when a line was reached or a crossing taken. */
// NONMATCHING: first text (round 3090D), not measured in a link when this line was written.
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
    const Float4 position = point->point.unaligned();
    const Float4 direction = groundDirection(point->direction30).unaligned();
    const float radius = generator->totalBackLen + 1.0f;
    const float limit = generator->cutFrontLen * 2.0f;
    Float4 hit;
    int found = 0;
    float travelled = 0.0f;
    for (;;) {
        const Float4A heading = groundDirection(point->direction30);
        if (heading.x * direction.x + heading.z * direction.z < 0.0f) {
            found = FUN_003cc8f0(&position, &direction, point, &hit, travelled, limit, radius);
            if (recorded)
                generator->array3b80.push(
                    Record003d1e80{0, point->point, point->direction30, found, Float4A(hit)});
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
        const unsigned steps = found ? 4 : 1;
        PathPoint0051b980 *end = point;
        for (unsigned i = 0; i < steps && end->next0; ++i)
            end = static_cast<PathPoint0051b980 *>(end->next0);
        crossed = 0;
        if (end == point)
            break;
        if (found) {
            float walked = 0.0f;
            PathPoint0051b980 *at = path->head280;
            while (at) {
                PathPoint0051b980 *to = at;
                for (int i = 0; i < 4 && to->next0 && to->next0 != point; ++i)
                    to = static_cast<PathPoint0051b980 *>(to->next0);
                if (to == at)
                    break;
                const Float4A a = to->point;
                const Float4A b = at->point;
                const Float4A c = point->point;
                const Float4A d = end->point;
                const float toEnd = (a.z - d.z) * (b.x - d.x) - (a.x - d.x) * (b.z - d.z);
                const float toPoint = (a.z - c.z) * (b.x - c.x) - (a.x - c.x) * (b.z - c.z);
                if (toEnd * toPoint < 0.0f) {
                    const float before = (c.z - a.z) * (d.x - a.x) - (c.x - a.x) * (d.z - a.z);
                    const float behind = before + toPoint - toEnd;
                    if (before * behind < 0.0f) {
                        const float along = before / (before - behind);
                        const Float4A cross(a.x + (b.x - a.x) * along, a.y + (b.y - a.y) * along,
                                            a.z + (b.z - a.z) * along, a.w);
                        crossed =
                            !(walked + distanceXZ(b, cross) > generator->cutFrontLen + radius) ||
                            !((cross.x - position.x) * direction.x +
                                  (cross.z - position.z) * direction.z <
                              0.0f);
                        if (recorded)
                            generator->array3b80.push(Record003d1e80{1, b, a, crossed, cross});
                        break;
                    }
                }
                walked += distanceXZ(a, b);
                at = to;
            }
        }
        found = FUN_003cc8f0(&position, &direction, end, &hit, travelled, limit, radius);
        if (recorded)
            generator->array3b80.push(
                Record003d1e80{0, end->point, end->direction30, found, Float4A(hit)});
        if (crossed)
            break;
        point = end;
    }
    return found ? 1 : crossed;
}
