/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_aim010c25d0.h"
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
    if (FUN_00f52470(&matrix, &target->bones[0].position, 1, target->bones[1].position.x,
                     target->bones[1].position.y, target->bones[1].position.z, to.x, to.y, to.z)) {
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
        const Float4A rotation = reinterpret_cast<const Float4A &>(frame.unknown10);
        const int index = indices.at(i);
        model->poses[index].rotation = normalizedRotation(rotation);
        Float4A position;
        position = reinterpret_cast<const Float4A &>(frame.unknown0);
        Pose014068b0 &target = model->poses[index];
        target.unknown0 = position;
        target.unknown0.w = 1.0f;
    }
}
