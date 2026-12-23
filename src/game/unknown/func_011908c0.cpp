/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0143e060.h"
#include "tlg_game_object016c18c8.h"
#include "tlg_game_object016d4d28.h" /* offsetFrom, underParent */
#include "tlg_game_placeframe.h"
#include "tlg_game_clamp.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_reach013ff4e0.h"
#include "tlg_game_limb01459630.h"

/* derived names: FUN_011908c0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c8d04[24];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad5500(D_15cb5dd, false);
Name D_5ad5504(D_15cb5e6, false);

/* FUN_01449630: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_01175460, FUN_01449250). */
template void Array05943280<Element01449630>::resize(unsigned);

/* FUN_01449940 */
template void Array05943280<FrameEntry011908c0>::resize(unsigned);

/* FUN_01449170 */
FrameSet011908c0::FrameSet011908c0()
{
    frames.resize(4);
}

/* derived name: slot 0 of Object016d6270, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical ones of Part016d6270 and
 * Whole016d6270 (tlg_game_object0143e060.h) */
void Object016d6270::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01452f10: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6270::Object016d6270(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        frames40[key].resetSecond();
    }
}

/* FUN_01449250: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6 (FUN_0143d790's bytes, func_01165170.cpp,
 * with this file's part and element). Called twice by the holder's
 * constructor FUN_01175460 */
Object016d6298::Object016d6298()
    : Object016d6270(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108()
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0.0f;
    unknowne8 = 1;
    unknowne0 = 2;
    unknowne4 = 0;
    recordsc8.resize(2);
    unknown110[0] = 0.98f;
    unknown110[1] = 0.992f;
    unknown110[2] = 0.25f;
    unknown110[3] = 0.35f;
    slot6();
}

/* FUN_01449710: the same over the other class, two frame entries, then
 * slot 10 (FUN_0143dc50's bytes) */
Object016d62e8::Object016d62e8()
    : Object016d6270(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c()
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0.0f;
    unknowne8 = 1;
    unknowne0 = 2;
    unknowne4 = 0;
    entries.resize(2);
    unknown114 = 0.25f;
    unknown118 = 0.35f;
    slot10();
}

/* derived name: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W: every frame set of the poser made `count` frames long */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void FUN_01449480(FramePoser013fccf0 *self, int count) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

/* derived names: FUN_01175460, the holder's constructor (made by
 * FUN_01175300): the two bases, the tuning values, the members built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (Object016c1520's constructor, func_010ef520.cpp, with this
 * class's members) */
// NONMATCHING: draft (round 986C) from FUN_01078df0's model: the four frame
// sets from +0x3a0 (FUN_01449170), the part at +0x5b0 (FUN_01452f10, seven
// keys), the twin tracks from +0x1430 (FUN_01449250 / FUN_01449710,
// FUN_01449480 for four frames, the resizes FUN_01449630 / FUN_01449940),
// the part at +0x1b30 and the tail are the base's; the members from +0x208
// to +0x3a0 and +0x690 to +0x1430 (the slot-call pairs, 0x14b03b8 seven
// times), the track fields from +0x128 not listed in the header, the frame
// sets of the member at +0x1b30 (0x13e71b0) and the tuning values are not
// written.
Object016c18c8::Object016c18c8(const Name &name) : Object00c1b7f0(name), unknown194(), unknown1c0()
{
    done1dc = false;
    unknown1e0 = -1;
    unknown1e4 = -1;
    active1e8 = 0;
    unknown1ec = 0;
    name1d8 = Name(D_15c8d04, false);
    registry = 0;
    unknown208 = 0;
    unknown210 = 0;
}

/* slot 6: the current entry's second frame turned from the direction to
 * its third frame toward the direction to the target's position, then its
 * third frame the target and its fourth the next (FUN_014622f0's body,
 * func_011af640.cpp) */
