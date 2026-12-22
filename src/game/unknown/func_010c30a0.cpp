/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_clamp.h"
#include "tlg_game_object014068b0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_ease01401530.h"
#include "tlg_types.h"
#include "tlg_game_unit_x.h"

/* derived names: FUN_010c30a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad18e0(D_15cb5dd, false);
Name D_5ad18e4(D_15cb5e6, false);

/* derived names: the direction held inside the limits (FUN_013e6c90, not
 * written: it reads and writes the direction float by float); the turn that
 * takes the x axis to a direction (leaf_0140b340.cpp); a turn's share
 * (leaf_013f33a0.cpp); a rotation's z axis (FUN_0134b910) */
int FUN_013e6c90(Float4 *direction, const Float4 *limits);                        /* derived name */
void FUN_0140b340(void *out, const Float4 &value);                                /* derived name */
void FUN_013f33a0(void *result, const void *value, float scale);                  /* derived name */
void FUN_0134b910(Float4A *axis, const Float4A &rotation);                        /* derived name */
void FUN_010c38d0(Float4A *out, const Float4A *from, const Float4A *to, float t); /* derived name */

/* derived names: a point moved onto a plane given by its normal and a point
 * of it, along the normal made unit length; nothing is done for a normal
 * whose three components are all under 1e-10 in size. Local to this file
 * (the base holds one copy per file that uses it), the normal and the
 * plane's point by reference: the link passes their lanes in xmm0 to xmm5.
 * Never inlined (D106): its one call is a call (0x10c23ca). */
