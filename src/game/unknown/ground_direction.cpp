/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ground003cc8f0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: a direction laid on the ground plane and made of unit
 * length, zero where its squared length is not over the squared epsilon, its
 * w kept: the end of rotationSide() (rotation_side.cpp) as a function of its
 * own. It has no address: the executable keeps no copy of it; the two sites
 * known to hold it in line are FUN_003cc8f0 (0x3cc90b to 0x3cc958) and
 * FUN_00719c40 (0x71dca7 to 0x71dd24). That it is of another unit is read at
 * the first: its result was in memory at the caller's
 * unit stage, so the reach along the direction is a pair put together from
 * the two scalars (0x3cc954, 0x3cc958, `vinsertps` at 0x3ccabf), where two
 * products seen in one unit are made as one pair from the start. No stack
 * slot of it is left. */
Float4A groundDirection(const Float4A &direction) /* derived name */
{
    const Float4A flat(direction.x, 0.0f, direction.z, direction.w);
    const float lengthSquared = flat.x * flat.x + flat.z * flat.z;
    float scale = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        scale = 1.0f / sqrtf(lengthSquared);
    return Float4A(flat.x * scale, 0.0f, flat.z * scale, flat.w);
}
