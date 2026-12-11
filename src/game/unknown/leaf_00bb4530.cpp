/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the object FUN_00b997d0 passes from +0x2c8 of each of its
 * entries (0xb9b6e7): a matrix at +0x190 that takes a point of the clip
 * cube back to the world (row vectors: x times the first row, ..., plus the
 * fourth). The rest is not traced. */
struct View00bb4530 { /* derived name */
    u8 unknown0[0x190];
    float clipToWorld[4][4]; /* +0x190 */
};

/* derived name: the clip cube's eight corners (x and y from -1 to 1, z from
 * 0 to 1; bit 0 of the index picks x, bit 1 y, bit 2 z) taken through the
 * view's matrix with the divide by w, written out as the twelve triangles of
 * the box (36 points, by the table at 0x14f0f90). FUN_00b997d0 gives each
 * view 0x240 bytes of its buffer. */
// NONMATCHING: registers only, 36/111 single-file (638 bytes for 621, 5 compiles, round 1602D):
// the one zero both loops start from is kept in r11 for the copy loop from the entry (the base:
// rdx for the corners' counter, `xor eax, eax` again after it), so every loop register differs;
// the arithmetic, its order and the frame are the base's (w's sum first, x/w, y/w, z/w).
void FUN_00bb4530(Float4A *points, const View00bb4530 *view) /* derived name */
{
    const Float4A low(-1.0f, -1.0f, 0.0f, 1.0f);
    const Float4A high(1.0f, 1.0f, 1.0f, 1.0f);
    const float (*m)[4] = view->clipToWorld;
    Float4A corners[8];
    for (int i = 0; i < 8; i++) {
        const float x = (i & 1 ? high : low).x;
        const float y = (i & 2 ? high : low).y;
        const float z = (i & 4 ? high : low).z;
        const float tw = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
        const float tx = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
        const float ty = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
        const float tz = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
        corners[i] = Float4A(tx / tw, ty / tw, tz / tw, 1.0f);
    }
    /* the 36 corner indices at 0x14f0f90 (`lea` at 0xbb4750) */
    static const int D_14f0f90[36] = {0, 1, 2, 1, 3, 2, 6, 5, 4, 7, 5, 6, 5, 3, 1, 3, 5, 7,
                                      6, 4, 0, 6, 0, 2, 5, 1, 0, 0, 4, 5, 3, 7, 6, 6, 2, 3};
    for (int i = 0; i < 36; i++)
        points[i] = corners[D_14f0f90[i]];
}