void Object016d62e8::FUN_01456bb0(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry011908c0 &entry = entries.at(unknowne8);
    const Float4A &second = entry.frames[1].unknown0; /* derived name */
    const Float4 origin(second.x, second.y, second.z, second.w);
    Float4 from = direction(origin, entry.frames[2].unknown0);
    Float4 to = direction(origin, target.unknown0);
    Float4A turn;
    FUN_01401f60(&turn, &from, to);
    FUN_013cf1d0(&entries.at(unknowne8).frames[1].unknown10.xyzw, turn);
    setFrame(entries.at(unknowne8).frames[2], target);
    setFrame(entries.at(unknowne8).frames[3], next);
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_01191070(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const Float4A to = relativeTo(*target, x, y, z);
    Float4A up = relativeTo(*vector, x, y, z);
    const float dot = to.x * up.x + to.y * up.y + to.z * up.z;
    const float lengths =
        sqrtf(lengthSquared(to.x, to.y, to.z)) * sqrtf(lengthSquared(up.x, up.y, up.z));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.295776f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const Vector0077bac0 turned =
            toUp * Vector0077bac0(up) + toAxis * Vector0077bac0(axisX, axisY, axisZ);
        up.set(turned.x, turned.y, turned.z, vector->w);
        makeUnit(up);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}

/* slot 5, FUN_01454df0: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d6298::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown110[2];
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown110[3];
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}

/* slot 7, FUN_01455350: FUN_013ff4e0's body (func_0108cf60.cpp) */
void Object016d62e8::slot7(const Frame016c1128 &target)
{
    const Float4A &goal = target.unknown0;                          /* derived name */
    const Float4A &root = entries.at(unknowne8).frames[1].unknown0; /* derived name */
    Float4 toEnd(relativeTo(entries.at(unknowne8).frames[3].unknown0, root.x, root.y,
                            root.z));                                         /* derived name */
    Float4 toGoal(goal.x - root.x, goal.y - root.y, goal.z - root.z, goal.w); /* derived name */
    const float endLength = sqrtf(lengthSquared(toEnd.x, toEnd.y, toEnd.z));
    const float goalLength = sqrtf(lengthSquared(toGoal.x, toGoal.y, toGoal.z));
    if (endLength > 1e-10f) {
        const float scale = 1.0f / endLength;
        const float x = scale * toEnd.x, y = scale * toEnd.y, z = scale * toEnd.z;
        toEnd.x = x;
        toEnd.y = y;
        toEnd.z = z;
    }
    if (goalLength > 1e-10f) {
        const float scale = 1.0f / goalLength;
        const float x = scale * toGoal.x, y = scale * toGoal.y, z = scale * toGoal.z;
        toGoal.x = x;
        toGoal.y = y;
        toGoal.z = z;
    }
    const float stretch = endLength <= 1e-10f ? 1.0f : goalLength / endLength; /* derived name */
    {
        Float4A turn;
        FUN_01401f60(&turn, &toEnd, toGoal);
        FUN_013cf1d0(&entries.at(unknowne8).frames[1].unknown10.xyzw, turn);
        takeOff(entries.at(unknowne8).frames[2].unknown0, entries.at(unknowne8).frames[1].unknown0);
        turnBy(entries.at(unknowne8).frames[2].unknown0, turn);
        scaleBy(entries.at(unknowne8).frames[2].unknown0, stretch);
        putOn(entries.at(unknowne8).frames[2].unknown0, entries.at(unknowne8).frames[1].unknown0);
        FUN_013cf1d0(&entries.at(unknowne8).frames[2].unknown10.xyzw, turn);
    }
    FUN_01455d80(entries.at(unknowne8).frames, 2, goal);
    Frame016c1128 &middle = entries.at(unknowne8).frames[2];      /* derived name */
    const AxisValue01353470 along = axisX(middle.unknown10.xyzw); /* derived name */
    const float backX = values80[4] * along.x, backY = values80[4] * along.y,
                backZ = values80[4] * along.z; /* derived names */
    middle.unknown0 = Float4A(goal.x - backX, goal.y - backY, goal.z - backZ, goal.w);
    if (endLength > 1e-10f) {
        const float part = (stretch - 1.0f) * 0.5f + 1.0f;                /* derived name */
        const Float4A &first = entries.at(unknowne8).frames[1].unknown0;  /* derived name */
        const Float4A &second = entries.at(unknowne8).frames[2].unknown0; /* derived name */
        const Float4 start(first);                                        /* derived name */
        const float dx = second.x - start.x, dy = second.y - start.y, dz = second.z - start.z;
        const float x = dx * part, y = dy * part, z = dz * part;
        Float4 toPole;                                                           /* derived name */
        const Float4A stretched(first.x + x, first.y + y, first.z + z, first.w); /* derived name */
        const Float4 origin(goal);                                               /* derived name */
        toPole = direction(origin, stretched);
        Float4 toMiddle(second.x - goal.x, second.y - goal.y, second.z - goal.z,
                        second.w); /* derived name */
        makeUnit(toMiddle);
        const Float4 from(toMiddle); /* derived name */
        const float cosine = toPole.x * from.x + toPole.y * from.y + toPole.z * from.z;
        const float angle =
            acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
        Float4A bend; /* derived name */
        if (angle > 12.0f) {
            const float eased = softLimit01403bc0(angle, 12.0f, 20.0f); /* derived name */
            FUN_01401f60(&bend, &from, toPole);
            bend = scaledTurn(bend, eased / angle);
            toPole = turned(bend, toMiddle);
        }
        const Float4A swung(toPole);                           /* derived name */
        Frame016c1128 &bent = entries.at(unknowne8).frames[2]; /* derived name */
        const float outX = values80[4] * swung.x, outY = values80[4] * swung.y,
                    outZ = values80[4] * swung.z; /* derived names */
        bent.unknown0 = Float4A(goal.x + outX, goal.y + outY, goal.z + outZ, goal.w);
        const AxisValue01353470 axis = axisX(entries.at(unknowne8).frames[2].unknown10.xyzw);
        FUN_01401f60(&bend, &axis, reversed(swung));
        FUN_013cf1d0(&entries.at(unknowne8).frames[2].unknown10.xyzw, bend);
    }
    FUN_01455d80(entries.at(unknowne8).frames, 1, entries.at(unknowne8).frames[2].unknown0);
    setFrame(entries.at(unknowne8).frames[3], target);
}

/* slot 9, FUN_01457f70: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d62e8::slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown114;
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown118;
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}

/* FUN_0144f1b0: the frame at +0xa0 taken into the context's frame and blended
 * from the kept one by how far the track follows (the height straight, the
 * rotation by slerp), its height drawn up to the kept one's (at most
 * 0.34037873) while it follows by less than all, then placed again */
// NONMATCHING: 1679 bytes for 1646, 291 of 295 instructions aligned: the arc and the blend are the
// base's (0x144f3e3 to 0x144f620). Left: the last call takes the frame's rotation by the address the
// copies into `kept` read by (r14 at 0x144f63c and 0x144f735); here it is a second address (the
// rotation's lanes, FUN_00616e70's parameter), so one register fewer is saved and the object is in r12
// for r13; and the context is read (0x144f653) ahead of the frame's height
void Track016d6298::FUN_0144f1b0()
{
    Frame016c1128 local = underParent(offsetFrom(framea0, context->frame20), context->frame20);
    if (context->unknown6c != 0 || context->unknown9c > 0.99999f) {
        kept = local;
        held = 0;
        return;
    }
    if (context->owner->unknown220->unknown71b0 != 0 && context->unknown98 != 0 &&
        unknown154 == 1) {
        held = 1;
        if (context->unknown9c < 1.0f) {
            const float height = kept.unknown0.y; /* derived name */
            kept = local;
            kept.unknown0.y = height;
        }
    }
    if (held != 0) {
        const float follow = context->unknown9c; /* derived name */
        const float rest = 1.0f - follow;        /* derived name */
        local.unknown0.y = local.unknown0.y * follow + kept.unknown0.y * rest;
        local.unknown10.xyzw = slerp(kept.unknown10.xyzw, local.unknown10.xyzw, follow);
    }
    if (unknown154 == 0)
        kept = local;
    const float lowest =
        kept.unknown0.y < 0.34037873f ? kept.unknown0.y : 0.34037873f; /* derived name */
    if (local.unknown0.y < lowest) {
        const float follow = context->unknown9c; /* derived name */
        const float share =                      /* derived name */
            1.0f - (clampTo(follow, 0.9f, 1.0f) - 0.9f) / (1.0f - 0.9f);
        local.unknown0.y += (lowest - local.unknown0.y) * share;
    }
    kept.unknown0.y = lowest;
    place(framea0, context->frame20, local);
}

/* FUN_01450960: FUN_0144f1b0's body over this class's fields, the limit
 * 0.44685483 */
// NONMATCHING: as FUN_0144f1b0, the same counts
void Object016d6200::FUN_01450960()
{
    Frame016c1128 local = underParent(offsetFrom(framea0, context->frame20), context->frame20);
    if (context->unknown6c != 0 || context->unknown9c > 0.99999f) {
        kept = local;
        held = 0;
        return;
    }
    if (context->owner->unknown220->unknown71b0 != 0 && context->unknown98 != 0 &&
        unknown134 == 1) {
        held = 1;
        if (context->unknown9c < 1.0f) {
            const float height = kept.unknown0.y; /* derived name */
            kept = local;
            kept.unknown0.y = height;
        }
    }
    if (held != 0) {
        const float follow = context->unknown9c; /* derived name */
        const float rest = 1.0f - follow;        /* derived name */
        local.unknown0.y = local.unknown0.y * follow + kept.unknown0.y * rest;
        local.unknown10.xyzw = slerp(kept.unknown10.xyzw, local.unknown10.xyzw, follow);
    }
    if (unknown134 == 0)
        kept = local;
    const float lowest =
        kept.unknown0.y < 0.44685483f ? kept.unknown0.y : 0.44685483f; /* derived name */
    if (local.unknown0.y < lowest) {
        const float follow = context->unknown9c; /* derived name */
        const float share =                      /* derived name */
            1.0f - (clampTo(follow, 0.9f, 1.0f) - 0.9f) / (1.0f - 0.9f);
        local.unknown0.y += (lowest - local.unknown0.y) * share;
    }
    kept.unknown0.y = lowest;
    place(framea0, context->frame20, local);
}

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_01400700's twin over this file's entry and VECTOR_Z: the current
 * entry's frames given to the keys (func_0108cf60.cpp) */
void Object016d62e8::FUN_0144ec40()
{
    const Float4A &second = entries.at(unknowne8).frames[1].unknown0; /* derived name */
    const Float4A &third = entries.at(unknowne8).frames[2].unknown0;  /* derived name */
    entries.at(unknowne8).unknown80 =
        sqrtf(lengthSquared(third.x - second.x, third.y - second.y, third.z - second.z));
    const float reach = entries.at(unknowne8).unknown80; /* derived name */
    FUN_00f53f00(values80[2], values80[3], reach, Float4(VECTOR_Z), frames40.at(1).unknown10.xyzw,
                 frames40.at(2).unknown10.xyzw);
    frames40.at(0).unknown10 = entries.at(unknowne8).frames[0].unknown10;
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, entries.at(unknowne8).frames[1].unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(2).unknown10.xyzw, frames40.at(1).unknown10.xyzw);
    frames40.at(3).unknown10 = entries.at(unknowne8).frames[2].unknown10;
    frames40.at(4).unknown10 = entries.at(unknowne8).frames[3].unknown10;
    frames40.at(0).unknown0 = entries.at(unknowne8).frames[0].unknown0;
    layKey(1);
    layKey(2);
    layKey(3);
    layKey(4);
}

