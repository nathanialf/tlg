/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* The magnitude written out, as leaf_01166300.cpp's: the two differences'
 * select (`vcmpltss; vblendvps`), not fabsf's mask. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

/* derived names: the point projected onto the line through a and b, in
 * place: a itself when a and b are the same point (each coordinate within
 * 1e-10), else a plus the direction b - a scaled by the point's projection
 * on it over the direction's squared length, with b's w. Called by
 * FUN_014407f0, FUN_01445b30 and FUN_01445ff0. */
// NONMATCHING: 26/65, 281 bytes of 281 (round 1666E, 3 compiles; 298 bytes before). The blocks, the
// entry's hoisted loads of a.y and b.y (branch folding hoists them when both successors begin with
// the same two loads in the same registers: the body must read a.y before b.y) and the tail (three
// scaled stores, a read again for three sums, three stores, w stored once before them) are the
// base's. What remains is the body's order before allocation, read from the base's registers
// (local ranges are allocated in linear order): a.z then b.z are loaded before the point's lanes
// (xmm4, xmm5, then point.x xmm6, point.y xmm7), dy is made first (b.y's range the shortest), then
// the y offset, then the x offset (a.x in xmm1, the longest range); here the offsets come first
// (point.x xmm4). Excluded by bytes: the direction first as `b - a` (the first draft: b.y read
// before a.y, no hoist, 298 bytes); the direction as `-(a - b)` (both differences kept, 293
// bytes); the sums as `+=` per lane (a reread between the stores); both groups as whole Float4A
// assignments (w stored twice, 301 bytes). Open: a source whose body reads a then b for the
// direction (value b - a) before it reads the point. The same body: FUN_0108d650, FUN_010f2450,
// FUN_01100240, FUN_0113e080, FUN_011914d0, FUN_011b1710, FUN_011ca600 (281 bytes each, unwritten:
// copies of this unit once it is equal).
void FUN_01166900(Float4A *point, const Float4A *a, const Float4A *b) /* derived name */
{
    if (absolute(a->x - b->x) < 1e-10f && absolute(a->y - b->y) < 1e-10f &&
        absolute(a->z - b->z) < 1e-10f) {
        *point = *a;
        return;
    }
    const float ox = point->x - a->x;
    const float oy = point->y - a->y;
    const float oz = point->z - a->z;
    const float dx = b->x - a->x;
    const float dy = b->y - a->y;
    const float dz = b->z - a->z;
    const float t = (ox * dx + oy * dy + oz * dz) / (dy * dy + dx * dx + dz * dz);
    point->w = b->w;
    point->x = dx * t;
    point->y = dy * t;
    point->z = dz * t;
    const float x = point->x + a->x;
    const float y = point->y + a->y;
    const float z = point->z + a->z;
    point->x = x;
    point->y = y;
    point->z = z;
}
