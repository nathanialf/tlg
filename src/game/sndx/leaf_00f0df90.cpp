/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx.h"
#include "tlg_types.h"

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
void FUN_00f0de80(const Point00f0df90 *listener, const Point00f0df90 *a, const Point00f0df90 *b,
                  Point00f0df90 *out) /* derived name */
{
    bool same = true;
    for (u32 i = 0; i < 3; ++i)
        same &= a->v[i] == b->v[i];
    if (same) {
        copyPoint(out, a);
        return;
    }
    const f32 x = listener->v[0] - a->v[0];
    const f32 y = listener->v[1] - a->v[1];
    const f32 z = listener->v[2] - a->v[2];
    const f32 dx = b->v[0] - a->v[0];
    const f32 dy = b->v[1] - a->v[1];
    const f32 dz = b->v[2] - a->v[2];
    const f32 alongX = x * dx;
    const f32 alongY = y * dy;
    const f32 alongZ = z * dz;
    const f32 squareX = dx * dx;
    const f32 squareY = dy * dy;
    const f32 squareZ = dz * dz;
    const f32 t = (alongX + alongY + alongZ) / (squareX + squareY + squareZ);
    if (t < 0.0f) {
        copyPoint(out, a);
    } else if (t > 1.0f) {
        copyPoint(out, b);
    } else {
        out->v[0] = a->v[0] + dx * t;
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