static NOINLINE void FUN_010c37e0(Float4A *point, const Float4A &normal,
                                  const Float4A &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    const Float4A move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4A(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

/* derived name: an angle's cosine back to degrees, the cosine kept between
 * -1 and 1 */
static inline float degreesOfCosine(float cosine)
{
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
}

/* derived name: a rotation's z axis as a direction, w 0 */
static inline Float4A directionZ(const Float4A &rotation)
{
    Float4A axis;
    FUN_0134b910(&axis, rotation);
    return Float4A(axis.x, axis.y, axis.z, 0.0f);
}

/* derived name: the angle about its own x axis that brings the rotation's y
 * axis to the other rotation's z axis, laid into the plane across it; none
 * under 0.02 degrees */
static inline float rollToward(const Float4A &rotation, const Float4A &original)
{
    const AxisValue01353470 forward = axisX(rotation);
    const AxisValue01353470 up = axisY(rotation);
    Float4A laid(up);
    FUN_010c37e0(&laid, directionZ(original), Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    const float scale = 1.0f / sqrtf(laid.x * laid.x + laid.y * laid.y + laid.z * laid.z);
    laid.x *= scale;
    laid.y *= scale;
    laid.z *= scale;
    float roll = degreesOfCosine(laid.x * up.x + laid.y * up.y + laid.z * up.z);
    if (roll > 0.02f) {
        const float cx = laid.y * forward.z - laid.z * forward.y;
        const float cy = laid.z * forward.x - laid.x * forward.z;
        const float cz = laid.x * forward.y - laid.y * forward.x;
        if (cx * up.x + cy * up.y + cz * up.z < 0.0f)
            roll = -roll;
    }
    return roll;
}

/* derived name: an angle past the inner limit let on toward the outer one
 * along the softening curve; an angle of no size or within stays. The outer
 * limits by value: the caller's copy (its slot is no other's) is stored
 * before the tests (0x10c1ed3) */
static inline float softened(const Float4 &direction, float angle, float limit, Float4 limits)
{
    const float size = fabsf(angle);
    if (size > 1e-10f && size >= limit)
        return softLimit01403bc0(angle, limit, FUN_013e8270(direction, limits));
    return angle;
}

/* derived name: the direction held inside the limits, a copy of them */
static inline void holdWithin(Float4 &direction, Float4 limits)
{
    FUN_013e6c90(&direction, &limits);
}

/* derived name: the point between two at the weight, by value */
static inline Float4A between(const Float4A &from, const Float4A &to, float weight)
{
    Float4A point;
    FUN_010c38d0(&point, &from, &to, weight);
    return point;
}

/* derived name: a share of a turn, by value */
static inline Float4A shareOf(const Float4A &turn, float share)
{
    Float4A result;
    FUN_013f33a0(&result, &turn, share);
    return result;
}

/* FUN_010c1ce0 (called twice by FUN_010b7c20): the pose's first bone copied
 * from the source pose and turned to the aimed direction. The direction is
 * taken into the bone's frame and made unit length (this unit's VECTOR_X for
 * none), its angle from the x axis softened from 0.85 of the limits on, held
 * inside the limits, taken back (kept at +0x90, its z and y at +0xc0), and
 * the bone turned about y and z by its two angles; then the bone is rolled
 * about x until its y axis is the source bone's z axis laid into the plane
 * across it. FUN_012cdb50 is its bytes in func_012cef10.cpp. */
// NONMATCHING: 2,268 bytes for 2,275 (round 2178C, measured in its twin FUN_012cdb50; was 2,223): every call, test and constant is the base's, in its order,
// and the limits' copy after the join (0x10c20cd) is made lane by lane as the base's: the softening takes the limits
// themselves, so the arm begins with the helper's local and not with the lanes' addresses. Left: (1) the direction's copy
// (0x10c2113) is two 8-byte loads in the base, the lanes of a 16-byte aligned local; a Float4 here gives one vector.
// The direction as a Float4A needs FUN_013e8270 and FUN_0140b340 to take one; (2) the limits' lanes y, z and w are read
// through addresses kept in registers here, x's in the base; (3) the slots of the direction (-0x60), the moved point
// (-0x70) and the turn (-0x90), and the registers that follow
void Aimer010c25d0::aimBase()
{
    const Bone010c25d0 &original = source->bones[0];
    Bone010c25d0 &bone = pose->bones[0];
    bone.position = original.position;
    bone.rotation = original.rotation;
    direction70 = settings->directions[index];
    direction90 = between(direction70, direction80, settings->unknown528);

    Float4 direction(turnedBack(pose->bones[0].rotation, direction90));
    const float length =
        sqrtf(direction.x * direction.x + direction.z * direction.z + direction.y * direction.y);
    if (length > 1e-10f) {
        const float scale = 1.0f / length;
        const float x = scale * direction.x, y = scale * direction.y, z = scale * direction.z;
        direction.x = x;
        direction.y = y;
        direction.z = z;
    } else {
        direction = Float4(VECTOR_X);
    }

    const float angle = degreesOfCosine(direction.x);
    if (angle > 0.02f) {
        const float limit = limitWithin(direction, limits, 0.85f);
        if (limit > angle) {
            const float held = softened(direction, angle, limit, limits);
            Float4A turn;
            FUN_0140b340(&turn, direction);
            turn = shareOf(turn, held / angle);
            setAxis(direction, axisX(turn));
        }
    }

    holdWithin(direction, limits);
    const Float4 aimed(direction);
    direction90 = turnedBy(pose->bones[0].rotation, aimed);
    unknownc0 = direction90.z;
    unknownc4 = direction90.y;

    float yaw = 0.0f;
    const float across = sqrtf(aimed.z * aimed.z + aimed.x * aimed.x);
    if (fabsf(across) > 1e-10f)
        yaw = atan2f(-aimed.z, aimed.x) * 57.295776f;
    float pitch = 0.0f;
    const float whole = sqrtf(aimed.y * aimed.y + aimed.x * aimed.x + aimed.z * aimed.z);
    if (fabsf(whole) > 1e-10f)
        pitch = atan2f(aimed.y, across) * 57.295776f;
    FUN_00fbd3b0(&pose->bones[0].rotation.xyzw, sin(0.017453292f * yaw), cos(0.017453292f * yaw),
                 1);
    FUN_00fbd3b0(&pose->bones[0].rotation.xyzw, sin(0.017453292f * pitch),
                 cos(0.017453292f * pitch), 2);

    Float4A &rotation = pose->bones[0].rotation.xyzw;
    const float roll = rollToward(rotation, source->bones[0].rotation.xyzw);
    FUN_00fbd3b0(&rotation, sin(0.017453292f * roll), cos(0.017453292f * roll), 0);
}

/* FUN_010c25d0 (called by FUN_010b7c20 after FUN_010c1ce0): the pose's
 * second bone taken from the source pose, lifted by a value kept between -1
 * and 1 (stored at +0xc8), moved by the aim's offsets, turned to look at the
 * point the offsets reach from the source bone (its up toward the first
 * bone), w made positive, or the identity when the points meet, then turned
 * about its x axis by the aim's angle. FUN_012ce440 is its bytes in
 * func_012cef10.cpp (that unit's VECTOR_ZERO and VECTOR_W), not written. */
// NONMATCHING: 133/213 (1136 bytes, base 1139; the frame, the lerp, the clamp, the offset's
// sums, the look-at, the rotation's w made positive (makeWPositive(Float4A &): the negation's
// address made once and kept in r13 across FUN_013cee80's call) and the sine/cosine tail
// equal; the sway's absolute value is a compare and select, which the selection DAG folds to the
// base's vandps, so its products are the base's: sway * up.x, sway * up.y, up.z * sway). Left:
// (a) the aim's up.z (+0x118) is read again in both arms of the +0xc4 test in the base, up.x and
// up.y come from the first arms, and the sway's x sum is term + x in the base (here x + term;
// y + term and z + term equal); the registers of the two diamonds follow. (c) the entry: the
// zero for the lift's test is made in the
// entry here (xmm12), before the clamp in the base (xmm2), and the pose pointer is read before
// the limit's floats.
// Round 1776F: FUN_013cee80 takes the four-float vector (Vector4Loop) and getRotation holds one; its lanes
// cross into this function's Float4A one by one, so the four picks are stored straight into the result where
// the base stores them into the quaternion and copies it whole (`vmovaps` 0x10c2989, 0x10c2991): 80/213, 1111 bytes. The copy
// returns when this function's rotation is the same class (the four-float merge's later stage).
// Round 1778F: getRotation takes the class; the bone's rotation (tlg_game_aim010c25d0.h, shared) is Float4A
// still, so the lanes cross here (80/213, 1111 bytes, unchanged). The member on the class takes FUN_00fbd3b0's
// parameter with it (three declarations; func_00fda5c0.cpp:179 hands it another object's Float4A member) and
// the else arm needs the unit constants typed on the class: not done.
void Aimer010c25d0::aimFirst()
{
    const Bone010c25d0 &original = source->bones[1];
    const Limit010c25d0 &limit = settings->limits[index];
    const float reach = limit.reach;
    const float floor = limit.floor;
    Bone010c25d0 &bone = pose->bones[1];
    bone.position = original.position;
    bone.rotation = original.rotation;
    const float weight = settings->weights[index];
    const float raised = floor * (1.0f - weight) + (unknown1a4 + 0.68596917f) * weight;
    float lift = raised < floor ? floor : raised;
    lift = clampTo(lift, -1.0f, 1.0f);
    lifts[0] = lift;

    const Aim010c25d0 &aim = aims[0];
    float x, y, z, step;
    if (lift >= 0.0f) {
        x = aim.up.x * lift;
        y = aim.up.y * lift;
        z = aim.up.z * lift;
        step = lift * 0.5f;
    } else {
        x = -lift * aim.down.x;
        y = -lift * aim.down.y;
        z = -lift * aim.down.z;
        step = 0.0f;
    }
    const float turn = unknownc4;
    if (turn > 0.0f) {
        const float scale = turn * 0.5f;
        x += scale * aim.down.x;
        y += scale * aim.down.y;
        z += scale * aim.down.z;
    } else {
        const float scale = turn * -0.75f;
        x += aim.up.x * scale;
        y += aim.up.y * scale;
        z += aim.up.z * scale;
    }
    const float sway = (unknownc0 < 0.0f ? -unknownc0 : unknownc0) * 0.15f;
    x += aim.up.x * sway;
    y += aim.up.y * sway;
    z += aim.up.z * sway;
    if (reach > 0.0f) {
        const float scale = (1.0f - step) * reach;
        x += scale * aim.forward.x;
        y += scale * aim.forward.y;
        z += scale * aim.forward.z;
    } else {
        const float scale = -reach;
        x += scale * aim.backward.x;
        y += scale * aim.backward.y;
        z += scale * aim.backward.z;
    }
    const Float4A to = source->bones[1].pointAt(x + aim.base.x, y + aim.base.y, z + aim.base.z);
    Pose010c25d0 *target = pose;
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &target->bones[0].position, target->bones[1].position.x,
                     target->bones[1].position.y, target->bones[1].position.z, to.x, to.y, to.z,
                     1)) {
        Vector4Loop q;
        matrix.getRotation(q);
        target->bones[1].rotation.xyzw.set(q.v[0], q.v[1], q.v[2], q.v[3]);
    } else {
        target->bones[1].rotation.xyzw = VECTOR_W;
    }

    FUN_00fbd3b0(&pose->bones[1].rotation.xyzw, sin(0.017453292f * aims[0].angle),
                 cos(0.017453292f * aims[0].angle), 0);
}

/* FUN_014068b0: the constructor of the class over which the classes at
 * 0x16d5850 and 0x16d5878 are built (tlg_game_object014068b0.h): the
 * arrays made as long as the count, which is read back after each resize */
Object014068b0::Object014068b0(int size) : owner(0), count(size)
{
    indices.resize(count);
    frames30.resize(count);
    frames48.resize(count);
}

/* FUN_01408960: slot 2 of Object014068b0 (the base's, which the classes at
 * 0x16d5850 and 0x16d7c30 call first): each frame of the array at +0x30
 * given to the pose of its index, the second vector normalized as the
 * pose's rotation (this unit's VECTOR_W when it is shorter than the
 * epsilon) and the first as the pose's vector with w 1. The vector is
 * copied through a named local, kept in the frame (the stack guard), as
 * FUN_0145a690's position is. */
// NONMATCHING: 79/86 at 356 bytes of 356 (round 1677E, 2 compiles; 20/87 at 372 before): the rotation
// copied to a local BEFORE the pose's index is read (found on the link-stage IR under the code generator
// alone, e1677/var_1408960.py: with the index's load after the four lanes' the counter's extension is
// shifted in place and x, y take the base's xmm5, xmm4). Left: z and w in each other's register (the base
// z in xmm2, w in xmm3): the four lanes' ranges are the same length, so the order is the allocator's
// tie; 14 further IR orders (the lanes' load order, the squares', the products', the index among the
// lanes) and one search run do not give it. FUN_0148d930 (func_012cef10.cpp's copy, slot 2 of
// Object0148c070, 356 bytes) is this body with that unit's VECTOR_W and waits on it.
void Object014068b0::FUN_01408960()
{
    for (unsigned i = 0; i < count; i++) {
        Model014068b0 *model = owner->model;
        const Frame016c1128 &frame = frames30.at(i);
        const Float4A rotation = frame.unknown10.xyzw;
        const int index = indices.at(i);
        model->poses[index].rotation = normalizedRotation(rotation);
        Float4A position;
        position = frame.unknown0;
        Pose014068b0 &target = model->poses[index];
        target.unknown0 = position;
        target.unknown0.w = 1.0f;
    }
}

/* derived name: the axis of a direction's smallest lane (func_0102fcb0.cpp) */
void FUN_013f3530(Float4 &out, const Float4 &direction); /* derived name */

/* derived names: a vector turned from one direction toward another by the
 * fraction `t` of the angle between them, its length the lengths' blend:
 * zero when either is shorter than 1e-30's root; where the two are parallel
 * the plain blend set and its length restored, and where that vanishes too
 * (opposite directions) the blend of the two turned a quarter about
 * FUN_013f3530's axis; otherwise the first direction turned through
 * FUN_0134b990 about the cross product by `t` of the angle (acosf of the
 * clamped cosine, in degrees), the turn's half angle's sine as the cosine a
 * quarter turn back over this file's VECTOR_HALF, its cosine in w. The
 * same text as FUN_0102ff00 (func_0102fcb0.cpp), over this file's constants. */
// NONMATCHING: round 1800F: FUN_0102ff00's text (func_0102fcb0.cpp), where its note gives what
// remains; here FUN_013f3530 is only declared, so (2) and (3) of that note apply.
// Round 1872S: the turn is built as the Float4A FUN_0134b990 takes (no cast between models): 45/296
// still, 1442 bytes for 1472 (1455 with the Vector4 and the cast).
void FUN_010c38d0(Float4A *out, const Float4A *from, const Float4A *to, float t) /* derived name */
{
    const float fromSq = from->x * from->x + from->z * from->z + from->y * from->y;
    const float toSq = to->x * to->x + to->y * to->y + to->z * to->z;
    if (fromSq < 1e-30f || toSq < 1e-30f) {
        out->set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    const float fromInv = 1.0f / sqrtf(fromSq);
    const float toInv = 1.0f / sqrtf(toSq);
    const Float4 a(from->x * fromInv, from->y * fromInv, from->z * fromInv, from->w);
    const float bx = to->x * toInv;
    const float by = to->y * toInv;
    const float bz = to->z * toInv;
    const float s = 1.0f - t;
    const float length = fromSq * fromInv * s + toSq * toInv * t;
    const float cx = a.y * bz - a.z * by;
    const float cy = a.z * bx - a.x * bz;
    const float cz = a.x * by - a.y * bx;
    const float crossSq = cx * cx + cy * cy + cz * cz;
    Float4 p;
    if (crossSq < 1e-30f) {
        out->set(s * from->x + t * to->x, s * from->y + t * to->y, s * from->z + t * to->z,
                 s * from->w + t * to->w);
        float sq = out->x * out->x + out->y * out->y + out->z * out->z;
        if (sq < 1e-30f) {
            FUN_013f3530(p, a);
            const float ux = p.y * a.z - p.z * a.y;
            const float uy = p.z * a.x - p.x * a.z;
            const float uz = p.x * a.y - p.y * a.x;
            const float vx = by * p.z - bz * p.y;
            const float vy = bz * p.x - bx * p.z;
            const float vz = bx * p.y - by * p.x;
            out->set(ux * s + vx * t, uy * s + vy * t, uz * s + vz * t, 0.0f);
            sq = out->x * out->x + out->y * out->y + out->z * out->z;
        }
        const float scale = (sq < 1e-30f ? 0.0f : 1.0f / sqrtf(sq)) * length;
        out->x = out->x * scale;
        out->y = out->y * scale;
        out->z = out->z * scale;
        return;
    }
    const float crossInv = 1.0f / sqrtf(crossSq);
    const float x = cx * crossInv;
    const float y = cy * crossInv;
    const float z = cz * crossInv;
    const float cosine = a.x * bx + a.y * by + a.z * bz;
    const float degrees =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f * t;
    const Vector4 &half = VECTOR_HALF;
    const float hx = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float hy = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float hz = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    const Float4A turn(x * sx, y * sy, z * sz, cw);
    out->set(a.x, a.y, a.z, a.w);
    FUN_0134b990(&turn, out);
    out->set(length * out->x, length * out->y, length * out->z, out->w);
}

/* derived names: FUN_013d0100's shape (leaf_013d0100.cpp) with this file's
 * VECTOR_X as the axis (`lea rsi` of the copy 0x5ad1770 at 0x140c03e): the
 * vector FUN_00f541c0 makes of the value's three lanes (read at 0x140c030..
 * 0x140c039), assigned to the result with one aligned move (0x140c04f), the
 * result returned (`mov rax, rbx`, 0x140c05c). FUN_0140b340 reads through
 * the returned reference.
 * kept out of line (NOINLINE, D106): the base calls it at both its sites
 * (k106.tsv, round 1864S), 94 bytes: under the link's threshold, so this
 * build would inline it at a written call */
NOINLINE const Float4Data &FUN_0140c010(Float4A &result, const Float4 &value) /* derived name */
{
    result = FUN_00f541c0(VECTOR_X.data(), value.x, value.y, value.z);
    return result;
}

/* derived names: how far a value has gone from one limit to another, kept
 * between them (the limits in either order as given: FUN_01408b10
 * hands them falling, -0.5 to -1, so a value below -0.5 gives 0) */
static inline float progress(float value, float from, float to) /* derived name */
{
    return (clampTo(value, from, to) - from) / (to - from);
}

/* derived names: the four frames of the class with four indices, moved and
 * turned by the amounts of its side (called in this order by FUN_010b7c20) */
void Member014068b0x390::moveFirst()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float a = amounts[4];
    const float b = amounts[5];
    const float c = amounts[0];
    const float d = amounts[1];
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    if (a >= 0.0f) {
        add(position.data(), scaled(offsets[0], a));
        add(angles.data(), scaled(offsets[1], a));
    } else {
        add(position.data(), scaled(offsets[2], -a));
        add(angles.data(), scaled(offsets[3], -a));
    }
    if (b >= 0.0f) {
        add(position.data(), scaled(offsets[4], b));
        add(angles.data(), scaled(offsets[5], b));
    } else {
        if (b >= -0.5f)
            add(position.data(), scaled(offsets[6], b / -0.5f));
        else
            add(position.data(), blended(offsets[6], offsets[7], progress(b, -0.5f, -1.0f)));
        add(angles.data(), scaled(offsets[8], -b));
    }
    if (c >= 0.0f)
        add(position.data(), scaled(offsets[9], c));
    else
        add(position.data(), scaled(offsets[10], -c));
    if (d >= 0.0f) {
        add(position.data(), scaled(offsets[11], d));
        add(angles.data(), scaled(offsets[12], d));
    } else {
        add(position.data(), scaled(offsets[13], -d));
        add(angles.data(), scaled(offsets[14], -d));
    }
    Frame016c1128 local;
    local.unknown0 = position;
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(0), frames30.at(0), local);
}

