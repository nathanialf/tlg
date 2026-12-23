/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00774560.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: the point `offset` into `point` of the path, returned by
 * value (callers FUN_003787b0, FUN_00378ab0, FUN_00ab8a10, FUN_0051b500 and
 * others): the position moved along the point's own direction, the
 * direction turned toward the next point's (normalised) by the share of the
 * length covered, then normalised, links, length and step 0 (step stored
 * last, 0x51e393). With no point, the path's end (`ahead`: the tail): ahead,
 * its far end along its direction with the direction normalised; behind,
 * the end copied whole (0x51e4a7); length and step -1 (one qword store,
 * 0x51e4f1). Without an end, the zero point facing (0, 0, 1, 0).
 * NONMATCHING: 1/173, 755 vs 742 B (round 2002S). The blend is the base's
 * (three products, three differences, three scalings, three sums: the
 * vector operators, 0x51e297 to 0x51e2cd), but the point's direction is
 * read through Float4A's 16-byte aligned first lane, which GVN widens with
 * the second into one quadword load (MemoryDependence's load-load
 * widening); the base reads four dwords (0x51e219 to 0x51e226), as
 * `Float4 direction(point->direction30)` gives (through the four-float data
 * view: compiled, 19/171, with the blend lane by lane). Lead: the 3-vector
 * built from the direction's four-byte view with its copy constructor's
 * dword copies. The arms without a point not yet compared. */
PathPoint0051b980 FUN_0051e210(Object016ab1d8 *path, PathPoint0051b980 *point, float offset,
                               int ahead)
{
    if (point) {
        Vector0077bac0 direction(point->direction30);
        if (const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0)) {
            const Float4A &to = next->direction30;
            const float toSquared = to.x * to.x + to.y * to.y + to.z * to.z;
            float scale = 0.0f;
            if (toSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
                scale = 1.0f / sqrtf(toSquared);
            const float share = offset / point->length10; /* derived name */
            direction = direction + share * (scale * Vector0077bac0(to) - direction);
        }
        PathPoint0051b980 result;
        result.length10 = 0.0f;
        result.point = Float4(point->point.x + point->direction30.x * offset,
                              point->point.y + point->direction30.y * offset,
                              point->point.z + point->direction30.z * offset, point->point.w);
        const float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        float scale = 0.0f;
        if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
            scale = 1.0f / sqrtf(lengthSquared);
        result.direction30 = Float4(direction.x * scale, direction.y * scale, direction.z * scale,
                                    point->direction30.w);
        result.step14 = 0.0f;
        return result;
    }
    const PathPoint0051b980 *end = ahead ? path->tail288 : path->head280;
    if (!end) {
        PathPoint0051b980 result;
        result.length10 = 0.0f;
        result.point = Float4(0.0f, 0.0f, 0.0f, 0.0f);
        result.direction30 = Float4(0.0f, 0.0f, 1.0f, 0.0f);
        result.step14 = 0.0f;
        return result;
    }
    if (ahead) {
        PathPoint0051b980 result;
        const Float4A &direction = end->direction30;
        result.point = Float4(end->point.x + direction.x * end->length10,
                              end->point.y + direction.y * end->length10,
                              end->point.z + direction.z * end->length10, end->point.w);
        const float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        float scale = 0.0f;
        if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
            scale = 1.0f / sqrtf(lengthSquared);
        result.direction30 =
            Float4(direction.x * scale, direction.y * scale, direction.z * scale, direction.w);
        result.length10 = -1.0f;
        result.step14 = -1.0f;
        return result;
    } else {
        PathPoint0051b980 result(*end);
        result.length10 = -1.0f;
        result.step14 = -1.0f;
        return result;
    }
}
