/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_unitdirection.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix); /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

/* derived name: into *out, the rotation of the point's frame that faces the direction. What is up
 * is the y axis of the point's node where the node has a rigid body whose int at +0xac is 1 or 2
 * (0x755b4c to 0x755b61), else the world's. The axis is upOf()'s (tlg_game_rotationaxis.h) with the
 * node's rotation read where its squares are made: z and w take xmm5 and xmm7 (0x755b80, 0x755b88)
 * where upOf()'s copy has them behind x and y. The frame's rows are the side (up across the
 * direction, made of unit length), up, converted lane by lane (0x755ccd to 0x755cd6), the side
 * across up, made whole ahead of the first row's stores (0x755c9f to 0x755cb3) as FUN_00790760's
 * crosses are, and the w axis (0x755cfc, 0x755d01) */
void FUN_00755ac0(Float4A *out, const PathPoint00b0bbf0 &point, const Float4A &direction)
{
    Float4 up(0.0f, 1.0f, 0.0f, 0.0f);
    const RigidBodyExt *body =
        static_cast<const RigidBodyExt *>(point.node->componentInLine(D_5946a58));
    if (body && (body->unknownac == 1 || body->unknownac == 2)) {
        const Float4A &turn = point.node->unknown140.xyzw;
        const float inverse =
            1.0f / (turn.x * turn.x + turn.y * turn.y + turn.z * turn.z + turn.w * turn.w);
        up = Float4(2.0f * (turn.x * turn.y - turn.z * turn.w) * inverse,
                    (turn.y * turn.y - turn.x * turn.x - turn.z * turn.z + turn.w * turn.w) *
                        inverse,
                    2.0f * (turn.y * turn.z + turn.x * turn.w) * inverse, 1.0f);
    }
    const Float4A side = unitDirection(Float4A(up.y * direction.z - up.z * direction.y,
                                               up.z * direction.x - up.x * direction.z,
                                               up.x * direction.y - up.y * direction.x, 0.0f));
    const Float4A front(side.y * up.z - side.z * up.y, side.z * up.x - side.x * up.z,
                        side.x * up.y - side.y * up.x, 0.0f);
    Matrix01343890 frame;
    frame.rows[0] = side;
    frame.rows[1] = up;
    frame.rows[2] = front;
    frame.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion rotation;
    FUN_013435f0(&rotation, &frame);
    *out = rotation.xyzw.data();
}