void Member014068b0x390::moveSecond()
{
    const float *amounts = owner->sides[side].amounts;
    const float a = amounts[4];
    const float b = amounts[5];
    const float c = amounts[6];
    const float d = amounts[7];
    const float e = amounts[0];
    const float f = amounts[1] + turned->amountc8 * -0.5f;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    addScaled(x, y, z, a, offsets[15]);
    addScaled(angles, a, offsets[16]);
    addScaled(x, y, z, b, offsets[17]);
    addScaled(angles, b, offsets[18]);
    addScaled(x, y, z, c, offsets[19]);
    addScaled(angles, c, offsets[20]);
    addScaled(x, y, z, d, offsets[21]);
    addScaled(angles, d, offsets[22]);
    addScaled(x, y, z, e, offsets[23]);
    addScaled(angles, e, offsets[24]);
    const float turn = clampTo(f, -1.0f, 1.0f);
    addScaled(x, y, z, turn, offsets[25]);
    addScaled(angles, turn, offsets[26]);
    Frame016c1128 local;
    local.unknown0.set(x, y, z, 0.0f);
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(1), frames30.at(1), local);
}

void Member014068b0x390::moveThird()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float a = amounts[4];
    const float b = amounts[5];
    const float c = amounts[6];
    const float d = amounts[7];
    const float e = amounts[0];
    const float f = amounts[1];
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    const float raise = clampTo(c + a * 0.2f, -1.0f, 1.0f); /* derived name */
    if (raise >= 0.0f)
        add(position, scaled(offsets[27], raise));
    else
        add(position, scaled(offsets[28], -raise));
    add(angles, scaled(offsets[32], raise));
    const float turn = clampTo(d + b * 0.2f, -1.0f, 1.0f);
    if (turn >= 0.0f) {
        add(position, scaled(offsets[30], turn));
        add(angles, scaled(offsets[31], turn));
    } else {
        add(position, scaled(offsets[32], -turn));
        add(angles, scaled(offsets[33], -turn));
    }
    if (e >= 0.0f)
        add(position, scaled(offsets[34], e));
    else
        add(position, scaled(offsets[35], -e));
    add(angles, scaled(offsets[36], e));
    if (turn >= 0.0f) {
        add(position, scaled(offsets[37], f));
        add(angles, scaled(offsets[38], f));
    } else {
        add(position, scaled(offsets[39], -f));
        add(angles, scaled(offsets[40], -f));
    }
    Frame016c1128 local;
    local.unknown0 = position;
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(2), frames30.at(2), local);
}

