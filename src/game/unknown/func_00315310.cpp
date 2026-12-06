/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_00315310 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 11 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15646bf[30];
extern const char D_1565a3d[7];
extern const char D_1570b4e[10];
extern const char D_15a5ce3[12];
extern const char D_15be169[5];
extern const char D_15c6d3c[6];
extern const char D_15c6d42[16];
extern const char D_15c83d7[6];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cd220(D_15ca420, false);
Name D_57cd224(D_15cb5dd, false);
Name D_57cd228(D_15cb5e6, false);
Name D_57cc6d0(D_15be169, false);
Name D_57cc6d4(D_1565a3d, false);
Name D_57cc6d8(D_15c83d7, false);
Name D_57cd0c8(D_1570b4e, false);
Name D_57cd0cc(D_15a5ce3, false);
Name D_57cd0f0(D_15c6d3c, false);
Name D_57cd0f4(D_15c6d42, false);
Name D_57cd0d0(D_15646bf, false);

/* derived names: a rotation as a quaternion, x, y, z and w (leaf_00616e70.cpp
 * also gives it 16-byte alignment; read here lane by lane only) */
struct Quaternion { /* derived name */
    float x, y, z, w;
};

/* derived name: FUN_0134b910, the z axis the rotation turns this file's
 * VECTOR_Z into: twice the rotation's terms added to VECTOR_Z's x, y and z
 * lane by lane, its w copied; out pointer first, nothing returned */
// NONMATCHING: 123 bytes, size and operations equal, the products in the
// base's order (round 1014S, three compiles: the results kept in locals
// until the stores, as the base loads everything first); left the load
// order (base x, z, w, y; here w, x, z, y) and with it every register and
// each product's operand order (base w*x in xmm4*xmm0)
void FUN_0134b910(Float4 *out, const Quaternion *q) /* derived name */
{
    const Float4Data &axis = reinterpret_cast<const Float4Data &>(VECTOR_Z);
    const float wx = q->w * q->x;
    const float zx = q->z * q->x;
    const float xx = q->x * q->x;
    const float yy = q->y * q->y;
    const float wy = q->w * q->y;
    const float zy = q->z * q->y;
    const float x = 2.0f * (wy + zx) + axis.x;
    const float y = 2.0f * (zy - wx) + axis.y;
    const float z = 2.0f * (-xx - yy) + axis.z;
    const float w = axis.w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/* FUN_002f9860, the constructor: the base (Object016b2930's, 0xa8b610),
 * the members in order (the arrays' owner from the calling thread's heap,
 * the block at +0x7c8 cleared with memset), this unit's VECTOR_W (0x57cd070,
 * config/header_statics.base.txt: the constructor's unit is this one) set
 * lane by lane at +0x1a70 and copied from there to +0x1a60, then
 * FUN_002f9ed0 (a tail call) */
// NONMATCHING: 1642 bytes in a probe module (c1083/p9860.sh, with currentHeapIndex's unit) against
// 1645, 270 of 283 instructions equal (round 1083C): (a) the pointers at +0x6b8 and the slot at
// +0x708: the base stores +0x6b8 (ymm) before +0x708 (xmm) and +0x718 after the heap's TLS address,
// here +0x708 and +0x718 come first; (b) +0x17d8 and +0x17dc (0x200, 0x18) stay two dword stores in
// the base, merged here into one qword (MergeConsecutiveStores reaches them from the end of the
// store run; eight named slots in place of the array give the same).
Object016a8430::Object016a8430(const Name &name)
    : Object016b2930(name), unknown6b8(0), unknown6c0(0), unknown6c8(0), unknown6d0(0),
      unknown6f8(0), unknown728(0), unknown72c(0), unknown730(0), unknown738(0), unknown740(0),
      unknown748(0), unknown750(0), unknown758(0), unknown768(0), unknown770(0), unknown778(0),
      unknown780(0), unknown790(0), block7c8(), unknown17d8(0x200), unknown17dc(0x18),
      unknown17e0(0), unknown18f0(0), unknown18f4(0), unknown1a40(0),
      unknown1a50(0.0f, 0.0f, 0.0f, 0.0f)
{
    setLanes(unknown1a70, VECTOR_W);
    unknown1a60 = unknown1a70;
    unknown1a80 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_002f9ed0();
}
