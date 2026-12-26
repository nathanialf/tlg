/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_up0078e160.h"

/* derived names: the direction a rotation turns the y axis to: the second row
 * of the matrix FUN_01343890 builds (leaf_01343890.cpp), each entry divided
 * by the rotation's squared length, as a point (w 1): rotation_front.cpp's
 * function for the y axis. It has no address of its own: the link has it in
 * line at three sites, read from the bytes of each: FUN_00416810 (0x416bbd
 * to 0x416c38), FUN_0078e160 (0x78e41a to 0x78e4aa) and FUN_0078ef00
 * (0x78f12b to 0x78f1c1). It was a call when the
 * last one's unit was compiled: the rotation handed to it is copied there
 * as four integers (0x78f0e4, 0x78f0ec) whose lanes become floats only where
 * this body stands (0x78f12b to 0x78f15b). */
Float4A rotationUp(const Float4A &q) /* derived name */
{
    const float inv = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return Float4A(2.0f * (q.x * q.y - q.w * q.z) * inv,
                   (q.y * q.y - q.x * q.x - q.z * q.z + q.w * q.w) * inv,
                   2.0f * (q.y * q.z + q.w * q.x) * inv, 1.0f);
}
