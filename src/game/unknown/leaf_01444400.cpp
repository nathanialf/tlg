/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_joint01403320.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: turns a joint toward a point: FUN_01403320's bytes at
 * another address (leaf_01403320.cpp has the reading), one of that
 * function's 18 copies. */
// NONMATCHING: module only: equal single-unit (84 instructions, 329 bytes, round 1768F); its three
// callees (FUN_01353470, FUN_01401f60, FUN_013cf1d0) are class K, as FUN_01403320's
void FUN_01444400(Joint01403320 *joints, unsigned index, const Float4 &target)
{
    Joint01403320 &joint = joints[index];
    Float4 forward;
    setAxis(forward, axisX(joint.rotation));
    Float4 direction(target.x - joint.position.x, target.y - joint.position.y,
                     target.z - joint.position.z, target.w);
    float length =
        sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    if (length >= 1e-5f) {
        const float scale = 1.0f / length;
        const float x = scale * direction.x, y = scale * direction.y, z = scale * direction.z;
        direction.x = x;
        direction.y = y;
        direction.z = z;
        Float4 turn;
        FUN_01401f60(turn, &forward, direction);
        FUN_013cf1d0(&joint.rotation, turn);
    }
}
