/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_game_quaternion.h"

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
    const Vector4 &axis = VECTOR_Z;
    const float wx = q->w * q->x;
    const float zx = q->z * q->x;
    const float xx = q->x * q->x;
    const float yy = q->y * q->y;
    const float wy = q->w * q->y;
    const float zy = q->z * q->y;
    const float x = 2.0f * (wy + zx) + lane(axis.v, 0);
    const float y = 2.0f * (zy - wx) + lane(axis.v, 1);
    const float z = 2.0f * (-xx - yy) + lane(axis.v, 2);
    const float w = lane(axis.v, 3);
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
// Round 1741E (single unit, not the probe module): with +0x708 a reference of its own and the control
// modes' array at +0x710 a member (tlg_game_object016a8430.h) the stores of (a) stand in the base's
// order (`vmovups ymmword [rbx+0x6b8]` then `vmovups xmmword [rbx+0x708]`, 0x2f9a2b); (b) stands.
Object016a8430::Object016a8430(const Name &name)
    : Object016b2930(name), CondorAi2Controller(), CondorAi2SlideController(), unknown6c8(0),
      CondorPathGen(), areaInformation(0), unknown728(0), unknown72c(0), unknown730(0), part738(),
      unknown740(0), unknown748(0), unknown750(0), unknown758(0), unknown768(0), unknown770(0),
      unknown778(0), unknown780(0), unknown790(0), block7c8(), unknown17d8(0x200),
      unknown17dc(0x18), unknown17e0(0), unknown18f0(0), unknown18f4(0), unknown1a40(0),
      unknown1a50(0.0f, 0.0f, 0.0f, 0.0f)
{
    setLanes(unknown1a70, VECTOR_W);
    unknown1a60 = unknown1a70;
    unknown1a80 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_002f9ed0();
}

/* derived names: the turn from the first direction to the second
 * (tlg_game_mover0059d4e0.h) */
struct Object0020d4b0 { /* derived name */
    Float4Data rotation;
};

void FUN_00208b90(Object0020d4b0 *self, float ax, float ay, float az, float bx, float by,
                  float bz); /* derived name */

/* derived names: a rotation as four rows, returned by value (func_010ef520.cpp's
 * Rows0134b9f0; read here a row at a time) */
struct Rows00315840 { /* derived name */
    Vec4 rows[4];
};

/* derived name: the rotation of a quaternion as four rows written to
 * `rows` (no return value: the base leaves rax alone), the quaternion's
 * squared length divided out, the last row this file's VECTOR_W (its
 * out-of-line copy reads this unit's copy at 0x57cd070) */
// NONMATCHING: 292 bytes for 296 (round 1516E, 2 compiles): every operation and its operands'
// order the base's; the schedule: the base forms w*z and w*x after the division and loads 1.0
// before the squares (x in xmm6 there); with the products written inline in the rows (301 bytes)
// w*z, x*z and w*y came first and x*y, y*z, w*x after the stores began
NOINLINE void FUN_0134b9f0(Rows00315840 *rows, const Float4Data &q) /* derived name */
{
    const float x = q.x;
    const float y = q.y;
    const float z = q.z;
    const float w = q.w;
    const float xx = x * x;
    const float yy = y * y;
    const float zz = z * z;
    const float ww = w * w;
    const float xy = x * y;
    const float xz = x * z;
    const float yz = y * z;
    const float wx = w * x;
    const float wy = w * y;
    const float wz = w * z;
    const float s = 1.0f / (xx + yy + zz + ww);
    lane(rows->rows[0], 0) = (xx - yy - zz + ww) * s;
    lane(rows->rows[0], 1) = 2.0f * (xy + wz) * s;
    lane(rows->rows[0], 2) = 2.0f * (xz - wy) * s;
    lane(rows->rows[0], 3) = 0.0f;
    lane(rows->rows[1], 0) = 2.0f * (xy - wz) * s;
    lane(rows->rows[1], 1) = (-xx + yy - zz + ww) * s;
    lane(rows->rows[1], 2) = 2.0f * (yz + wx) * s;
    lane(rows->rows[1], 3) = 0.0f;
    lane(rows->rows[2], 0) = 2.0f * (xz + wy) * s;
    lane(rows->rows[2], 1) = 2.0f * (yz - wx) * s;
    lane(rows->rows[2], 2) = (-xx - yy + zz + ww) * s;
    lane(rows->rows[2], 3) = 0.0f;
    rows->rows[3] = VECTOR_W.v;
}

/* derived names: the turn that brings this file's VECTOR_Z onto the
 * direction (x, y, z), then, where the point seen through its inverse lies
 * off the z axis by more than 1e-10 (squared, in x and y), turned on by
 * the turn from VECTOR_Y to that point's x and y made unit (called by
 * FUN_003128f0, FUN_004ea400 and FUN_00f40940) */
