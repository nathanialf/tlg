/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_aimaxes.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_debugcolor013e8e90.h"
#include "tlg_game_grip010d2370.h"
#include "tlg_game_record01490c60.h"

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
// NONMATCHING: 96/100 at the base's 450 bytes in a mini with func_00f509e0.cpp (round 1920C). The two
// points made relative by relativeTo (defined in func_00f509e0.cpp, inlined by the link) give the base's
// entry, loads and subtractions in its order; the rotation taken as the four-float vector class (the
// unit's VECTOR_W stored whole first, getRotation's quaternion copied whole, the failed arm's two 64-bit
// loads) gives its size and every copy. Left: the up point's w (`mov [rbp-0x94], eax`) is stored before
// the rotation's `vmovaps` here and after it and the two zero arguments in the base; the DAG keeps the
// stores in IR order (no combiner alias analysis on X86, DAGCombiner.cpp:11326), so the base's IR stores
// w after the rotation. Lead: the source construct that sets the up point's w after the rotation store.
void FUN_012de010(Vector4Loop &rotation, const Corner010d21a0 &corner) /* derived name */
{
    const Float4A to = relativeTo(corner.front, corner.origin.x, corner.origin.y, corner.origin.z);
    const Float4A up = relativeTo(corner.up, corner.origin.x, corner.origin.y, corner.origin.z);
    _mm_store_ps(rotation.v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(rotation);
    } else {
        const Float4A w(VECTOR_W);
        rotation.set(w.x, w.y, w.z, w.w);
    }
}

void FUN_012ddba0(const Grip010d2370 *grip, const u8 *unknown54); /* derived name */

/* NONMATCHING: 798 bytes for 777, 5 of 166 instructions equal in place. FUN_010d2370 has the same 167 instructions
 * in another unit, the addresses apart. The base hands one rotation to both calls (0x12de220, 0x12de22c); here its
 * lanes are copied between them. The lower point is stored in each arm in the base (0x12de2da, 0x12de37b); stored
 * once behind them the text is 733 bytes. The palette is made at the end and none of its entries is read (0x12de40c
 * to 0x12de4c5): which entry was asked for, and what was drawn in it, the bytes do not show. The axis as a local
 * that FUN_013533f0 writes directly was measured and is not the base's. */
void FUN_012de1e0(const Grip010d2370 *grip, Points010d2370 *above, /* derived name */
                  Points010d2370 *below)
{
    FUN_012ddba0(grip, grip->unknown54);

    Vector4Loop rotation;
    FUN_012de010(rotation, *grip->corner);
    const AxisValue01353470 axis =
        axisY(Float4A(rotation[0], rotation[1], rotation[2], rotation[3]));

    if (grip->owner->model->state->kind == 0x11) {
        const Float4A &front = grip->corner->front;
        above->points[0] = Float4A(front.x + axis.x * 0.6f, front.y + axis.y * 0.6f,
                                   front.z + axis.z * 0.6f, front.w);
        below->points[0] = Float4A(front.x - axis.x * 0.3f, front.y - axis.y * 0.3f,
                                   front.z - axis.z * 0.3f, front.w);
    } else {
        const Float4A &front = grip->corner->front;
        above->points[0] = Float4A(front.x + axis.x * 0.45f, front.y + axis.y * 0.45f,
                                   front.z + axis.z * 0.45f, front.w);
        below->points[0] = Float4A(front.x - axis.x * 0.3f, front.y - axis.y * 0.3f,
                                   front.z - axis.z * 0.3f, front.w);
    }

    const Corner010d21a0 &corner = *grip->corner;
    const Float4A middle((corner.origin.x + corner.front.x) * 0.5f,
                         (corner.origin.y + corner.front.y) * 0.5f,
                         (corner.origin.z + corner.front.z) * 0.5f, corner.origin.w);
    above->points[1] = Float4A(middle.x + axis.x * 0.45f, middle.y + axis.y * 0.45f,
                               middle.z + axis.z * 0.45f, middle.w);
    below->points[1] = Float4A(middle.x - axis.x * 0.3f, middle.y - axis.y * 0.3f,
                               middle.z - axis.z * 0.3f, middle.w);
    drawAxis(axis, debugColor(0));
}

/* derived names: FUN_012de4f0 calls this three times, once an angle of the
 * record's (index 0, 1, 2) */
void Record01490c60::FUN_012df6f0(unsigned index, Float4A &forward, Float4A &side,
                                  const Float4A &normal, const Float4A &rotation) const
{
    aimAxes(unknown2b0[index] - 5.0f, normal, rotation, forward, side);
}