void Member014068b0x390::moveFourth()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float c = amounts[6];
    const float d = amounts[7];
    const float e = amounts[10];
    const float f = amounts[11];
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    const float a = (e + c) * 0.5f;
    if (a <= 0.0f) {
        add(position.data(), scaled(offsets[44], -a));
        add(angles.data(), scaled(offsets[45], -a));
    } else {
        if (a > 0.5f)
            add(position.data(), blended(offsets[41], offsets[42], progress(a, 0.5f, 1.0f)));
        else
            add(position.data(), scaled(offsets[41], a / 0.5f));
        add(angles.data(), scaled(offsets[43], a));
    }
    const float b = (d - f) * 0.5f;
    if (b > 0.0f) {
        add(position.data(), scaled(offsets[46], b));
        add(angles.data(), scaled(offsets[47], b));
    } else {
        add(position.data(), scaled(offsets[48], -b));
        add(angles.data(), scaled(offsets[49], -b));
    }
    Frame016c1128 local;
    local.unknown0 = position;
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(3), frames30.at(3), local);
}

/* derived names: the first two frames of the class with six indices, moved
 * and turned the same way, with the owner's amount at +0x16c besides */
void Object01406b30::moveFirst()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float a = amounts[8];
    const float b = amounts[9];
    const float c = amounts[2];
    const float d = amounts[3];
    const float e = from->amount16c;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    addScaled(x, y, z, a, offset(0));
    addScaled(angles, a, offset(1));
    addScaled(x, y, z, b, offset(2));
    addScaled(angles, b, offset(3));
    addScaled(x, y, z, c, offset(4));
    addScaled(angles, c, offset(5));
    addScaled(x, y, z, d, offset(6));
    addScaled(angles, d, offset(7));
    addScaled(x, y, z, e, offset(8));
    addScaled(angles, e, offset(9));
    Frame016c1128 local;
    local.unknown0.set(x, y, z, 0.0f);
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(0), frames30.at(0), local);
}

