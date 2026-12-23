/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a position, x, y, z and w (its y is read again behind the
 * store of another's x: 0xf0df24, 0xf0df68) */
struct Point00f0df90 { /* derived name */
    f32 v[4];
};

/* derived name: a point copied field by field */
static inline void copyPoint(Point00f0df90 *to, const Point00f0df90 *from) /* derived name */
{
    to->v[0] = from->v[0];
    to->v[1] = from->v[1];
    to->v[2] = from->v[2];
    to->v[3] = from->v[3];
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
    const f32 ax = a->v[0];
    const f32 bx = b->v[0];
    const f32 ay = a->v[1];
    const f32 by = b->v[1];
    const f32 az = a->v[2];
    const f32 bz = b->v[2];
    if (ax == bx && ay == by && az == bz) {
        copyPoint(out, a);
        return;
    }
    const f32 dx = bx - ax;
    const f32 dy = by - ay;
    const f32 dz = bz - az;
    const f32 t =
        ((listener->v[0] - ax) * dx + (listener->v[1] - ay) * dy + (listener->v[2] - az) * dz) /
        (dx * dx + dy * dy + dz * dz);
    if (t < 0.0f) {
        copyPoint(out, a);
    } else if (t > 1.0f) {
        copyPoint(out, b);
    } else {
        out->v[0] = ax + dx * t;
        out->v[1] = a->v[1] + dy * t;
        out->v[2] = a->v[2] + dz * t;
        out->v[3] = 1.0f;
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
