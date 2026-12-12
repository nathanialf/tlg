/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_record0140c1c0.h"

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
// Round 1776F: FUN_013cee80 takes the four-float vector (Vector4Loop) and getRotation holds one; its lanes
// cross into this function's Float4A one by one, so the four picks are stored straight into the result where
// the base stores them into the quaternion and copies it whole (`vmovaps` 0x10d230a, 0x10d2312): 46/100, 431 bytes. The copy
// returns when this function's rotation is the same class (the four-float merge's later stage).
// Round 1778F: getRotation takes the class; this function's rotation is a parameter still typed Float4A, so
// the quaternion's lanes cross here. Measured with the parameter on the class (the whole copy 0x10d230a,
// 0x10d2312 returns: 74/100 at the base's 450 bytes): not kept, because the whole assignment of the unit's
// VECTOR_W before the call can then only be written as a cast between two four-float models; it waits for
// the unit constants typed on the class.
// Round 1792F (two compiles, no cast): on Vector4 (`rotation = VECTOR_W` before the call, a Vector4 from
// q's four lanes after): the first copy whole as the base, but q's lanes built in registers (`vinsertps`)
// and the failed arm's copy whole: 34/100, 411 B. On Vector4Loop with the first copy
// `Vector4Loop(lane(VECTOR_W.v, 0), ...)`, the failed arm `const Float4A w(VECTOR_W); rotation.set(...)`:
// q's whole copy and the failed arm's two 64-bit loads are the base's, but the first copy becomes the
// lanes' integer moves too (12/106 in order, 57 aligned, 461 B). Lead: on Vector4Loop, the first copy as
// the unit's own whole form `_mm_store_ps(rotation.v, VECTOR_W.v)` (an aligned store of the loaded
// vector, no cast).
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
        Vector4Loop q;
        matrix.getRotation(q);
        rotation.set(q.v[0], q.v[1], q.v[2], q.v[3]);
    } else {
        rotation = VECTOR_W;
    }
}

/* derived names: FUN_0140c1c0, the constructor of the 0x2d0-byte record
 * FUN_010c67c0 builds three of (tlg_game_record0140c1c0.h), out of line
 * here: the vectors it copies are this file's VECTOR_W (0x5ad1db0), VECTOR_Y
 * (0x5ad1dc0) and VECTOR_X (0x5ad1e70). */
Record0140c1c0::Record0140c1c0()
    : unknown0(0), unknown8(-1), unknown28(0), unknown2c(), unknown90(0), unknowne4(0),
      unknowne8(0), unknownf0(), unknown120(_mm_setzero_ps()),
      unknown130(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_Y))),
      unknown140(_mm_setzero_ps()),
      unknown150(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_Y))), unknown170(0.0f),
      unknown174(0), unknown178(0),
      unknown180(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))),
      unknown190(unknown180), unknown2a0(_mm_setzero_ps())
{
    values10.resize(4);
    framesc0.resize(4);
    frames1a0.resize(4);
    values1d0.resize(4);
    units1b8.resize(4);
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j)
            unknown2c[i][j] = 0;
        unknown1e8[i] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        unknown2b0[i] = 0;
        unknown2c0[i] = 0;
        slots210.unknown0[i].v = _mm_setzero_ps();
        setLanes(slots210.unknown40[i].v, VECTOR_X);
    }
}
