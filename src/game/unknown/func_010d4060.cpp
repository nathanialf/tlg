/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_aim010c25d0.h"

/* derived names: FUN_010d4060 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad1ef0(D_15cb5dd, false);
Name D_5ad1ef4(D_15cb5e6, false);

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
 * front edge is too short. FUN_012de010 is its bytes in another unit. */
// NONMATCHING: 74/100 at the base's 450 bytes (round 890C, three compiles).
// Equal: the frame, the call, the rotation's w made positive, both copies of
// the unit's VECTOR_W (the whole one before the call, the lanes' after it).
// Left: the entry's order. The base loads every float before the first
// subtraction, in pairs with the corner first (origin.x, front.x, origin.y,
// front.y, up.x, up.y, origin.z, front.z, up.w; up.z after three of the
// subtractions), then subtracts front.x, front.y, up.y, up.x, front.z, up.z;
// the build loads and subtracts one float at a time. An edge returned by value
// as three floats moved the stores (77/100) and not the loads; the x and y
// read as a pair before z is the lead (a type whose first two floats travel
// together).
void FUN_010d21a0(Float4A &rotation, const Corner010d21a0 &corner) /* derived name */
{
    const float x = corner.front.x - corner.origin.x;
    const float y = corner.front.y - corner.origin.y;
    const float z = corner.front.z - corner.origin.z;
    Float4A up;
    up.x = corner.up.x - corner.origin.x;
    up.y = corner.up.y - corner.origin.y;
    up.z = corner.up.z - corner.origin.z;
    up.w = corner.up.w;
    rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 1, 0.0f, 0.0f, 0.0f, x, y, z)) {
        matrix.getRotation(rotation);
    } else {
        rotation = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    }
}
