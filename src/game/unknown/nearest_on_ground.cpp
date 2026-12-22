/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ground003cc8f0.h"

/* derived names: the place on a line nearest a point, on the ground plane. It
 * has no address: the executable keeps no copy of it; the one site known to
 * hold it in line is FUN_003cc8f0 (0x3cc95c to 0x3cc9b6). That it is of
 * another unit is read there, from a result that was in memory at the
 * caller's unit stage (no stack slot of it is left): the place is made whole
 * before the target is taken off it (0x3cc9b2 to 0x3cc9bf), where one unit's
 * reassociation takes the target off the point first, and the squared length
 * of the difference is z * z + x * x with x's square made first (0x3cc9c4 to
 * 0x3cc9ce), the order of two loads (rotation_front.cpp's note). The point's
 * x and z are read first (0x3cc95c, 0x3cc965), then the target's, then the
 * direction's (0x3cc96f). */
Float4A nearestOnGround(const Float4 &point, const Float4 &direction,
                        const Float4A &target) /* derived name */
{
    const float x = point.x;
    const float z = point.z;
    const float toX = target.x - x;
    const float toZ = target.z - z;
    const float along = direction.x * toX + direction.z * toZ;
    return Float4A(x + along * direction.x, 0.0f, z + along * direction.z, point.w);
}
