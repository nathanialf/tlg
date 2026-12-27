/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_entry00a00720.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_00a00440 is this unit's static initializer: among
 * the rest it registers the destructor of the twelve-slot array at
 * 0x5823c30 (FUN_00a01890, `lea rdi` at 0xa005f9), which
 * releases each slot's three references from the last slot to the first
 * (FUN_009f9430 and FUN_009fa9f0 empty them while the game runs). */
// NONMATCHING: the initializer FUN_00a00440 is equal; the array's destructor it registers (FUN_00a01890,
// __cxx_global_array_dtor) is 159 bytes for 488 (round 1601C, again round 2162E): stage 1 keeps
// Entry00a00720's destructor out of line and unrolls the twelve-slot loop into twelve calls, where
// the base keeps the loop with the three releases in line.
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5824200(D_15cb5dd, false);
Name D_5824204(D_15cb5e6, false);

static Slot009f9430 D_5823c30[12];
AtomicRef0045c470<Object016b9108> D_5823c28; /* derived name */

/* derived names: the rotation that turns the y axis to a direction. With a
 * node, the shorter turn from the node's own y axis, after the node's
 * rotation; with none, the turn from VECTOR_Y, by way of the direction laid
 * flat where it does not stand straight up or down. */
// NONMATCHING: 651 bytes for 660, 80 of 149 instructions in a mini (round 2770C). The second product has the
// base's form: half's x term, last in each lane, is one vector product (0xa002ea to 0xa00321). Left: the
// base makes half's w last (0xa00269 to 0xa0027f) and keeps the turned -x in a slot (0xa00222, 0xa002cd;
// frame 0x50 for 0x40). From 0xa0032c on only two spill slots and the frame differ.
void FUN_00a001a0(Object0020d4b0 *out, const Float4A &direction,
                  const Object016b85e0 *node) /* derived name */
{
    if (node) {
        const Quaternion &rotation = node->unknown140;
        const Float4A &q = rotation.xyzw;
        const Float4A &axis = VECTOR_Y.floats();
        /* the axis turned: the rotation, the axis, the rotation undone */
        const float halfW = -(q.x * axis.x) - q.y * axis.y - q.z * axis.z;
        const float halfX = q.w * axis.x - q.z * axis.y + q.y * axis.z;
        const float halfY = q.z * axis.x - q.x * axis.z + q.w * axis.y;
        const float halfZ = q.x * axis.y - q.y * axis.x + q.w * axis.z;
        const Float4A half(halfX, halfY, halfZ, halfW);
        const Float4A back(-q.x, -q.y, -q.z, q.w);
        const Float4A up(half.w * back.x - half.z * back.y + half.y * back.z + half.x * back.w,
                         half.w * back.y + half.z * back.x + half.y * back.w - half.x * back.z,
                         half.w * back.z + half.z * back.w - half.y * back.x + half.x * back.y,
                         half.w * back.w - half.z * back.z - half.y * back.y - half.x * back.x);
        const Object0020d4b0 turn(up, direction);
        FUN_013439c0(&out->rotation.xyzw, &turn.rotation.xyzw, &rotation.xyzw);
    } else if (direction.x == 0.0f && direction.z == 0.0f) {
        new (out) Object0020d4b0(Float4A(VECTOR_Y), direction);
    } else {
        const Float4A flat(direction.x, 0.0f, direction.z, 0.0f);
        const float inverse = 1.0f / sqrtf(flat.x * flat.x + flat.z * flat.z);
        const Float4A level(flat.x * inverse, 0.0f, flat.z * inverse, 0.0f);
        const Object0020d4b0 lean(VECTOR_Y.floats(), level);
        const Object0020d4b0 turn(level, direction);
        FUN_013439c0(&out->rotation.xyzw, &turn.rotation.xyzw, &lean.rotation.xyzw);
    }
}
