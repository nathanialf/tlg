/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a position, 16 bytes (x, y and z read) */
struct Point00f0df90 { /* derived name */
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

/* derived name: a point copied field by field */
static inline void copyPoint(Point00f0df90 *to, const Point00f0df90 *from) /* derived name */
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

/* derived name: the point of the segment from `a` to `b` that is nearest to
 * the listener, its w 1; `a` itself when the two are the same point or the
 * listener is behind it, `b` when the listener is past it */
// NONMATCHING: 38/70: the two sums are formed as one 2-lane chain as in the base, but each
// product takes the b - a splat on the left and gathers {listener - a, b - a}; the base
// subtracts {listener, b} - {a, a} as a vector and multiplies it by its own high lane. The
// product must reach the SLP vectorizer as (listener - a) * (b - a): Reassociate's
// canonicalizeOperands (Reassociate.cpp:334) swaps it while the listener's loads rank
// above b's (they do in the block after the compare). Loading the listener in the entry
// before b keeps the order and gives the base's vector form, but then nothing sinks below
// the compare (the base has the listener's loads and the arithmetic after it).
void FUN_00f0de80(const Point00f0df90 *listener, const Point00f0df90 *a, const Point00f0df90 *b,
                  Point00f0df90 *out) /* derived name */
{
    const f32 ax = a->x;
    const f32 bx = b->x;
    const f32 ay = a->y;
    const f32 by = b->y;
    const f32 az = a->z;
    const f32 bz = b->z;
    if (ax == bx && ay == by && az == bz) {
        copyPoint(out, a);
        return;
    }
    const f32 dx = bx - ax;
    const f32 dy = by - ay;
    const f32 dz = bz - az;
    const f32 t = ((listener->x - ax) * dx + (listener->y - ay) * dy + (listener->z - az) * dz) /
                  (dx * dx + dy * dy + dz * dz);
    if (t < 0.0f) {
        copyPoint(out, a);
    } else if (t > 1.0f) {
        copyPoint(out, b);
    } else {
        out->x = ax + dx * t;
        out->y = a->y + dy * t;
        out->z = a->z + dz * t;
        out->w = 1.0f;
    }
}

/* derived name: reduces the path's points pairwise for the listener (each
 * pass combines neighbours into the first, one point fewer each time) and
 * gives the one left */
void FUN_00f0df90(const Point00f0df90 *listener, const Point00f0df90 *points, u32 count,
                  Point00f0df90 *out) /* derived name */
{
    Point00f0df90 *work = static_cast<Point00f0df90 *>(alloca(count * sizeof(Point00f0df90)));
    for (u32 i = 0; i < count; ++i)
        copyPoint(&work[i], &points[i]);
    for (u32 n = count - 1; n != 0; --n) {
        for (u32 i = 0; i < n; ++i)
            FUN_00f0de80(listener, &work[i], &work[i + 1], &work[i]);
    }
    copyPoint(out, &work[0]);
}
