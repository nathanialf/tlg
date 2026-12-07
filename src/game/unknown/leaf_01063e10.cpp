/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

#include <algorithm>

/* derived name: a value held between two bounds, all three by reference and
 * the bound or the value handed back by reference (the three on the stack,
 * the chosen address loaded: `cmova rdx, rcx; cmovbe rcx, rdx; vmovss xmm6,
 * [rcx]`; a select of a select is not speculated by SROA) */
template <typename T> static inline const T &clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : std::min(high, value);
}

/* derived names: the point moved to the nearest point of the segment from
 * `start` to the end (x, y, z): the segment's parameter of the point,
 * clamped to [0, 1], taken along it, w kept from the start; the start itself
 * for a segment of no length (called by FUN_0105f430) */
// NONMATCHING: 0/63, 191 bytes against 271 (single unit, round 1489D, 2 compiles): the base keeps
// the parameter and the two bounds on the stack (a stack guard, two selects of their addresses
// and one load); here SROA promotes all three, with the clamp returning by value or by reference
void FUN_01063e10(Float4A *point, const Float4A *start, float x, float y,
                  float z) /* derived name */
{
    const float dx = x - start->x;
    const float dy = y - start->y;
    const float dz = z - start->z;
    const float length = dx * dx + dy * dy + dz * dz;
    if (fabsf(length) > 1e-10f) {
        const float t =
            ((point->x - start->x) * dx + (point->y - start->y) * dy + (point->z - start->z) * dz) /
            length;
        const float s = clamp(t, 0.0f, 1.0f);
        point->x = start->x + dx * s;
        point->y = start->y + dy * s;
        point->z = start->z + dz * s;
        point->w = start->w;
    } else {
        *point = *start;
    }
}