/* FUN_01410130's twin over this file's record and VECTOR_Z: the keys set
 * from the current record (func_010ef520.cpp) */
void Object016d6298::FUN_0144ccb0()
{
    Element01449630 &record = recordsc8.at(unknowne8);
    record.lengths[0] = distance(record.frame20.unknown0, record.frame0.unknown0);
    record.lengths[1] = distance(record.frame40.unknown0, record.frame20.unknown0);
    const float firstReach = recordsc8.at(unknowne8).lengths[0]; /* derived name */
    FUN_00f53f00(values80[1], values80[2], firstReach, Float4(VECTOR_Z),
                 frames40.at(0).unknown10.xyzw, frames40.at(1).unknown10.xyzw);
    const float secondReach = recordsc8.at(unknowne8).lengths[1]; /* derived name */
    FUN_00f53f00(values80[3], values80[4], secondReach, oppositeZ(), frames40.at(2).unknown10.xyzw,
                 frames40.at(3).unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(0).unknown10.xyzw, recordsc8.at(unknowne8).frame0.unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, frames40.at(0).unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(2).unknown10.xyzw, recordsc8.at(unknowne8).frame20.unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(3).unknown10.xyzw, frames40.at(2).unknown10.xyzw);
    frames40.at(4).unknown10 = recordsc8.at(unknowne8).frame40.unknown10;
    _mm_store_ps(&frames40.at(0).unknown0.x,
                 _mm_load_ps(&recordsc8.at(unknowne8).frame0.unknown0.x));
    layKey(1);
    layKey(2);
    layKey(3);
    layKey(4);
}

