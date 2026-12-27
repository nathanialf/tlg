/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_direction.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016acbe8.h"
#include "tlg_game_object0075f0b0.h"
#include "tlg_game_object016d1a08.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_pointthrough.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_record0136a480.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_up0078e160.h"
#include "tlg_game_unitdirection.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0076e0c0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5817890(D_15cb5dd, false);
Name D_5817894(D_15cb5e6, false);

/* 0x767b40: the character's base built, the members empty, then the two
 * names the carried thing is held by and the constraint's settings; the
 * vectors it starts from are this file's own copies of VECTOR_W (0x5817760) */
Object016acbe8::Object016acbe8(const Name &name) : Object00774560(name), unknown1f0(0.0f)
{
    unknown7c = 0.5f;
    namefc = Name("jt_AttachA", false);
    name100 = Name("boyA_lift_Instance", false);
    setLanes(unknown170, VECTOR_W);
    posDeltaBiasValidRangeStart = 0.1f;
    posDeltaBiasValidRangeEnd = 0.2f;
    held180.clear();
    unknown188 = 0;
    held118.clear();
    unknown150 = -1;
    ConstraintType = 0;
    both1e4 = 0;
    AutoSelectMethod = 0;
    unknown1ec = 0;
    PivotSpace = 0.4f;
    unknown218 = 0;
    unknown220 = 0;
    follow230.unknown0 = _mm_setr_ps(1.0f, 0.0f, 1.0f, 0.0f);
    follow230.unknown18 = 0.01f;
    ImpulseRatio = 1.0f;
    unknown264 = 0;
    unknown200 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
}

/* 0x76c070, slot 9: when slot 22 says so, what the object made is let go:
 * its two objects and the body's at +0x660, then each constraint, its
 * pivots put back to the origin, its bodies let go and the constraint taken
 * out of its node, then both arrays, and the body's state and name */
void Object016acbe8::slot9(const Start00774760 *)
{
    if (!slot22())
        return;
    if (held110.get()) {
        unknown120 = 0;
        held108.clear();
        held110.clear();
        unknown68->held660.clear();
    }
    unknown68->unknownc00->setUnknownb8(unknown68->unknownbf4);
    if (ConstraintType <= 2) {
        const unsigned number = both1e4 ? 2 : 1;
        for (unsigned i = 0; i < number; ++i) {
            ConstraintData *data = constraintData[i].get();
            Object016d1a08 *socket =
                data && data->isKindOf(D_5945c58) ? static_cast<Object016d1a08 *>(data) : 0;
            socket->setPivot(0, VECTOR_W);
            socket->setPivot(1, VECTOR_W);
            constraints.at(i)->clearBodyA();
            constraints.at(i)->clearBodyB();
            FUN_00c5a160(constraints.at(i));
        }
    }
    constraintData.clear(0);
    constraints.clear();
    /* bit 31, which slot 7 adds (0x76aad2), left out */
    const int value = unknown68->unknownb0c & 0x7fffffff;
    unknown68->unknownc00->setUnknown64(value);
    unknown68->name6304.release();
}

/* derived name: 0x76c940, slot 14 (word 16 at 0x16acbe8): the body put back to where it was, a quarter
 * of the height kept while the int at +0x3c is not set (0x76c966 to 0x76c9b3); where what is held asks
 * for it, turned from VECTOR_Z to the held node's direction at +0x140, laid flat, made unit (what is in
 * front of the pose's rotation where it has no length), seen from the pose's rotation and reversed
 * (0x76c9ec to 0x76ccc9); then turned and moved by the pose, as each slot 14 does */
void Object016acbe8::slot14(Pose0077bac0 *pose)
{
    unknown24.unknown18 = unknown68->unknown1b0c;
    goHome();
    if (!unknown24.unknown18)
        unknown68->position.y *= 0.25f;
    if (((held180.get() && held180.get()->carryFeatureFlags & 2) || unknown188) && unknown1ec) {
        const Float4A &standing = pose->rotationd0.xyzw;
        const Float4A front = rotationFront(standing);
        /* copied ahead of the lengths (0x76ca18, 0x76ca23), read at the call (0x76cc7f to 0x76cc8d) */
        const Float4A forward(VECTOR_Z);
        const Float4A *rows = held108.get()->localMatrix.rows;
        const Float4A &side = unknown140;
        const Float4A flat(side.x * rows[0].x + side.y * rows[1].x + side.z * rows[2].x, 0.0f,
                           side.x * rows[0].z + side.y * rows[1].z + side.z * rows[2].z, 1.0f);
        const Float4A level = normalizedOr(flat, front);
        const Float4A seen = turnedPoint(level, conjugate(standing));
        const Quaternion turned(
            Object0020d4b0(forward, Float4A(-seen.x, -seen.y, -seen.z, seen.w)).rotation);
        unknown68->rotation = turned;
    }
    if (!unknown68->unknown1330)
        follow(pose);
}

