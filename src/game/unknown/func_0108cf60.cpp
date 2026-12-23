/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_object016c1280.h"
#include "tlg_game_restpose013fc8f0.h"
#include "tlg_game_layerposer013fcfd0.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_reach013ff4e0.h"
#include "tlg_game_limb01459630.h"

/* derived names: FUN_0108cf60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c8d7d[21];

Name D_5ad10c0(D_15cb5dd, false);
Name D_5ad10c4(D_15cb5e6, false);

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_013fb310 */
template void Array05943280<FrameEntry0108cf60>::resize(unsigned);

/* FUN_013fa8d0 */
FrameSet0108cf60::FrameSet0108cf60()
{
    frames.resize(4);
}

/* FUN_013fae50: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W, slot 3 of the vtable at 0x16d57d0 calling it (leaf_01404cc0.cpp) */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void FUN_013fae50(FramePoser013fccf0 *self, int count)
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

/* derived name: for each of the five poses, the frame of the frame set and
 * the vector of the vector set at `frame` take the model's pose: its
 * position and its rotation turned to w not negative, then its vector at
 * +0x20; slot 4 of the vtable at 0x16d5668 */
void Object016d5668::slot4(int frame)
{
    for (int i = 0; i < 5; ++i) {
        takePose(sets28.at(i).frames.at(frame), *model, values10.at(i));
        vectorSets.at(i).vectors.at(frame).floats() = model->pose(values10.at(i)).scale;
    }
}

/* derived names: slot 6 of the vtable at 0x16d5668 (Object016d6130::FUN_01448aa0's shape,
 * func_01174d00.cpp): the frame `frame` of each of the five poses' frame sets made the one
 * between its frames `from` and `to` at the fraction, and the vector `frame` of its vector set
 * the same mix of the two */
// NONMATCHING: 126/167, 810 bytes for 801 (two compiles, round 2164D): the instructions are the base's
// but for the registers of the entry: `from` lies in rbx and `to` in r15 through the first call in the
// base (0x140481e, 0x1404821), here `from` in r15 and `to` spilled
void Object016d5668::slot6(int frame, int from, int to, float fraction)
{
    const float rest = 1.0f - fraction;
    const Vec4 toWeight = _mm_set1_ps(fraction);
    const Vec4 fromWeight = _mm_set1_ps(rest);
    for (int i = 0; i < 5; ++i) {
        Array01343a80<Frame016c1128> &frames = sets28.at(i).frames;
        Frame016c1128 &target = frames.at(frame);
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, frames.at(from), frames.at(to), fraction);
        setFrame(target, between);
        Array01343a80<Vector4> &vectors = vectorSets.at(i).vectors;
        vectors.at(frame).v = fromWeight * vectors.at(from).v + toWeight * vectors.at(to).v;
    }
}

/* derived name: every frame of the five poses' frame sets back to the
 * pose's frame at rest and every vector of their vector sets to one, for
 * the first five frames (called twice by FUN_01080440) */
