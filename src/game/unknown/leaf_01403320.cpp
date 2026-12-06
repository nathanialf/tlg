/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a joint of 32 bytes, its position and its rotation (a
 * quaternion, 16-byte aligned: FUN_013cf1d0 stores it with `vmovaps`) */
struct Joint01403320 { /* derived name */
    Float4 position;   /* +0x0 */
    Float4A rotation;  /* +0x10 */
};

void FUN_01401f60(Float4 &out, const void *object, const Float4 &value); /* derived name */
Float4A *FUN_013cf1d0(Float4A *self, const Float4 &turn); /* derived name: the product, in place */

/* derived name: turns a joint toward a point: the rotation's axis, the
 * direction to the point (its w the point's) made unit length where it is
 * not shorter than 1e-5, the turn between them, the rotation multiplied by
 * it. One of 18 byte-identical functions (0x1403320, 0x1405040, ...
 * 0x1495200), each called by its neighbours. */
// NONMATCHING: module only: equal single-unit (84 instructions, 329 bytes); in a module that holds
// func_004cd040.cpp, leaf_01401f60.cpp and leaf_013cf1d0.cpp the link inlines the three callees
// (class K, NOTES round 513D: what keeps them calls in the base is open)
void FUN_01403320(Joint01403320 *joints, unsigned index, const Float4 &target)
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