void Object01406b30::moveSecond()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float a = amounts[8];
    const float b = amounts[9];
    const float c = amounts[10];
    const float d = amounts[11];
    const float e = amounts[2];
    const float f = amounts[3];
    const float g = from->amount16c;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    addSigned(x, y, z, a, offset(10), offset(11));
    addScaled(angles, a, offset(12));
    addSigned(x, y, z, b, offset(13), offset(14));
    addScaled(angles, b, offset(15));
    addSigned(x, y, z, c, offset(16), offset(17));
    addScaled(angles, a, offset(18));
    addSigned(x, y, z, d, offset(19), offset(20));
    addScaled(angles, b, offset(21));
    addSigned(x, y, z, e, offset(22), offset(23));
    addScaled(angles, e, offset(24));
    addSigned(x, y, z, f, offset(25), offset(26));
    addScaled(angles, e, offset(27));
    addScaled(x, y, z, g, offset(28));
    addScaled(angles, g, offset(29));
    Frame016c1128 local;
    local.unknown0.set(x, y, z, 0.0f);
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(1), frames30.at(1), local);
}

/* derived names: the third and the fourth frame of the class with six indices: the first of
 * the two moved and turned by the side's amounts, the second only turned */
void Object01406b30::moveSecondPair()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float a = amounts[8];
    const float b = amounts[9];
    const float c = amounts[10];
    const float d = amounts[11];
    const float e = amounts[2];
    const float f = amounts[3];
    const float g = from->amount16c;
    const float h = amounts[4];
    const float i = amounts[5];
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    Frame016c1128 local;
    Float4A &rotation = local.unknown10.xyzw;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    addSigned(x, y, z, a, offset(30), offset(31));
    addScaled(angles, a, offset(32));
    addSigned(x, y, z, b, offset(33), offset(34));
    addScaled(angles, b, offset(35));
    addSigned(x, y, z, c, offset(36), offset(37));
    addScaled(angles, a, offset(38));
    addSigned(x, y, z, d, offset(39), offset(40));
    addScaled(angles, b, offset(41));
    addSigned(x, y, z, e, offset(42), offset(43));
    addScaled(angles, e, offset(44));
    addSigned(x, y, z, f, offset(45), offset(46));
    addScaled(angles, e, offset(47));
    addScaled(x, y, z, g, offset(48));
    addScaled(angles, g, offset(49));
    local.unknown0.set(x, y, z, 0.0f);
    FUN_00fc6e40(&rotation, &angles);
    place(frames30.at(2), frames30.at(2), local);
    angles.set(0.0f, 0.0f, 0.0f, 0.0f);
    addScaled(angles, a, offset(50));
    addScaled(angles, b, offset(51));
    addScaled(angles, c, offset(52));
    addScaled(angles, d, offset(53));
    addScaled(angles, h, offset(54));
    addScaled(angles, i, offset(55));
    local.unknown0.set(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_00fc6e40(&rotation, &angles);
    place(frames30.at(3), frames30.at(3), local);
}