/* derived names: FUN_01459630's body (func_011af640.cpp) over this file's
 * class and record */
void Object016d6298::FUN_0144a060(int side)
{
    for (unsigned i = 0; i < count; ++i) {
        FrameSet00fda5c0 &set = sets28.at(i);
        takeRestPose(model, set.frames.at(side), values10.at(i));
    }
    for (int k = 0; k < 5; ++k)
        valuesf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108[0] = valuesf0.at(1) + valuesf0.at(2);
    unknown108[1] = valuesf0.at(3) + valuesf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    Float4A offset;
    for (int i = 1; i < 5; ++i) {
        Frame016c1128 &frame = frames40.at(i);
        const Frame016c1128 parent(frames40.at(i - 1));
        const Frame016c1128 &local = sets28.at(i).frames.at(side);
        Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                             static_cast<const Float4Data &>(parent.unknown10.xyzw));
        offset = static_cast<const Float4Data &>(local.unknown0);
        FUN_0134b990(&placed.unknown10.xyzw, &offset);
        const float px = parent.unknown0.x;
        const float py = parent.unknown0.y;
        const float pz = parent.unknown0.z;
        const float x = px + offset.x;
        const float y = py + offset.y;
        const float z = pz + offset.z;
        placed.unknown0.x = x;
        placed.unknown0.y = y;
        placed.unknown0.z = z;
        FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
        frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                              static_cast<const Float4Data &>(placed.unknown10.xyzw));
    }
    recordsc8.at(unknowne4).frame0.unknown0 = frames40.at(0).unknown0;
    float *rotation0 = &recordsc8.at(unknowne4).frame0.unknown10.xyzw.x;
    const float x0 = frames40.at(0).unknown0.x;
    const float y0 = frames40.at(0).unknown0.y;
    const float z0 = frames40.at(0).unknown0.z;
    Vector4Loop aimed0;
    Float4A to0;
    _mm_store_ps(&to0.x, frames40.at(2).unknown0.vector());
    Float4A up0;
    _mm_store_ps(&up0.x, frames40.at(1).unknown0.vector());
    const AxisValue01353470 axis0 = axisY(frames40.at(0).unknown10.xyzw);
    FUN_01191070(&aimed0, &to0, &up0, x0, y0, z0, axis0.x, axis0.y, axis0.z);
    _mm_store_ps(rotation0, _mm_load_ps(aimed0.v));
    recordsc8.at(unknowne4).frame20.unknown0 = frames40.at(2).unknown0;
    float *rotation1 = &recordsc8.at(unknowne4).frame20.unknown10.xyzw.x;
    const float x1 = frames40.at(2).unknown0.x;
    const float y1 = frames40.at(2).unknown0.y;
    const float z1 = frames40.at(2).unknown0.z;
    Vector4Loop aimed1;
    Float4A to1;
    _mm_store_ps(&to1.x, frames40.at(4).unknown0.vector());
    Float4A up1;
    _mm_store_ps(&up1.x, frames40.at(3).unknown0.vector());
    const AxisValue01353470 axis1 = axisY(frames40.at(2).unknown10.xyzw);
    FUN_01191070(&aimed1, &to1, &up1, x1, y1, z1, axis1.x, axis1.y, axis1.z);
    _mm_store_ps(rotation1, _mm_load_ps(aimed1.v));
    Float4A &turned = recordsc8.at(unknowne4).frame20.unknown10.xyzw;
    const Float4A aim(turned);
    turned.set(aim.w, aim.z, -aim.y, -aim.x);
    recordsc8.at(unknowne4).frame40 = frames40.at(4);
    Element01449630 &entry = recordsc8.at(unknowne4);
    entry.lengths[0] = distance(entry.frame20.unknown0, entry.frame0.unknown0);
    entry.lengths[1] = distance(entry.frame40.unknown0, entry.frame20.unknown0);
}

