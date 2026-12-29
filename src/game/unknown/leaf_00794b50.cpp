/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object016ad6d8.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* FUN_00794b50, slot 7 of Object016ad6d8: while the node held at +0x100 hangs on another joint than
 * the one the Name at +0xfc names, the body at +0x68 is turned upright on that node (its rotation
 * with the up direction it gives turned back to the up axis), then by the blend and the rotation at
 * +0xb0, the pose's own taken off, and moved by the fraction at +0x84 toward the node's point;
 * else it takes the pose's rotation at +0x80 and point at +0x90. Then the body's result at +0x2170,
 * when there is one, is the hit of the object at +0x70. */
void Object016ad6d8::slot7(Start00774760 *pose)
{
    const Float4A &poseRotation = pose->rotation80;
    const Float4A &posePoint = pose->point90;
    s16 joint = -1;
    bool elsewhere = false;
    if (held100.get()) {
        joint = pose->skeleton.jointIndex(namefc);
        const Joint0148a5e0 *named = pose->skeleton.model->joints.at(joint).get();
        elsewhere = held100.get()->parent != named;
    }
    if (elsewhere) {
        const Float4A &before = pose->rotationd0.xyzw; /* its address made at 0x794c44 */
        const Float4A turn(held100.get()->unknown140.xyzw.unaligned());
        Float4A upThere;
        FUN_01343bb0(&upThere, Float4A(0.0f, 1.0f, 0.0f, 0.0f),
                     Float4A(-turn.x, -turn.y, -turn.z, turn.w));
        const Float4A upright(
            Object0020d4b0(Float4A(0.0f, 1.0f, 0.0f, 0.0f), upThere).rotation.xyzw);
        const Float4A standing = product(turn, upright);
        const Float4A target(held100.get()->unknown120);
        const Float4A blend = FUN_0136b280();
        const Float4A whole = product(product(standing, blend), unknownb0);
        const Float4A result = product(Float4A(-before.x, -before.y, -before.z, before.w), whole);
        const float fraction = unknown84; /* read ahead of the rotation's store (0x794dfb) */
        unknown68->rotDelta.xyzw = result;
        const Float4A sampling(pose->transforms[joint].transform.position.unaligned());
        Float4A offset;
        FUN_01343bb0(&offset, sampling, before);
        unknown68->posDelta = fraction * Float4A(target.x - pose->pointe0.x - offset.x,
                                                 target.y - pose->pointe0.y - offset.y,
                                                 target.z - pose->pointe0.z - offset.z, target.w);
    } else {
        unknown68->rotDelta.xyzw = poseRotation;
        unknown68->posDelta = posePoint;
    }
    if (unknown68->sensors.recordC0.hit90.found)
        unknown70->hit = unknown68->sensors.recordC0.hit90;
}