/* derived names: FUN_01490c60, the constructor of the 0x2d0-byte record
 * FUN_012d2630 builds three of at a time (tlg_game_record01490c60.h), out of
 * line here: the vectors it copies are this file's VECTOR_W (0x5ad9db0),
 * VECTOR_Y (0x5ad9dc0) and VECTOR_X (0x5ad9e70). FUN_0140c1c0's source in
 * the second unit. */
Record01490c60::Record01490c60()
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
        unknown2b0[i] = 0.0f;
        unknown2c0[i] = 0;
        slots210.unknown0[i].v = _mm_setzero_ps();
        setLanes(slots210.unknown40[i].v, VECTOR_X);
    }
}

/* derived names: the direction `from` turned 20 degrees about the axis
 * across it and `to` (their cross product, `to` first), away from `to`; the
 * two of unit length. Closer than that to it, `from` is copied. The turn is
 * this file's VECTOR_W with its four lanes set: the half angle's sine as the
 * cosine a quarter turn back over VECTOR_HALF, its cosine in w. The
 * bytes of FUN_010d44c0 (func_010d4060.cpp), the same source in another unit. */
void FUN_012e0330(Float4 &out, const Float4A &from, const Float4A &to) /* derived name */
{
    const float cosine = from.x * to.x + from.y * to.y + from.z * to.z;
    const float angle =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    const float degrees = 20.0f;
    const float ax = from.x;
    const float ay = from.y;
    const float az = from.z;
    if (angle < degrees) {
        out.x = ax;
        out.y = ay;
        out.z = az;
        out.w = from.w;
        return;
    }
    const float cx = to.y * az - to.z * ay;
    const float cy = to.z * ax - to.x * az;
    const float cz = to.x * ay - to.y * ax;
    const float scale = 1.0f / sqrtf(lengthSquared(cx, cy, cz));
    const float x = cx * scale;
    const float y = cy * scale;
    const float z = cz * scale;
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    const Vector4 &half = VECTOR_HALF;
    const float hx = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float hy = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float hz = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    turn.set(x * sx, y * sy, z * sz, cw);
    out = turned(turn, Float4(to));
}

void FUN_012ddba0(Grip010d2370 *grip, u8 *unknown54); /* derived name */

// NONMATCHING: 62 of 166 instructions aligned, 25 in place, 794 bytes for 777 (round 2996F, in a mini of
// 56 units). Left: the base loads the axis's three lanes as floats (0x12de23b), ours two of them as integers;
// the axis stands at [rbp-0x40] and the rotation at [rbp-0x50] in the base, the other way round in ours.
/* derived name: the two ends of a short line through the edge's front point and through its middle, along
 * the y axis of the edge's rotation: 0.45 above (0.6 at the front for kind 17) and 0.3 below. The colour is
 * made and not read (0x12de40c). FUN_010d2370 is its bytes in another unit. */
void FUN_012de1e0(Grip010d2370 *grip, Points010d2370 &above, Points010d2370 &below)
{
    FUN_012ddba0(grip, grip->unknown54);
    Vector4Loop rotation;
    FUN_012de010(rotation, *grip->corner);
    const Float4A &up = axisY(rotation.floats());

    if (grip->owner->model->state->kind == 17) {
        const Float4A &front = grip->corner->front;
        above.points[0] =
            Float4A(front.x + up.x * 0.6f, front.y + up.y * 0.6f, front.z + up.z * 0.6f, front.w);
        const Float4A &start = grip->corner->front;
        below.points[0] =
            Float4A(start.x - up.x * 0.3f, start.y - up.y * 0.3f, start.z - up.z * 0.3f, start.w);
    } else {
        const Float4A &front = grip->corner->front;
        above.points[0] = Float4A(front.x + up.x * 0.45f, front.y + up.y * 0.45f,
                                  front.z + up.z * 0.45f, front.w);
        const Float4A &start = grip->corner->front;
        below.points[0] =
            Float4A(start.x - up.x * 0.3f, start.y - up.y * 0.3f, start.z - up.z * 0.3f, start.w);
    }

    const Corner010d21a0 &corner = *grip->corner;
    const Float4A middle((corner.origin.x + corner.front.x) * 0.5f,
                         (corner.origin.y + corner.front.y) * 0.5f,
                         (corner.origin.z + corner.front.z) * 0.5f, corner.origin.w);
    above.points[1] = Float4A(middle.x + up.x * 0.45f, middle.y + up.y * 0.45f,
                              middle.z + up.z * 0.45f, middle.w);
    below.points[1] =
        Float4A(middle.x - up.x * 0.3f, middle.y - up.y * 0.3f, middle.z - up.z * 0.3f, middle.w);
    debugColor(0);
}