// NONMATCHING: 18/102, 466 bytes for 450 (one compile): the operations are the base's, the
// copies are not: the base copies the turn's rotation (and its negated inverse) as two 64-bit
// loads and 32-bit stores, reads VECTOR_Y as integers (`mov rax; mov edx; vmovd`), copies the
// second turn the same way and stores the result once with `vmovaps` from both paths; here the
// copies are vector moves and the product is copied out in 32-bit pieces.
Float4A FUN_00315840(const Float4Data &point, float x, float y, float z) /* derived name */
{
    const Vector4 &axis = VECTOR_Z;
    Object0020d4b0 turn;
    FUN_00208b90(&turn, lane(axis.v, 0), lane(axis.v, 1), lane(axis.v, 2), x, y, z);
    const Float4A rotation(turn.rotation);
    const Float4Data inverse = {-turn.rotation.x, -turn.rotation.y, -turn.rotation.z,
                                turn.rotation.w};
    Rows00315840 m;
    FUN_0134b9f0(&m, inverse);
    const Vec4 local = _mm_set1_ps(point.x) * m.rows[0] + _mm_set1_ps(point.y) * m.rows[1] +
                       _mm_set1_ps(point.z) * m.rows[2];
    const Vec4 squares = local * local;
    const float lengthSquared = squares[0] + squares[1];
    if (lengthSquared < 1e-10f)
        return rotation;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 up(VECTOR_Y);
    Object0020d4b0 spin;
    FUN_00208b90(&spin, up.x, up.y, up.z, scale * local[0], scale * local[1], 0.0f);
    const Float4A second(spin.rotation);
    Float4A product;
    FUN_013439c0(&product, &rotation, &second);
    return product;
}

/* derived names: the point (x, y, z) turned by the rotation, lane by lane:
 * the rotation's y and z and the point's y and z each held in every lane of
 * a vector and taken lane by lane by this file's VECTOR_MASK_XY (the mask
 * read as two 8-byte integers, each pick an address chosen and the lane read
 * through it), the w of the result zero. FUN_0134b990 and FUN_0135b050 call
 * it. */
// NONMATCHING: 476 bytes for 480 (round 1810S, 6 compiles). The base's in kind: the out pointer
// (no `mov rax` at the end), the four broadcasts' slots (y -0x40, z -0x50, the rotation's y -0x60
// and z -0x70), the mask as two 8-byte loads and the nine picks, the loads of the rotation and the
// squares and the diagonal terms in the base's order and registers (to the vpermilps of z at
// 0x315afe). Left: the base computes the six products of picks (0x315b2e to 0x315b42) before any
// other product and loads z's picks late (0x315b5e, 0x315b8a, the x lane folded); here the two
// doubled picks are loaded first and the rotation's y*w product is made before the broadcasts are
// stored; the base keeps one more register (r13, frame 0x48) for it. Lead: the list-ilp order of
// the off-diagonal terms (named terms d0..d2 after the t's: worse).
void FUN_00315a10(Float4A *out, const Float4A &rotation, float x, float y,
                  float z) /* derived name */
{
    const float qx = rotation.x;
    const float qy = rotation.y;
    const float qz = rotation.z;
    const float qw = rotation.w;
    const float xx = qx * qx;
    const float ww = qw * qw;
    const float yy = qy * qy;
    const float zz = qz * qz;
    const float wx = ww - xx; /* derived name */
    const float sx = (xx - yy - zz + ww) * x;
    const float sy = (yy - zz + wx) * y;
    const float sz = (zz - yy + wx) * z;
    const Vector4 y4(y, y, y, y);
    const Vector4 z4(z, z, z, z);
    const Vector4 qy4(qy, qy, qy, qy);
    const Vector4 qz4(qz, qz, qz, qz);
    const Vec4 a = select(qy4.v, qz4.v, VECTOR_MASK_XY);
    const Vec4 b = select(qz4.v, qy4.v, VECTOR_MASK_XY);
    const Vec4 c = select(y4.v, z4.v, VECTOR_MASK_XY);
    const float t0 = qx * lane(b, 0) - qw * lane(a, 0);
    const float t1 = qx * lane(b, 1) + qw * lane(a, 1);
    const float t2 = qx * lane(b, 2) - qw * lane(a, 2);
    const float ox = ((qz * qx + qy * qw) * lane(c, 0) + t0 * y) * 2.0f + sx;
    const float oy = sy + (qz * qy - qw * qx) * (lane(c, 1) * 2.0f) + t1 * (x * 2.0f);
    const float oz = sz + (qz * qy + qw * qx) * (lane(c, 2) * 2.0f) + t2 * (x * 2.0f);
    out->x = ox;
    out->y = oy;
    out->z = oz;
    out->w = 0.0f;
}