/* derived names: the last two frames likewise: the first of the two only moved */
void Object01406b30::moveThirdPair()
{
    const Owner014068b0 *from = owner;
    const float *amounts = from->sides[side].amounts;
    const float a = amounts[8];
    const float b = amounts[9];
    const float c = amounts[10];
    const float d = amounts[11];
    const float e = amounts[2];
    const float f = amounts[3];
    const float g = from->amount16c;
    const float h = amounts[4];
    const float i = amounts[5];
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    Frame016c1128 local;
    Float4A &rotation = local.unknown10.xyzw;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    addSigned(x, y, z, a, offset(60), offset(61));
    addSigned(x, y, z, b, offset(62), offset(63));
    addSigned(x, y, z, c, offset(56), offset(57));
    addSigned(x, y, z, d, offset(58), offset(59));
    addSigned(x, y, z, e, offset(64), offset(65));
    addSigned(x, y, z, f, offset(66), offset(67));
    addScaled(x, y, z, g, offset(68));
    local.unknown0.set(x, y, z, 0.0f);
    FUN_00fc6e40(&rotation, &angles);
    place(frames30.at(4), frames30.at(4), local);
    angles.set(0.0f, 0.0f, 0.0f, 0.0f);
    addScaled(angles, c, offset(71));
    addScaled(angles, d, offset(72));
    addScaled(angles, h, offset(73));
    addScaled(angles, i, offset(74));
    local.unknown0.set(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_00fc6e40(&rotation, &angles);
    place(frames30.at(5), frames30.at(5), local);
}

/* derived names: frame `bone` moved and turned by the owner's amount at
 * +0x140 and two of its side's (called twice by FUN_010b7c20: bones 7 and 8,
 * sides 0 and 1) */
void Object016d5850::swingFrame(int bone, int side)
{
    const Owner014068b0 *from = owner;
    const float a = from->amount140;
    const float b = from->sides[side].amounts[10];
    const float c = from->sides[side].amounts[11];
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    const Swing014068b0 *swing = swings[side];
    if (a >= 0.0f) {
        add(position.data(), scaled(swing[0].positionUp, a));
        add(angles.data(), scaled(swing[0].anglesUp, a));
    } else {
        add(position.data(), scaled(swing[0].positionDown, -a));
        add(angles.data(), scaled(swing[0].anglesDown, -a));
    }
    if (b >= 0.0f) {
        add(position.data(), scaled(swing[1].positionUp, b));
        add(angles.data(), scaled(swing[1].anglesUp, b));
    } else {
        add(position.data(), scaled(swing[1].positionDown, -b));
        add(angles.data(), scaled(swing[1].anglesDown, -b));
    }
    if (c >= 0.0f) {
        add(position.data(), scaled(swing[2].positionUp, c));
        add(angles.data(), scaled(swing[2].anglesUp, c));
    } else {
        add(position.data(), scaled(swing[2].positionDown, -c));
        add(angles.data(), scaled(swing[2].anglesDown, -c));
    }
    Frame016c1128 local;
    local.unknown0 = position;
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(bone), frames30.at(bone), local);
}