void FUN_013fc8f0(VectorPoser01404660 *self) /* derived name */
{
    RestFrame013fc8f0 frame;
    for (int i = 0; i < 5; ++i) {
        const Transform00c14000 &rest = self->model->model->transforms->at(self->indices.at(i));
        frame.rotation.xyzw = rest.rotation.xyzw;
        frame.position = rest.position;
        for (int k = 0; k < 5; ++k) {
            Frame016c1128 &target = self->sets.at(i).frames.at(k);
            target.unknown0 = frame.position;
            target.unknown10 = frame.rotation;
            self->vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
}

/* derived name: the first frame of each of the five poses' frame sets and the
 * first vector of their vector sets take the model's pose; the fifth frame
 * and vector are the first's, and the fourth too when the state asks for it */
void FUN_013fcfd0(LayerPoser013fcfd0 *self) /* derived name */
{
    for (int i = 0; i < 5; ++i) {
        takePose(self->sets.at(i).frames.at(0), *self->model, self->indices.at(i));
        self->vectorSets.at(i).vectors.at(0).floats() =
            self->model->pose(self->indices.at(i)).scale;
        setFrame(self->sets.at(i).frames.at(4), self->sets.at(i).frames.at(0));
        self->vectorSets.at(i).vectors.at(4) = self->vectorSets.at(i).vectors.at(0);
    }
    if (self->state->unknown88 != 0) {
        for (int i = 0; i < 5; ++i) {
            setFrame(self->sets.at(i).frames.at(3), self->sets.at(i).frames.at(0));
            self->vectorSets.at(i).vectors.at(3) = self->vectorSets.at(i).vectors.at(0);
        }
    }
}

/* derived name: 0 below 0, 1 above 1, else the cubic 3t^2 - 2t^3 */
static inline float smoothStep(float t) /* derived name */
{
    if (t < 0.0f)
        return 0.0f;
    if (t > 1.0f)
        return 1.0f;
    return t * t * (t * -2.0f + 3.0f);
}

/* derived name: when the state's blend is above 0.00001, the second frame and
 * vector of each of the five poses' sets take the pose of the model's fifth
 * layer; the fifth frame and vector are then the blend of the fourth and the
 * second at a weight that rises from pose to pose, the last the first to
 * move (each starts at 0.12 times the poses after it). The frame between is
 * the function's: it has a slot of its own (-0x60) beside the negation's
 * (-0x40) through the loop, and the loop leaves straight to the one return
 * (0x13fda1d). */
void FUN_013fd770(LayerPoser013fcfd0 *self) /* derived name */
{
    JointFrame013eb0a0 between;
    const float blend = self->state->blend;
    if (blend < 0.00001f)
        return;
    for (unsigned i = 0; i < 5; ++i) {
        const float start = (4 - i) * 0.12f;
        const float level = blend < start ? start : (blend < 1.0f ? blend : 1.0f);
        const float weight = smoothStep((level - start) / (1.0f - start));
        takeLayerPose(self->sets.at(i).frames.at(1), self->model, 4, self->indices.at(i));
        self->vectorSets.at(i).vectors.at(1).floats() =
            layerPoses(self->model, 4)[self->indices.at(i)].transform.scale;
        Frame016c1128 *frames = &self->sets.at(i).frames.at(0);
        FUN_00f861d0(between, frames[3], frames[1], weight);
        setFrame(frames[4], between);
        Array01343a80<Vector4> &vectors = self->vectorSets.at(i).vectors;
        vectors.at(4).v =
            _mm_set1_ps(1.0f - weight) * vectors.at(3).v + _mm_set1_ps(weight) * vectors.at(1).v;
    }
}

/* derived name: slot 3 of the vtable at 0x16d5668 (FUN_01404660 is its slot 4): the model kept at +0x8
 * and the int at +0x9c, every frame set made `frames` frames long (FUN_013fae50),
 * then each of the five vector sets made `frames` vectors long, zero, and
 * every vector set to one (the base splits the five sets' loop on count
 * being 0, docs/DECISIONS.md D92) */
void Object016d5668::slot3(FadeModel013d4610 *model, int value, unsigned frames)
{
    this->model = model;
    unknown9c = value;
    FUN_013fae50(reinterpret_cast<FramePoser013fccf0 *>(this), frames);
    for (int i = 0; i < 5; ++i) {
        vectorSets.at(i).vectors.resize(frames);
        for (unsigned k = 0; k < frames; ++k)
            vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

/* derived name: slot 0 of Object016d56e8, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d56e8
 * (tlg_game_object016d4d28.h) */
void Object016d56e8::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* derived name: slot 3 of Object016d5710, its key function: the base holds
 * one body for it and 18 other slots (FUN_014328e0, leaf_014328e0.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Track016d5710 */
void Object016d5710::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: slot 3 of Object016d5760, its key function, as
 * Object016d5710's above: the vtable emitted here, merged by the link stage
 * with the identical one of Track016d5760 */
void Object016d5760::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* FUN_01400e60: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d56e8::Object016d56e8(unsigned count) : model(0), count(count)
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

/* FUN_013fb410: the vector sets' array made five long through its resize
 * (FUN_0108d540, called by the four classes of this shape), the zero
 * vectors' in line */
Object016d5668::Object016d5668() : Object016d56e8(5), unknown9c(0), unknownd0(_mm_set1_ps(1.0f))
{
    vectorSets.resize(5);
    vectorsb8.resize(5);
}

/* FUN_013fac20: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6. Called by the holder's constructor
 * FUN_01078df0 below, with the records' resize FUN_013fb000 (round 899S:
 * with this the resize's only caller, the link inlines the resize) */
Object016d5710::Object016d5710()
    : Object016d56e8(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108()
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

/* FUN_013fb0e0: the same over the other class, two frame entries, then
 * slot 10 */
Object016d5760::Object016d5760()
    : Object016d56e8(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c()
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

/* derived names: a rotation multiplied on the right by another in place
 * (leaf_00616e70.cpp) and a rotation turned about one of its axes by an
 * angle's sine and cosine (leaf_00fbd3b0.cpp) */
void FUN_00616e70(Float4A *q, const Float4A *r);                          /* derived name */
void FUN_00fbd3b0(Float4A *rotation, float sine, float cosine, int axis); /* derived name */

/* derived name: a frame in its parent's space taken out of it (underParent's
 * inverse): the parent's frame copied lane by lane, the frame's position
 * turned by the parent's rotation and added to the parent's, and the
 * parent's rotation followed by the frame's */
static inline void placeUnder(Frame016c1128 &frame, Frame016c1128 parent) /* derived name */
{
    Float4A point(static_cast<const Float4Data &>(frame.unknown0));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    FUN_0134b990(&placed.unknown10.xyzw, &point);
    const float x = parent.unknown0.x + point.x, y = parent.unknown0.y + point.y,
                z = parent.unknown0.z + point.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &frame.unknown10.xyzw);
    frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                          static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

/* derived name: a point moved back by a vector, its w kept
 * (tlg_game_object00774560.h's sum) */
static inline Float4A operator-(const Float4A &point, const Vector0077bac0 &v)
{
    return Float4A(point.x - v.x, point.y - v.y, point.z - v.z, point.w);
}

static inline float lengthOf(const Vector0077bac0 &v) /* derived name */
{
    return sqrtf(lengthSquared(v.x, v.y, v.z));
}

/* derived name: a vector made of unit length */
static inline Vector0077bac0 unit(const Vector0077bac0 &v)
{
    return 1.0f / lengthOf(v) * v;
}

/* derived names: slot 4: the current entry's third frame reached toward a
 * target: when the entry's fourth position is at least 1e-4 from the
 * target's, the frame is turned about the entry's second position by the
 * turn from the direction to the fourth position to the direction to the
 * target, taken under the fourth frame and placed under the target turned
 * the same way; its rotation then bends about its z axis by the arc sine
 * of the two directions' difference in length over the fifth key length
 * (scaled 0.35 when the fourth is the farther, else 0.2), and its position
 * is the target's less the key length along its x axis; then the same
 * again for the knee: the frame's x axis turned toward the direction from
 * the knee to the target, its position pulled back from the target along
 * it */
// NONMATCHING: 296/409, 2024 bytes for 2025 in its mini (round 2152E, 8 compiles; 209/409 and 1979 bytes
// before, round 2096C). Six more functions are this one's text up to relocations (0x1412fc0, 0x141ad80,
// 0x1433500, 0x1443720, 0x1455ed0, 0x146e9f0: slot 4 of the sibling posers): seven rows wait on it.
// The base's now: the frame's size (0x118) and every slot (the turned target's, -0xd0, is `along`'s again at
// 0x1402cbf: the target's copy ends before the second half), both pull-backs and the scaled unit
// directions. LEFT, register assignment and order only: (A) 0x1402698..0x1402839, the first pair of
// differences (the entry's fourth position in xmm1, xmm2 and the target's z in xmm3 in the base); (B)
// 0x1402983..0x14029d1, the parent's position kept in r13 and r15 and its rotation read at the placed
// frame's stores (here r12 for r15, the rotation read earlier); (C) 0x1402b2f..0x1402c6e, -0.5 in xmm11 over
// the whole second half, the position's lanes in xmm0, xmm10 and xmm9. (C) is the allocator's order: the
// interval of -0.5 has to be taken after those of the second frame's lanes. Refuted by a compile: the
// differences before either length (276), the unit direction before the ratio (209), a helper holding the
// carried frame (62), the two first differences through a Float4A each (291).
Frame016c1128 Object016d5760::slot4(const Frame016c1128 &target)
{
    Frame016c1128 result(entries.at(unknowne8).frames[2]);
    const FrameEntry0108cf60 &entry = entries.at(unknowne8);
    const Float4 end(entry.frames[3].unknown0); /* derived name */
    const Float4A &goal = target.unknown0;      /* derived name */
    if (sqrtf(lengthSquared(goal.x - end.x, goal.y - end.y, goal.z - end.z)) >= 1e-4f) {
        const Float4 root(entry.frames[1].unknown0); /* derived name */
        Float4 toEnd(root.x - end.x, root.y - end.y, root.z - end.z, root.w);
        Float4 toGoal(root.x - goal.x, root.y - goal.y, root.z - goal.z, root.w);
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
            toGoal.x *= scale;
            toGoal.y *= scale;
            toGoal.z *= scale;
        }
        Float4A turn;
        FUN_01401f60(&turn, &toEnd, toGoal);
        {
            const Frame016c1128 &parent = entries.at(unknowne8).frames[3]; /* derived name */
            result = underParent(offsetFrom(result, parent), parent);
            Frame016c1128 turnedTarget(target); /* derived name */
            FUN_013cf1d0(&turnedTarget.unknown10.xyzw, turn);
            placeUnder(result, turnedTarget);
        }

        const float difference = endLength - goalLength; /* derived name */
        const float ratio = difference / values80[4];
        const float angle = asinf(ratio < -1.0f  ? -1.0f
                                  : ratio > 1.0f ? 1.0f
                                                 : ratio) *
                            57.295776f * (difference > 0.0f ? 0.35f : 0.2f);
        FUN_00fbd3b0(&result.unknown10.xyzw, sinf(angle * 0.017453292f), cosf(angle * 0.017453292f),
                     2);
        const Vector0077bac0 axis(axisX(result.unknown10.xyzw));
        result.unknown0 = goal - values80[4] * axis;

        const Vector0077bac0 first(entries.at(unknowne8).frames[1].unknown0); /* derived name */
        const Float4A &second = entries.at(unknowne8).frames[2].unknown0;     /* derived name */
        const float upper = sqrtf(lengthSquared(second.x - first.x, second.y - first.y,
                                                second.z - first.z)); /* derived name */
        const Vector0077bac0 knee =
            first + upper / endLength * goalLength *
                        unit(Vector0077bac0(result.unknown0) - first);   /* derived name */
        const Float4 along(axisX(result.unknown10.xyzw));                /* derived name */
        const Vector0077bac0 toward = unit(Vector0077bac0(goal) - knee); /* derived name */
        const Float4 aim(toward.x, toward.y, toward.z, goal.w);          /* derived name */
        Float4A bendTurn;                                                /* derived name */
        FUN_01401f60(&bendTurn, &along, aim);
        FUN_013cf1d0(&result.unknown10.xyzw, bendTurn);
        result.unknown0 = goal - values80[4] * toward;
    }
    return result;
}

/* slot 5: the current entry's second frame drawn toward the target by a
 * share of how much farther the target is than the fourth frame (0.2 of
 * the excess when farther, 0.1 when nearer: the two floats the selection
 * loads from, 0x15579a8), then set at its length (values80[1]) from the
 * first frame along the direction to that point, the direction turned back
 * toward the x axis of the rest rotation (frame60's rotation by the first
 * set's frame at unknownc4) when the angle between them is more than the
 * first frame's own bend from that axis, at least 15 degrees; then the
 * first and second joints turned toward the second and third positions
 * (FUN_01403320, each given a copy of the position). Each arm works out
 * the new position from the first frame's, read again in the arm (values80
 * and the entry loaded in each, 0x14031ea and 0x1403214), and it is stored
 * after them (the index sign-extended again there, 0x140324a) */
// NONMATCHING: 148/257 by position, 1294 bytes for 1259 in a module mini (round 2110C; with
// func_004cd040, func_00f509e0 and the leaves 013439c0, 0134b990, 013cf1d0, 013d0100, 01401f60, 01403320).
// The axis is kept as a value: the turned point is stored from its lanes (0x14031b5), the first dot
// product reads them (0x1403087), forward is only FUN_01401f60's copy; the frame, the slots, the calls and
// both clamps are the base's. LEFT: (1) the arms and the join (0x14031ea..0x1403282): the base's arms load
// values80, the entry and the index and multiply only, and one block after them adds the first frame's
// lanes (its address from the arms' entry and 64-bit index, `lea rax, [rdx+rdx*8]`), copies its w as an
// integer and stores at the index sign-extended again (`movsxd rdx, edx`); here each arm adds and the w is
// a float through the join. Assigning the first frame's position whole and adding in each arm leaves the
// same (round 2110C compile 1: SROA types the w from Float4A). (2) the first block's order: second.x and z
// in xmm8 and xmm2, `lea rsi, [rbx+0x70]` early, the goal's three products before its sums
// (0x1402e7b..0x1402f71). (3) the direction's spill slots (x at -0xd4, z at -0xdc in the base).
void Object016d5760::slot5(const Frame016c1128 &target)
{
    const FrameEntry0108cf60 &entry = entries.at(unknowne8);
    const Float4A &second = entry.frames[1].unknown0; /* derived name */
    const Float4A &end = entry.frames[3].unknown0;    /* derived name */
    const float tx = target.unknown0.x - second.x, ty = target.unknown0.y - second.y,
                tz = target.unknown0.z - second.z;
    const float toTarget = sqrtf(lengthSquared(tx, ty, tz));
    const float toEnd = sqrtf(lengthSquared(end.x - second.x, end.y - second.y, end.z - second.z));
    const float excess = toTarget - toEnd;
    const float pull = excess * (excess > 0.0f ? 0.2f : 0.1f) / toTarget;
    const Float4 goal(second.x + pull * tx, second.y + pull * ty, second.z + pull * tz, second.w);
    Quaternion rest; /* derived name */
    FUN_013439c0(&rest.xyzw, &frame60.unknown10.xyzw,
                 &sets28.at(0).frames.at(unknownc4).unknown10.xyzw);
    const AxisValue01353470 axis = axisX(rest.xyzw); /* derived name */
    Float4 forward;
    setAxis(forward, axis);
    const FrameEntry0108cf60 &current = entries.at(unknowne8);
    const Float4A &first = current.frames[0].unknown0; /* derived name */
    const float dx = goal.x - first.x, dy = goal.y - first.y, dz = goal.z - first.z;
    const float scale = 1.0f / sqrtf(lengthSquared(dx, dy, dz));
    Float4 direction(scale * dx, scale * dy, scale * dz, goal.w);
    const float cosine = direction.x * axis.x + direction.y * axis.y + direction.z * axis.z;
    const float angle =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    const AxisValue01353470 along = axisX(current.frames[0].unknown10.xyzw);
    const float bendCosine = forward.x * along.x + forward.y * along.y + forward.z * along.z;
    const float bend =
        acosf(bendCosine < -1.0f ? -1.0f : (bendCosine < 1.0f ? bendCosine : 1.0f)) * 57.295776f;
    const float limit = bend > 15.0f ? bend : 15.0f;
    Float4A reach; /* derived name */
    if (angle > limit) {
        Float4A turn;
        FUN_01401f60(&turn, &forward, direction);
        Float4A scaled;
        FUN_013f33a0(&scaled, &turn, limit / angle);
        turn = scaled;
        const Float4A toward = turned(turn, Float4(axis.x, axis.y, axis.z, axis.w));
        const float length = values80[1];
        const Float4A &start = entries.at(unknowne8).frames[0].unknown0; /* derived name */
        reach = Float4A(start.x + length * toward.x, start.y + length * toward.y,
                        start.z + length * toward.z, start.w);
    } else {
        const float length = values80[1];
        const Float4A &start = entries.at(unknowne8).frames[0].unknown0; /* derived name */
        reach = Float4A(start.x + length * direction.x, start.y + length * direction.y,
                        start.z + length * direction.z, start.w);
    }
    entries.at(unknowne8).frames[1].unknown0 = reach;
    FUN_01403320(entries.at(unknowne8).frames, 0, entries.at(unknowne8).frames[1].unknown0);
    FUN_01403320(entries.at(unknowne8).frames, 1, entries.at(unknowne8).frames[2].unknown0);
}

/* slot 6: the current entry's second frame turned from the direction to
 * its third frame toward the direction to the target's position, then its
 * third frame the target and its fourth the next (FUN_014622f0's body,
 * func_011af640.cpp) */
void Object016d5760::FUN_01403470(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry0108cf60 &entry = entries.at(unknowne8);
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

/* the current entry's frames given to the keys: the length between its
 * second and third positions kept in the entry, the second and third keys'
 * rotations solved by FUN_00f53f00 for the lengths between the keys, the
 * second turned by the entry's second rotation and the third by the second,
 * the first, fourth and fifth rotations the entry's, then each key's position
 * the one before it moved along that key's x axis by the length between them
 * (its w kept). Every access re-reads the entry: the stores and calls
 * between may write the arrays (the index and the entries' address loaded
 * again each time, 0x14007aa, 0x140080d, 0x1400832) */
void Object016d5760::FUN_01400700()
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

/* derived name: FUN_013fa9b0, the constructor of one of the seven poses: the
 * vectors the unit's VECTOR_W, 25 vectors made zero and 25 weights of 1/30 */
Pose013fa9b0::Pose013fa9b0()
    : unknown0(VECTOR_W.v), unknown10(VECTOR_W.v), unknown20(VECTOR_W.v),
      unknown30(Float4A(VECTOR_W)), unknown40(VECTOR_W.v), unknown50(VECTOR_W.v),
      unknown60(VECTOR_W.v), unknown70(0), unknownac(0), unknownb0(0), unknownb8(0)
{
    vectors.resize(25);
    weights.resize(25);
    clear();
}

/* derived names: FUN_01078df0, the holder's constructor (made by
 * FUN_01078c90 in a 0x1600-byte block): the two bases, the fields after the
 * part cleared and four factors, the tracks and the frame sets built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (FUN_01047db0's form) */
// NONMATCHING: 4885 bytes for 5061 in a probe module (with leaf_00c1b7f0.cpp,
// leaf_013fb000.cpp, leaf_0139e0d0.cpp), every call and member the base's
// (round 959C). Residual: (a) the nine resizes inlined from the tracks'
// constructors keep the null arm of the owner lookup in the base (`movzx
// ecx, byte [rsi-0x10]; xor edi, edi; cmp ecx, 0xa; jne`) and fold it here,
// the open class of reallocateOwnedBlock (tlg_game_block.h); (b) the 90 and
// 180 angles of the Track016d5710 / Track016d5760 members (the base's ymm at
// +0x134 and two dwords, then xmm/xmm/dword/dword, then ten dwords; here the
// SLP vectoriser's VF 4); (c) Part016d56e8's last three floats, three dwords
// in the base, a qword and a dword here; then the registers. The merged
// vtables of the Track classes have no row in config/vtables.derived.base.txt.
Object016c1280::Object016c1280(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(0), unknown1c8(0),
      unknown1cc(8.0f), unknown1d0(24.0f), unknown1d4(0.25f), unknown1d8(0.35f)
{
    unknown1e0 = false;
    unknown1e4 = -1;
    unknown1e8 = -1;
    active1ec = 0;
    unknown1f0 = 0;
    name1dc = Name(D_15c8d7d, false);
    registry = 0;
    unknown210 = 0;
    unknown218 = 0;
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0108d120(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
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

/* slot 5: the frame between `from` and `to` about the pivot: each position's
 * offset from the pivot made a direction when it is long enough, the length
 * blended by the first factor, `to`'s direction turned toward `from`'s by
 * the turn FUN_01401f60 finds scaled by the same weight; the rotation the
 * slerp at the second factor. The result is built by assignment from
 * zero and the unit's VECTOR_W: the rotation's 16-byte copy keeps its
 * address (`lea rbx, [r14 + 0x10]`, 0x1401d38) for the last store
 * (0x1401f33 `[rbx]`) */
Frame016c1128 Object016d5710::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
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

/* slot 7: the current entry's first three frames set so that its last meets
 * the target: the second turned from the direction to the last toward the
 * target's and the middle one carried, stretched and turned with it, then
 * placed back from the target along its own axis; where the target is not at
 * hand's length the middle is swung out by the angle between the pole (the
 * stretch's middle seen from the target) and the middle's direction held
 * softly between 12 and 20 degrees. One of eight byte-identical functions
 * (0x13ff4e0, 0x1413fe0, 0x1418700, 0x1434520, 0x1444740, 0x1455350,
 * 0x14624e0, 0x146fa10), one per track class */
void Object016d5760::slot7(const Frame016c1128 &target)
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
    FUN_01403320(entries.at(unknowne8).frames, 2, goal);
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
    FUN_01403320(entries.at(unknowne8).frames, 1, entries.at(unknowne8).frames[2].unknown0);
    setFrame(entries.at(unknowne8).frames[3], target);
}

/* slot 9, FUN_01403660: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5760::slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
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

/* derived names: FUN_01459630's body (func_011af640.cpp) over this file's
 * class and record */
void Object016d5710::FUN_013fba50(int side)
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
    recordsc8.at(unknowne4).joints[0].position = frames40.at(0).unknown0;
    float *rotation0 = &recordsc8.at(unknowne4).joints[0].rotation.x;
    const float x0 = frames40.at(0).unknown0.x;
    const float y0 = frames40.at(0).unknown0.y;
    const float z0 = frames40.at(0).unknown0.z;
    Vector4Loop aimed0;
    Float4A to0;
    _mm_store_ps(&to0.x, frames40.at(2).unknown0.vector());
    Float4A up0;
    _mm_store_ps(&up0.x, frames40.at(1).unknown0.vector());
    const AxisValue01353470 axis0 = axisY(frames40.at(0).unknown10.xyzw);
    FUN_0108d120(&aimed0, &to0, &up0, x0, y0, z0, axis0.x, axis0.y, axis0.z);
    _mm_store_ps(rotation0, _mm_load_ps(aimed0.v));
    recordsc8.at(unknowne4).joints[1].position = frames40.at(2).unknown0;
    float *rotation1 = &recordsc8.at(unknowne4).joints[1].rotation.x;
    const float x1 = frames40.at(2).unknown0.x;
    const float y1 = frames40.at(2).unknown0.y;
    const float z1 = frames40.at(2).unknown0.z;
    Vector4Loop aimed1;
    Float4A to1;
    _mm_store_ps(&to1.x, frames40.at(4).unknown0.vector());
    Float4A up1;
    _mm_store_ps(&up1.x, frames40.at(3).unknown0.vector());
    const AxisValue01353470 axis1 = axisY(frames40.at(2).unknown10.xyzw);
    FUN_0108d120(&aimed1, &to1, &up1, x1, y1, z1, axis1.x, axis1.y, axis1.z);
    _mm_store_ps(rotation1, _mm_load_ps(aimed1.v));
    Float4A &turned = recordsc8.at(unknowne4).joints[1].rotation;
    const Float4A aim(turned);
    turned.set(aim.w, aim.z, -aim.y, -aim.x);
    Pair013fb000 &last = recordsc8.at(unknowne4).joints[2];
    const Frame016c1128 &end = frames40.at(4);
    last.position = end.unknown0;
    last.rotation = end.unknown10.xyzw;
    Record013fb000 &entry = recordsc8.at(unknowne4);
    entry.lengths[0] = distance(entry.joints[1].position, entry.joints[0].position);
    entry.lengths[1] = distance(entry.joints[2].position, entry.joints[1].position);
}

/* derived names: FUN_01459de0's body (func_011af640.cpp) over this file's
 * class and frame entry */
void Object016d5760::FUN_013fc200(int side)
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
    FUN_0108d120(&aimed, &to, &up, x, y, z, axis.x, axis.y, axis.z);
    _mm_store_ps(rotation, _mm_load_ps(aimed.v));
    entries.at(unknowne4).frames[2] = frames40.at(3);
    entries.at(unknowne4).frames[3] = frames40.at(4);
    FrameEntry0108cf60 &record = entries.at(unknowne4);
    unknown10c[0] = distance(record.frames[1].unknown0, record.frames[3].unknown0);
    record.unknown80 = distance(record.frames[2].unknown0, record.frames[1].unknown0);
}
