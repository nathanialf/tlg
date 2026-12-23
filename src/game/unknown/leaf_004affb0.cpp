/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016b85e0.h"

static const float EPSILON = 1e-5f; /* derived name: as leaf_00206a90.cpp's */

/* slot 11 of 0x16aa0d0 (its pointer at 0x16aa138): with a node held at +0x28,
 * its position (+0x120) handed back at the first address, and the heading at
 * +0x50 made the direction its rotation (+0x140) turns the z axis to,
 * flattened to the ground plane and of unit length (w 1), as
 * SimpleAi2Ext's slot 17 makes its own (FUN_0042da30). The heading is
 * stored in the object itself (`[rdi + 0x50]` at 0x4b0080), not through the
 * second address, which SoldierTargetCondor's own slot 11 writes (0x4b3306). */
void SoldierTarget::slot11(Float4A *position, Float4A *)
{
    if (Object016b85e0 *node = entity.get()) {
        *position = node->unknown120;
        const Float4A front = rotationFront(node->unknown140.xyzw);
        const Float4A flat(front.x, 0.0f, front.z, front.w);
        const float lengthSquared = flat.x * flat.x + flat.z * flat.z;
        float scale = 0.0f;
        if (lengthSquared - EPSILON * EPSILON > 0.0f)
            scale = 1.0f / sqrtf(lengthSquared);
        direction.set(flat.x * scale, 0.0f, flat.z * scale, flat.w);
    }
}