/* derived name: 0x76d6d0, slot 19 (word 21 at 0x16acbe8): when slot 22 says so, the push on what the
 * character holds. The way asked is the pose's direction at +0x70 made unit, none where the step at
 * +0x90 is under 1e-5 (0x76d709 to 0x76d7cd). While it goes on along the way of the frame before
 * (+0x200) the push eases towards 1; else the easing starts again (0x76d7f2 to 0x76d961). The step
 * times what the easing gives (between the clip's start of the impulse and 1), in the frame the held
 * node's parent stands in or the pose's, is asked of the object at +0x110 at the node's point
 * (0x76db30 to 0x76e015), and the way is kept; with nothing asked it is put back to VECTOR_W's lanes.
 * NONMATCHING: 501 instructions for 496, 2576 bytes for 2544, 483 of them in the base's order (round
 * 2838F, in a mini). Left: the step back from 1 is added as -1 where the base subtracts the 1 it holds
 * (0x76d914); that 1 is made again at 0x76d96f, where the base makes one in the new start (0x76d937);
 * the end is read a second time where the value divides (0x76d9ad), its address made on both ways
 * (0x76d824, 0x76d878); the order of one square (0x76d799) and of the sums in the two curves (0x76d8cc
 * to 0x76d8dc, 0x76da2d to 0x76da3d); registers with them. The count is ahead of the link: the
 * thread variable at 0x76df9b and 0x76e061 is a call there. */
void Object016acbe8::slot19(Pose0077bac0 *pose)
{
    if (!slot22())
        return;
    Vector0077bac0 way(0.0f, 0.0f, 0.0f);
    if (length(pose->point90) > 1e-5f) {
        const Vector0077bac0 ahead(pose->unknown70);
        way = 1.0f / sqrtf(ahead.x * ahead.x + ahead.y * ahead.y + ahead.z * ahead.z) * ahead;
    }
    const Held00773d80 *clip = pose->unknown58;
    const int asked = held180.get() && held180.get()->acceptImpulse ? 1 : unknown188;
    const float along = way.x * unknown200.x + way.y * unknown200.y + way.z * unknown200.z;
    const float eased = along < 1e-5f ? 0.0f : follow230.value();
    /* read ahead of the 1 the end is held against (0x76d8fc, 0x76d902) */
    const float elapsed = pose->unknown4; /* derived name */
    /* the end is read ahead of the test, on both ways to it (0x76d81c, 0x76d8e0) */
    const float distance = difference(1.0f, follow230.unknown20); /* derived name */
    /* one value of both questions: the zero of the new start stands ahead of the first branch
     * (0x76d90a, 0x76d90e) */
    bool onward = along >= 1e-5f; /* derived name */
    onward &= distance <= follow230.unknown18;
    if (!onward) {
        follow230.unknown14 = 0.0f;
        follow230.unknown1c = eased;
        follow230.unknown20 = 1.0f;
    }
    follow230.unknown14 += elapsed;
    if (asked) {
        float start = 1.0f;
        if (clip) {
            if (unknown264)
                start = clip->EaseImpulseOutStart;
            else
                start = clip->EaseImpulseStart;
        }
        const float ratio = follow230.value() * (1.0f - start) + start;
        const Float4A step = ratio * pose->point90;
        const float size = length(step);
        /* asked ahead of the store, which stands on both ways (0x76dadd, 0x76daf7) */
        const bool enough = size >= 1e-5f && unknown84 >= 1.0f; /* derived name */
        ImpulseRatio = ratio;
        if (enough) {
            const Float4A point = pointThrough(held108.get()->localMatrix, unknown130);
            const int lifted = held180.get() && held180.get()->carryFeatureFlags & 0x800;
            const Ref00503fb0<Object016b85e0> parent(held108.get()->parent);
            Float4A direction = parent.get() && parent.get()->parent && lifted
                                    ? turnedPoint(size * VECTOR_Z.floats(),
                                                  held108.get()->parent->parent->unknown140.xyzw)
                                    : turnedPoint(step, pose->rotation80);
            Object0020d4b0 upright;
            upright.rotation.xyzw = unitRotation();
            if (unknown68->flagsae4 & 8 ||
                (held180.get() && held180.get()->carryFeatureFlags & 0x400)) {
                upright = Object0020d4b0(rotationUp(pose->rotationd0.xyzw), unknown68->unknown2110);
                direction = turnedPoint(direction, upright.rotation.xyzw);
            }
            Float4A unit(direction);
            makeUnit(unit);
            const Object0020d4b0 turn(VECTOR_Z.floats(), unit);
            if (unknown68->unknown57d4 & 1) {
                /* the flag is tested at 0x76de67; the product is made behind it (0x76de70 to 0x76deb3)
                 * into a place of its own, [rbp - 0xf0], that no other instruction of the function
                 * names. Bound by reference the frame is the base's 0xf8, 472 instructions in its order;
                 * as a value it is 0xe8, 455 (round 2816F) */
                const Float4A &shown = /* derived name */
                    turnedPoint(Float4A(VECTOR_Z), turn.rotation.xyzw);
            }
            Record0136a480 request = {0, Float4A(VECTOR_W), Float4A(VECTOR_W), Float4A(VECTOR_W), 0,
                                      0};
            request.unknown0 = held110.get();
            request.unknown10 = turn.rotation.xyzw;
            request.unknown20 = point;
            request.unknown30 = direction;
            request.unknown40 = 0;
            /* a store of its own on each way (0x76dfdc, 0x76dfeb, 0x76dfff); the held body's
             * reference is let go ahead of the last (0x76df90 to 0x76dff3) */
            if (held180.get()) {
                if (held180.get()->rigidBody().get())
                    request.unknown44 = 2;
                else
                    request.unknown44 = held180.get()->generalImpulseTarget;
            } else {
                request.unknown44 = 0;
            }
            unknown70->arrayb0.add(request);
            unknown24.requested = 1;
            unknown200 = pose->unknown70;
            return;
        }
    }
    unknown200 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
}