/* derived names: FUN_01459de0's body (func_011af640.cpp) over this file's
 * class and frame entry */
void Object016d62e8::FUN_0144a810(int side)
{
    for (unsigned i = 0; i < count; ++i) {
        FrameSet00fda5c0 &set = sets28.at(i);
        takeRestPose(model, set.frames.at(side), values10.at(i));
    }
    for (int k = 0; k < 5; ++k)
        valuesf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108 = valuesf0.at(2) + valuesf0.at(3);
    unknown10c[1] = unknown108 + valuesf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    Float4A offset;
    for (int i = 1; i < 5; ++i) {
        Frame016c1128 &frame = frames40.at(i);
        const Frame016c1128 parent(frames40.at(i - 1));
        const Frame016c1128 &local = sets28.at(i).frames.at(side);
        Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                             static_cast<const Float4Data &>(parent.unknown10.xyzw));
        offset = static_cast<const Float4Data &>(local.unknown0);
        FUN_0134b990(&placed.unknown10.xyzw, &offset);
        const float px = parent.unknown0.x;
        const float py = parent.unknown0.y;
        const float pz = parent.unknown0.z;
        const float x = px + offset.x;
        const float y = py + offset.y;
        const float z = pz + offset.z;
        placed.unknown0.x = x;
        placed.unknown0.y = y;
        placed.unknown0.z = z;
        FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
        frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                              static_cast<const Float4Data &>(placed.unknown10.xyzw));
    }
    entries.at(unknowne4).frames[0] = frames40.at(0);
    entries.at(unknowne4).frames[1].unknown0 = frames40.at(1).unknown0;
    float *rotation = &entries.at(unknowne4).frames[1].unknown10.xyzw.x;
    const float x = frames40.at(1).unknown0.x;
    const float y = frames40.at(1).unknown0.y;
    const float z = frames40.at(1).unknown0.z;
    Vector4Loop aimed;
    Float4A to;
    _mm_store_ps(&to.x, frames40.at(3).unknown0.vector());
    Float4A up;
    _mm_store_ps(&up.x, frames40.at(2).unknown0.vector());
    const AxisValue01353470 axis = axisY(frames40.at(2).unknown10.xyzw);
    FUN_01191070(&aimed, &to, &up, x, y, z, axis.x, axis.y, axis.z);
    _mm_store_ps(rotation, _mm_load_ps(aimed.v));
    entries.at(unknowne4).frames[2] = frames40.at(3);
    entries.at(unknowne4).frames[3] = frames40.at(4);
    FrameEntry011908c0 &record = entries.at(unknowne4);
    unknown10c[0] = distance(record.frames[1].unknown0, record.frames[3].unknown0);
    record.unknown80 = distance(record.frames[2].unknown0, record.frames[1].unknown0);
}
