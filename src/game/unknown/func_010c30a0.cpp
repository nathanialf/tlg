/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_clamp.h"
#include "tlg_game_object014068b0.h"

/* derived names: FUN_010c30a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad18e0(D_15cb5dd, false);
Name D_5ad18e4(D_15cb5e6, false);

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
        target->bones[1].rotation.set(q.v[0], q.v[1], q.v[2], q.v[3]);
    } else {
        target->bones[1].rotation = VECTOR_W;
    }

    FUN_00fbd3b0(&pose->bones[1].rotation, sin(0.017453292f * aims[0].angle),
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
void FUN_010c38d0(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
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
