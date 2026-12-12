/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_aim010c25d0.h"

/* derived names: FUN_012dfed0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad9ef0(D_15cb5dd, false);
Name D_5ad9ef4(D_15cb5e6, false);

/* derived names: three points of an object, the first the corner the other
 * two are measured from; the rest is not traced */
struct Corner010d21a0 { /* derived name */
    u8 unknown0[0x20];
    Float4A origin; /* +0x20 */
    u8 unknown30[0x10];
    Float4A up; /* +0x40 */
    u8 unknown50[0x10];
    Float4A front; /* +0x60 */
};

/* derived name: the rotation that looks from the corner along its front
 * edge, its up toward the up edge, w not negative; the identity when the
 * front edge is too short. The bytes of FUN_010d21a0 (func_010d4060.cpp), the
 * same source in another unit (both units hold the same two names). */
// NONMATCHING: 79/100 at the base's 450 bytes (round 1526E, 4 compiles from FUN_010d21a0's draft, 74/100).
// The three points copied to locals first: every load before the first subtraction, as the base. Left:
// the loads' order (base: origin.x, front.x, origin.y, front.y, up.x, up.y, origin.z, front.z, up.w, then
// up.z after three subtractions; here up.x after front.x and up.w fifth) and the subtractions' (base:
// front x, y, up y, x, front z, up z). The up point built by its constructor after the front edge: 77/100;
// the up point first: 76/100.
// Round 1776F: FUN_013cee80 takes the four-float vector (Vector4Loop) and getRotation holds one; its lanes
// cross into this function's Float4A one by one, so the four picks are stored straight into the result where
// the base stores them into the quaternion and copies it whole (`vmovaps` 0x12de17a, 0x12de182): 51/100, 431 bytes. The copy
// returns when this function's rotation is the same class (the four-float merge's later stage).
// Round 1778F: getRotation takes the class; this function's rotation is a parameter still typed Float4A, so
// the quaternion's lanes cross here (51/100, 431 bytes, unchanged). As FUN_010d21a0 (measured there with the
// parameter on the class: 74/100 at 450 bytes): it waits for the unit constants typed on the class.
void FUN_012de010(Float4A &rotation, const Corner010d21a0 &corner) /* derived name */
{
    const Float4A origin = corner.origin;
    const Float4A front = corner.front;
    Float4A up = corner.up;
    const float x = front.x - origin.x;
    const float y = front.y - origin.y;
    const float z = front.z - origin.z;
    up.x -= origin.x;
    up.y -= origin.y;
    up.z -= origin.z;
    rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 1, 0.0f, 0.0f, 0.0f, x, y, z)) {
        Vector4Loop q;
        matrix.getRotation(q);
        rotation.set(q.v[0], q.v[1], q.v[2], q.v[3]);
    } else {
        rotation = VECTOR_W;
    }
}
