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

/* derived name: from two points of a path, the one to keep for the listener
 * (0x108 bytes of vector code, not traced) */
void FUN_00f0de80(const Point00f0df90 *listener, const Point00f0df90 *a, const Point00f0df90 *b,
                  Point00f0df90 *out); /* derived name */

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
