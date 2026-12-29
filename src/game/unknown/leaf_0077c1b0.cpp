/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad3b8.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

static const float EPSILON = 1e-5f; /* derived name */

/* FUN_0077c1b0: a slot of Object016ad3b8 between its slot 6 (0x77bec0) and
 * its slot 14 (0x77c5a0); slot 7 by the order of the addresses, INFERRED.
 * Slot 22 asked, the body at +0x68 is turned so that it faces its direction
 * at +0x5700 (as slot 6 makes the facing rotation) after the blend and the
 * rotation at +0xb0, the pose's own taken off, and put so that the joint the
 * Name at +0xfc names stands at the body's point at +0x56c0; then the body's
 * result at +0x2170, when there is one, is the hit of the object at +0x70. */
// NONMATCHING: 172 of 192, same size: the stack guard's address is made again ahead of
// the test of +0x2170 in the base (0x77c4ee), behind the copy of the hit in ours
void Object016ad3b8::slot7(Start00774760 *pose)
{
    if (!slot22())
        return;
    const s16 joint = pose->skeleton.jointIndex(namefc);
    const Entry00c14000 *transforms = pose->transforms;
    const Float4A sampling(transforms[joint].transform.position.unaligned());
    const Float4A target = unknown68->unknown56c0;
    const Float4 direction(unknown68->unknown5700);
    const Float4A side(direction.z, 0.0f, -direction.x, 0.0f); /* the up axis across it */
    const float lengthSquared = side.x * side.x + side.y * side.y + side.z * side.z;
    const float scale =
        lengthSquared - EPSILON * EPSILON > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    Matrix01343890 matrix;
    matrix.rows[0] = Float4A(side.x * scale, side.y * scale, side.z * scale, 0.0f);
    matrix.rows[1] = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    matrix.rows[2] = Float4A(direction);
    matrix.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    const Float4A facing(rotationOf(matrix).xyzw); /* 0x77c37a to 0x77c3af */
    const Float4A blend = FUN_0136b280();
    const Float4A whole = product(product(facing, blend), unknownb0);
    const Float4A &before = pose->rotationd0.xyzw;
    const Float4A result = product(Float4A(-before.x, -before.y, -before.z, before.w), whole);
    Float4A offset;
    FUN_01343bb0(&offset, sampling, whole);
    /* the joint's offset taken off the point (0x77c491 to 0x77c4a1), then the pose's own place
     * (0x77c4a9 to 0x77c4bb), both ahead of the rotation's store (0x77c4c4) */
    const Float4A origin(target.x - offset.x, target.y - offset.y, target.z - offset.z, target.w);
    const Float4A place(origin.x - pose->pointe0.x, origin.y - pose->pointe0.y,
                        origin.z - pose->pointe0.z, origin.w);
    unknown68->rotDelta.xyzw = result;
    unknown68->posDelta = place;
    if (unknown68->sensors.recordC0.hit90.found)
        unknown70->hit = unknown68->sensors.recordC0.hit90;
}