/* derived names: frame `bone` moved and turned by the owner's amount at
 * +0x16c, and moved up or down by one of its side's (called twice by
 * FUN_010b7c20: bones 4 and 5, sides 0 and 1) */
void Member014068b0x260::reachFrame(u8 bone, u64 side)
{
    const float a = owner->amount16c;
    const float b = owner->sides[side].amounts[5];
    const Reach014068b0 &reach = reaches[side];
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    Float4A angles(0.0f, 0.0f, 0.0f, 0.0f);
    addScaled(x, y, z, a, reach.rest.position);
    addScaled(angles, a, reach.rest.angles);
    addSigned(x, y, z, b, reach.up, reach.down);
    Frame016c1128 local;
    local.unknown0.set(x, y, z, 0.0f);
    FUN_00fc6e40(&local.unknown10.xyzw, &angles);
    place(frames30.at(bone), frames30.at(bone), local);
}

/* derived names: the turn of each of the three bones' rotations from its
 * rest, the largest taken (the least w of the products, each made not
 * negative): whether it is over 18 degrees, and its share of 45 */
void Member014068b0x170::measureTurn()
{
    Float4A rotation;
    rotation = VECTOR_W.floats();
    Float4A turn;
    turn = VECTOR_W.floats();
    float cosine = 1.0f;
    for (int i = 0; i < 3; ++i) {
        rotation = owner->model->poses[indices.at(i)].rotation;
        makeWPositive(rotation);
        const Float4A &rest = rests[i];
        const Float4A back(-rest.x, -rest.y, -rest.z, rest.w);
        FUN_013439c0(&turn, &back, &rotation);
        makeWPositive(turn);
        cosine = turn.w < cosine ? turn.w : cosine;
    }
    const float angle =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 2.0f * 57.295776f;
    turned160 = angle > 18.0f;
    const float share = angle / 45.0f;
    share164 = share < 1.0f ? share : 1.0f;
}

