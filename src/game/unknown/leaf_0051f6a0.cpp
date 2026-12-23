/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the distance between two points */
static inline float distanceBetween(const Float4 &a, const Float4 &b)
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived names: the circumradius by Heron's formula: the three sides, the
 * area from the half perimeter, then a * b * c / (4 * area); the largest
 * float for three points in a line (an area below 1e-5) */
// NONMATCHING: 38/107, 468 bytes as the base: the flat selects come out at their first use, the point's
// own y first (its load sunk into the branch), where the base's first is the previous point's; the rest is
// that one register naming (a per-point ternary instead puts the loads in the branches: 475 bytes).
int FUN_0051f6a0(float *radius, const PathPoint0051b980 *point, int flat)
{
    const PathPoint0051b980 *previous = static_cast<const PathPoint0051b980 *>(point->previous8);
    if (!previous)
        return 0;
    const PathPoint0051b980 *next = static_cast<const PathPoint0051b980 *>(point->next0);
    if (!next)
        return 0;
    Float4 a(previous->point);
    Float4 b(point->point);
    Float4 c(next->point);
    if (flat) {
        a.y = 0.0f;
        b.y = 0.0f;
        c.y = 0.0f;
    }
    const float ab = distanceBetween(b, a);
    const float bc = distanceBetween(c, b);
    const float ca = distanceBetween(c, a);
    const float s = (ab + bc + ca) * 0.5f;
    const float area = sqrtf(s * (s - ab) * (s - bc) * (s - ca));
    if (area >= 1e-5f)
        *radius = ab * bc * ca / (area * 4.0f);
    else
        *radius = 3.4028235e+38f;
    return 1;
}
