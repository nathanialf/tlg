/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived names: a box as its two corners, the empty one the lowest corner
 * at 1e9 and the highest at -1e9 (w 1), as Object016a9290's cells start
 * (tlg_game_object016a9290.h) */
struct Box013a6a80 { /* derived name */
    Float4A minimum;
    Float4A maximum;
};

/* derived names: a placement, three rows and the translation; a point is
 * x times the first row plus y times the second plus z times the third,
 * plus the translation */
struct Matrix013a6a80 { /* derived name */
    Float4A rows[3];
    Float4A translation; /* +0x30 */
};

static inline float minimumOf(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

static inline float maximumOf(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* derived names: the box that holds the given one placed by the matrix:
 * its eight corners placed (w 1), then the lowest and the highest of each
 * axis; an empty box (its lowest x above its highest) gives the empty box.
 * Called by FUN_00c569b0, FUN_00d73290, FUN_00d7e590, FUN_00d826c0 and
 * FUN_00d866e0. */
// NONMATCHING: 875 bytes against 805 (pre-screen, round 1594S, one compile): the base reads the
// matrix's twelve fields inside the corners' loop (memory operands of the multiplies) and stores the
// first corner into both halves of the result as four 32-bit lanes each (two 64-bit loads), keeping
// the lowest and highest in registers; the build hoists the matrix out of the loop, copies the corner
// with vector moves and reads the result back. Both say the corners' array is not known apart from the
// matrix and the result in the base (no LICM, no dead-store elimination of the first copy's x, y, z):
// the corners' form is not found. The base also loads +0x8 to +0x14 of the box as one 16-byte vector
// for the corners' lanes (the build: 64-bit loads). The multiply order (x, z, then y, then the
// translation) is the base's.
void FUN_013a6a80(Box013a6a80 *out, const Matrix013a6a80 &matrix,
                  const Box013a6a80 &box) /* derived name */
{
    const Float4A &lo = box.minimum;
    const Float4A &hi = box.maximum;
    if (lo.x > hi.x) {
        out->minimum = Float4A(1000000000.0f, 1000000000.0f, 1000000000.0f, 1.0f);
        out->maximum = Float4A(-1000000000.0f, -1000000000.0f, -1000000000.0f, 1.0f);
        return;
    }
    Float4A corners[8] = {
        Float4A(lo.x, lo.y, lo.z, lo.w), Float4A(lo.x, lo.y, hi.z, lo.w),
        Float4A(lo.x, hi.y, lo.z, lo.w), Float4A(hi.x, lo.y, lo.z, lo.w),
        Float4A(lo.x, hi.y, hi.z, lo.w), Float4A(hi.x, lo.y, hi.z, lo.w),
        Float4A(hi.x, hi.y, lo.z, lo.w), Float4A(hi.x, hi.y, hi.z, hi.w),
    };
    for (int i = 0; i < 8; i++) {
        Float4A &corner = corners[i];
        const float x = corner.x;
        const float y = corner.y;
        const float z = corner.z;
        corner.x = x * matrix.rows[0].x + z * matrix.rows[2].x + y * matrix.rows[1].x +
                   matrix.translation.x;
        corner.y = x * matrix.rows[0].y + z * matrix.rows[2].y + y * matrix.rows[1].y +
                   matrix.translation.y;
        corner.z = x * matrix.rows[0].z + z * matrix.rows[2].z + y * matrix.rows[1].z +
                   matrix.translation.z;
        corner.w = 1.0f;
    }
    out->minimum = corners[0];
    out->maximum = corners[0];
    for (int i = 1; i < 8; i++) {
        out->minimum.x = minimumOf(out->minimum.x, corners[i].x);
        out->minimum.y = minimumOf(out->minimum.y, corners[i].y);
        out->minimum.z = minimumOf(out->minimum.z, corners[i].z);
        out->maximum.x = maximumOf(out->maximum.x, corners[i].x);
        out->maximum.y = maximumOf(out->maximum.y, corners[i].y);
        out->maximum.z = maximumOf(out->maximum.z, corners[i].z);
    }
}