/* derived name: the angle in degrees between two vectors given the product
 * of their lengths. The two are taken by value: their lanes are read again
 * for the dot product, x, y and z in turn, so the vector's comes first in
 * each of its products and x's product first in the sum (0x10c3534,
 * 0x10c3539, 0x10c353d, 0x10c356a and their twins at 0x12cf3a4).
 * The plain statement is excluded by those bytes: written without the helper
 * it reads the axis's lanes first (195 of FUN_012cf2a0's 200 instructions
 * equal, 0x12cf3a4, 0x12cf3a9, 0x12cf3ad and the sum at 0x12cf3da), with it
 * 200 of 200. */
static inline float degreesBetween(Float4A from, Float4A to, float lengths) /* derived name */
{
    return degreesOfCosine((from.x * to.x + from.y * to.y + from.z * to.z) / lengths);
}

/* derived names: a vector whose angle from this file's VECTOR_X is `limit`
 * degrees or more turned back about the cross product of the two (VECTOR_Z
 * where they are parallel): the turn is `limit` times one and the share of
 * the way from the limit to 180 degrees the angle is past it (the share
 * is 0 at 180 degrees), built over VECTOR_W as FUN_00f54500's
 * (func_00f509e0.cpp); the length is kept and w is the turned axis's.
 * Nothing is changed for a vector shorter than 1e-5 or inside the limit. */
void FUN_010c3430(Float4A *vector, float limit) /* derived name */
{
    const float length =
        sqrtf(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    const Float4 forward(unitX());
    if (fabsf(length) <= 1e-5f)
        return;
    const float lengths =
        sqrtf(forward.x * forward.x + forward.y * forward.y + forward.z * forward.z) * length;
    float degrees = 0.0f;
    if (lengths >= 1e-10f)
        degrees = degreesBetween(*vector, forward, lengths);
    if (degrees < limit)
        return;
    const float share = (limit - degrees) / (180.0f - limit) + 1.0f;
    Float4 axis(forward.y * vector->z - forward.z * vector->y,
                forward.z * vector->x - forward.x * vector->z,
                forward.x * vector->y - forward.y * vector->x, 0.0f);
    const float square = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (square < 1e-5f) {
        axis = Float4(VECTOR_Z);
    } else {
        const float scale = 1.0f / sqrtf(square);
        axis = Float4(axis.x * scale, axis.y * scale, axis.z * scale, 0.0f);
    }
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    const float turnDegrees = share * limit;
    const Vector4 &half = VECTOR_HALF;
    const float backX = turnDegrees * lane(half.v, 0) - 90.0f;
    const float backY = turnDegrees * lane(half.v, 1) - 90.0f;
    const float backZ = turnDegrees * lane(half.v, 2) - 90.0f;
    const float hx = backX * 0.017453292f;
    const float hy = backY * 0.017453292f;
    const float hz = backZ * 0.017453292f;
    const float hw = turnDegrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    turn.set(axis.x * sx, axis.y * sy, axis.z * sz, cw);
    const AxisValue01353470 turned = axisX(turn);
    vector->set(length * turned.x, length * turned.y, length * turned.z, turned.w);
}
