/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_side00331ba0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: the direction a rotation turns the x axis to: the first row
 * of the matrix FUN_01343890 builds (leaf_01343890.cpp), each entry divided
 * by the rotation's squared length, as a point (w 1): rotation_front.cpp's
 * function for the x axis. It has no address of its own: the link has it in
 * line at two sites, read from the bytes of each: FUN_00331ba0 (0x331cd4 to
 * 0x331d1c) and FUN_0041c7c0 (0x41ede7 to 0x41ee2b): the four squares, `xx -
 * yy`, `- zz`, `+ ww`, one division of 1 by the squared length, `z * x - w *
 * y` doubled, both entries times the quotient; the y entry, which neither
 * site reads, is gone there. */
Float4A rotationSide(const Float4A &q) /* derived name */
{
    const float inv = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    const Float4A flat((q.x * q.x - q.y * q.y - q.z * q.z + q.w * q.w) * inv, 0.0f,
                       2.0f * (q.x * q.z - q.w * q.y) * inv, 1.0f);
    const float lengthSquared = flat.x * flat.x + flat.z * flat.z;
    float scale = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        scale = 1.0f / sqrtf(lengthSquared);
    return Float4A(flat.x * scale, 0.0f, flat.z * scale, flat.w);
}
