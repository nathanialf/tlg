/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

static const float EPSILON = 1e-5f; /* derived name */

/* derived names: the point's length to the point at its +0x0, the unit
 * direction to it (zero under the epsilon, its w the difference's) and that
 * length taken in the horizontal plane */
static inline void measure(PathPoint0051b980 *point, const PathPoint0051b980 *to) /* derived name */
{
    Float4 difference(to->point);
    difference.x -= point->point.x;
    difference.y -= point->point.y;
    difference.z -= point->point.z;
    const float length = sqrtf(difference.x * difference.x + difference.y * difference.y +
                               difference.z * difference.z);
    const Vec4 quotient =
        _mm_div_ps(_mm_setr_ps(difference.x, difference.y, difference.z, difference.w),
                   length < EPSILON ? _mm_set1_ps(1.0f) : _mm_set1_ps(length));
    const Vec4 zero = _mm_setzero_ps();
    const Vec4 &unit = length < EPSILON ? zero : quotient;
    point->length10 = length;
    point->direction30 = Float4(lane(unit, 0), lane(unit, 1), lane(unit, 2), difference.w);
    point->step14 = length * sqrtf(point->direction30.x * point->direction30.x +
                                   point->direction30.z * point->direction30.z);
}

/* derived names: the script's "Ai2RelaxPath" (FUN_00ab7dc0): from the
 * path's tail, each point that has a neighbour on both sides and is not the
 * current one is drawn toward their midpoint by `strength`, and its segment
 * and the next one's measured again; the walk ends where the lengths passed
 * exceed `distance`, and the point it ended at is returned (0 when the
 * walk ran out first) */
// NONMATCHING: 51/212, 924 bytes against 914 (single unit, six compiles): the guarded loop,
// the midpoint, the divisor's vector select, the stack pick and the zero and quotient slots are the
// base's. Left: previous and point in rdx/rsi for rsi/rdx, the point's three lanes scheduled apart,
// the difference's w a float where the base moves it as an integer (`mov r10d, [rsi+0x2c]`,
// `vmovd`, `mov [rdx+0x3c], r10d`) and the unit's x and y copied as one quadword (`mov rcx,
// [rsi]`, two dword stores) and z as a dword: the direction is a copy of 12 bytes, not four lanes.
PathPoint0051b980 *FUN_0051de70(Object016ab1d8 *path, float distance,
                                float strength) /* derived name */
{
    if (!(distance > 0.0f) || !(strength > 0.0f))
        return 0;
    PathPoint0051b980 *point = path->tail288;
    if (!point)
        return 0;
    PathPoint0051b980 *previous = 0;
    do {
        PathPoint0051b980 *next = point->previous8;
        if (previous && next) {
            if (point != path->unknown270) {
                const Float4 at = point->point;
                const float x = (previous->point.x + next->point.x) * 0.5f;
                const float y = (previous->point.y + next->point.y) * 0.5f;
                const float z = (previous->point.z + next->point.z) * 0.5f;
                point->point.x = at.x + (x - at.x) * strength;
                point->point.y = at.y + (y - at.y) * strength;
                point->point.z = at.z + (z - at.z) * strength;
                if (point->next0)
                    measure(point, point->next0);
                if (next->next0)
                    measure(next, next->next0);
            }
            distance -= next->length10;
            if (distance < 0.0f)
                return next;
        }
        previous = point;
        point = next;
    } while (point);
    return 0;
}
