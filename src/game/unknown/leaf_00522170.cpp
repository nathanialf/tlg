/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_object016ab1d8.h"

/* derived names: the points a path is made from: vectors and their count
 * (its caller FUN_003c42d0, not written, hands it over) */
struct Points00522170 {
    Float4A *data; /* +0x0 */
    int count;     /* +0x8 */
};

/* derived name: the square of the vectors' epsilon (1e-5), one ulp under the
 * float nearest 1e-10 (tlg_game_vector.h's VECTOR_EPSILON_SQ_VALUE) */
static const float kMinimumLengthSquared00522170 = 1e-5f * 1e-5f;

/* the points from first up to end (all of them when end is negative) appended
 * to the path, the last point pointed at each new one */
// NONMATCHING: the new point's two loads stand behind the zeroing of its links, where the base has them ahead
// (0x5222da and 0x5222e4 before 0x522305), as it would the arguments of a constructor; main's point has no constructor
// with arguments (tlg_game_object016ab1d8.h) and its rowed users fill it field by field (FUN_01354b10, FUN_0051de70,
// FUN_00516950), as here. In the base the two squares are added x first, which a sum written in this function gives
// and one in a constructor of its own does not (its two loads differ in rank, round 1651E).
int FUN_00522170(Object016ab1d8 *path, const Points00522170 *points, int first,
                 int end) /* derived name */
{
    int count = points->count;
    if (end >= 0)
        count = end;
    for (int i = first; i < count; ++i) {
        const Float4A &position = points->data[i];
        PathPoint0051b980 *last = path->tail288;
        Float4A direction = position;
        direction.x -= last->point.x;
        direction.y -= last->point.y;
        direction.z -= last->point.z;
        float lengthSquared =
            direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
        bool moved = lengthSquared - kMinimumLengthSquared00522170 > 0.0f;
        float length = sqrtf(lengthSquared);
        float scale = moved ? 1.0f / length : 0.0f;
        direction.x *= scale;
        direction.y *= scale;
        direction.z *= scale;
        last->direction30 = direction;
        path->tail288->length10 = length;
        last = path->tail288;
        last->step14 = sqrtf(last->direction30.x * last->direction30.x +
                             last->direction30.z * last->direction30.z) *
                       last->length10;
        PathPoint0051b980 *point = new PathPoint0051b980;
        /* read once, a float (0x5222da), kept and multiplied by (0x522368) */
        const float interval = path->Interval;
        point->length10 = interval;
        static_cast<Float4A &>(point->point) = points->data[i];
        point->direction30 = direction;
        point->step14 = sqrtf(direction.x * direction.x + direction.z * direction.z) * interval;
        path->appendPoint(point);
        path->FrontRest += length;
    }
    return 1;
}
