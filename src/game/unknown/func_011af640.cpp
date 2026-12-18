/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"
#include "tlg_game_object0143e060.h"
#include "tlg_game_joint_chain.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_restpose013fc8f0.h"
#include "tlg_game_object00774560.h"

/* derived names: FUN_011af640 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad6150(D_15cb5dd, false);
Name D_5ad6154(D_15cb5e6, false);

/* FUN_014613c0 */
template void Array05943280<FrameEntry011af640>::resize(unsigned);

/* derived name: this file's frame set (tlg_game_frames013fb310.h) */
struct FrameSet011af640 : FrameSet013fa8d0 { /* derived name */
    FrameSet011af640();
};

/* FUN_01458990 */
FrameSet011af640::FrameSet011af640()
{
    frames.resize(4);
}

/* FUN_0145f630: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6408::Object016d6408(unsigned count) : model(0), count(count)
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

/* derived name: slot 3 of Object016d6468, its key function: the base holds
 * one body for it and 18 other slots (FUN_014328e0, leaf_014328e0.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Track016d6468 */
void Object016d6468::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: slot 3 of Object016d64d8, its key function, as
 * Object016d6468's above: the vtable emitted here, merged by the link stage
 * with the identical one of Track016d64d8 */
void Object016d64d8::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* slot 6: the current record's second frame turned from the direction to
 * its third frame toward the direction to the target's position (FUN_01401f60,
 * then the rotation multiplied by it), then its third frame the target and
 * its fourth the next; the second frame's position copied once (the same
 * bytes at 0x1403470, 0x1413df0, 0x141bbb0, 0x1434330, 0x1444550, 0x1456bb0
 * and 0x146f820) */
void Object016d6468::FUN_014622f0(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry011af640 &record = recordsc8.at(unknowne8);
    const Float4A &second = record.frames[1].unknown0; /* derived name */
    const Float4 origin(second.x, second.y, second.z, second.w);
    Float4 from = direction(origin, record.frames[2].unknown0);
    Float4 to = direction(origin, target.unknown0);
    Float4A turn;
    FUN_01401f60(&turn, &from, to);
    FUN_013cf1d0(&recordsc8.at(unknowne8).frames[1].unknown10.xyzw, turn);
    setFrame(recordsc8.at(unknowne8).frames[2], target);
    setFrame(recordsc8.at(unknowne8).frames[3], next);
}

/* FUN_01458df0: the part's constructor in line, the fields, every frame set
 * made three frames long, three records */
Track016d6468::Track016d6468() : unknown128()
{
    const Float4A unit(VECTOR_W);
    unknown140 = unit;
    unknown150 = unit;
    unknown160 = VECTOR_W.v;
    unknownc0 = 0;
    unknownc4 = 2;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(3);
    unknowne8 = 2;
    unknowne0 = 3;
    unknowne4 = 0;
    recordsc8.resize(3);
}

/* FUN_011b06a0: the array made two entries, the frames built from this
 * file's VECTOR_W; the block is reallocated to exactly two when the capacity
 * differs. Its two calls (FUN_01458a70's) pass 2, which the link carries into it. */
template void Array05943280<FrameTriple011b06a0>::resize(unsigned);

/* FUN_01458a70: the part's constructor in line, the fields, every frame set
 * made three frames long, the two entries again (Track016d6468's form). The
 * entries' resize, called here and in the part's constructor, is FUN_011b06a0
 * above: the link carries the count 2 of both calls into it (`cmp dword
 * [rbx+0xc], 2`, 0xe0 bytes) and keeps it out of line. */
Track016d64d8::Track016d64d8() : unknown130(0), unknown140(_mm_setzero_ps())
{
    unknownc0 = 0;
    unknownc4 = 2;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(3);
    unknowne8 = 1;
    unknowne0 = 2;
    unknowne4 = 0;
    entriesc8.resize(2);
}

/* derived names: the rotation that looks from a position toward a frame's
 * position with its up toward a vector, w not negative: when the up is within
 * five degrees of the look, it is turned toward the axis given (all the way at
 * two degrees and under) and made a unit; the unit's VECTOR_W when the look
 * has no length. FUN_0113f050, FUN_011c9800, FUN_0108d120, FUN_011663e0,
 * FUN_01191070 and FUN_010f1e40 are this body in other units (the same size,
 * each with its unit's VECTOR_W and VECTOR_ZERO). */
// NONMATCHING: 186/189 at the base's 962 bytes in a mini with func_00f509e0.cpp (round 1916C; single-unit the
// two helpers stay calls). relativeTo and makeUnit are out of line in func_00f509e0.cpp: the unit's SLP pairs
// the two lengths from the calls' results and the link inlines the subtractions afterwards (scalar `vsubss`
// paired by `vinsertps`, 0x11b07e9), makeUnit's own unit fixes its products' order (scale first, 0x11b08e4)
// and the w stored before them (0x11b08bc); the turn is the three-float vector's sum (the up's products, then
// the axis's, then the adds, 0x11b08d6..0x11b0902: every register the base's). LEFT, one place: the call of
// FUN_00f52470 sets `mov edx, 1` before the three float zeros; the base after them (0x11b0a24; the base's other
// callers the same, 0xf3ce86, 0xff131d). The SelectionDAG's bottom-up list (source order) takes FsFLD0SS (ID 7)
// before MOV32ri (ID 8), both at height 4 and the call's IR order; not found what gives the base the other.
void FUN_011b0780(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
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

/* derived name: a rotation multiplied on the right by another in place
 * (leaf_00616e70.cpp) */
void FUN_00616e70(Float4A *q, const Float4A *r); /* derived name */

/* derived names: a pose placed under its parent: the local position turned
 * by the parent's rotation and added to the parent's position, the
 * rotations multiplied (leaf_010efa90.cpp's place() over this file's frames) */
static inline Frame016c1128 place(const Frame016c1128 &parent,
                                  const Frame016c1128 &local) /* derived name */
{
    Frame016c1128 placed = parent;
    Float4A offset(local.unknown0.x, local.unknown0.y, local.unknown0.z, local.unknown0.w);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    placed.unknown0.x = parent.unknown0.x + offset.x;
    placed.unknown0.y = parent.unknown0.y + offset.y;
    placed.unknown0.z = parent.unknown0.z + offset.z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
    return placed;
}

/* derived name: a frame takes the rest pose of the index of the model's
 * skeleton data, rotation then position (each read again through the
 * skeleton's data: a vector stored may alias the pointer); takePose's form
 * (tlg_game_fade013d2490.h) without the turn to w not negative */
static inline void takeRestPose(Frame016c1128 &frame, const FadeModel013d4610 *model,
                                int index) /* derived name */
{
    _mm_store_ps(&frame.unknown10.xyzw.x, model->skeleton.data->restPoses[index].frame.rotation.v);
    _mm_store_ps(&frame.unknown0.x,
                 _mm_load_ps(&model->skeleton.data->restPoses[index].frame.position.x));
}

/* derived names: FUN_011b0780's rotation from a frame's position toward a
 * target frame's position, up toward a third frame's position, the axis
 * given by a rotation's y axis (FUN_013533f0); the two positions copied out
 * whole first (FUN_01459630 twice, FUN_01459de0) */
static inline void aim(Vector4Loop *out, const Frame016c1128 &from, const Frame016c1128 &target,
                       const Frame016c1128 &up, const Float4A &rotation) /* derived name */
{
    const float x = from.unknown0.x;
    const float y = from.unknown0.y;
    const float z = from.unknown0.z;
    Float4A to;
    _mm_store_ps(&to.x, _mm_load_ps(&target.unknown0.x));
    Float4A upward;
    _mm_store_ps(&upward.x, _mm_load_ps(&up.unknown0.x));
    Float4A axis;
    FUN_013533f0(&axis, rotation);
    FUN_011b0780(out, &to, &upward, x, y, z, axis.x, axis.y, axis.z);
}

/* derived name: the length of a frame's position */
static inline float length(const Float4A &v) /* derived name */
{
    return sqrtf(lengthSquared(v.x, v.y, v.z));
}

/* derived name: the distance between two frames' positions */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    return sqrtf(lengthSquared(a.x - b.x, a.y - b.y, a.z - b.z));
}

/* derived names: the side's frame of every key's set taken from the
 * skeleton's rest pose of the key, the five lengths of the first five
 * frames' positions, two sums of them, the chain of frames40 placed from the
 * first, then the current record: its first frame, its second frame's
 * position and the rotation FUN_011b0780 makes for it, its third and fourth
 * frames, and the two distances (called by FUN_01198010 and FUN_01458a70) */
// NONMATCHING: 1583 bytes for 1764, 9/357 single-unit (round 1816F, 5 compiles): every call, store and the
// first loop's body are the base's (the loop's counter unsigned, the frame taken through takeRestPose: the
// model held, the skeleton's data read again); the five roots are plain sqrtf (DAGCombiner::visitFSQRT's
// estimate and zero select under -ffast-math). LEFT, one cause: Frame016c1128's copy classes are the
// reverse of the base's. The base copies a frame by construction as ONE 32-byte move (place()'s parent and
// placed copies, `vmovups ymm0, [r14+r15-0x3c]` at 0x145a108, the stack aligned to 32) and by assignment
// as two 16-byte moves (frames40[0] at 0x145a0d5..0x145a0e6, the record's frames at 0x145a253, 0x145a366,
// 0x145a396), the placed frame written out as four qword loads and eight dword stores (0x145a1bf); here
// Float4A's user copy constructor makes construction lane by lane and the implicit assignment one ymm move.
// The model question of tlg_game_frame.h (round 1814F's +0x10), not this unit's.
void Object016d6468::FUN_01459de0(int side)
{
    for (unsigned i = 0; i < count; ++i) {
        takeRestPose(sets28.at(i).frames.at(side), model, values10.at(i));
    }
    for (int k = 0; k < 5; ++k)
        valuesf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108 = valuesf0.at(2) + valuesf0.at(3);
    unknown10c[1] = unknown108 + valuesf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    for (int i = 1; i < 5; ++i)
        frames40.at(i) = place(frames40.at(i - 1), sets28.at(i).frames.at(side));
    recordsc8.at(unknowne4).frames[0] = frames40.at(0);
    recordsc8.at(unknowne4).frames[1].unknown0 = frames40.at(1).unknown0;
    Vector4Loop rotation;
    aim(&rotation, frames40.at(1), frames40.at(3), frames40.at(2), frames40.at(2).unknown10.xyzw);
    _mm_store_ps(&recordsc8.at(unknowne4).frames[1].unknown10.xyzw.x, _mm_load_ps(rotation.v));
    recordsc8.at(unknowne4).frames[2] = frames40.at(3);
    recordsc8.at(unknowne4).frames[3] = frames40.at(4);
    FrameEntry011af640 &record = recordsc8.at(unknowne4);
    unknown10c[0] = distance(record.frames[1].unknown0, record.frames[3].unknown0);
    record.unknown80 = distance(record.frames[2].unknown0, record.frames[1].unknown0);
}

/* derived names: FUN_01459de0's form over Object016d64d8's entries: the
 * side's frames from the rest poses, the five lengths and two sums of them,
 * the chain placed, then the current entry: its first frame's position and
 * the rotation FUN_011b0780 makes for it toward the third, its second frame
 * the same toward the fifth, that rotation turned (w, z, -y, -x), its third
 * frame the fifth, and the two distances (called twice by FUN_01198010) */
// NONMATCHING: 1747 bytes for 1953, 9/384 single-unit (round 1816F, 2 compiles, one a diagnostic): the
// first loop, the five roots, the sums, the calls in order and the turn of the second rotation (w, z, -y,
// -x: 0x1459c71..0x1459c9b) are the base's. LEFT: FUN_01459de0's cause (Frame016c1128's copy classes). The
// diagnostic (headers restored): Float4A's copy constructor implicit and Frame016c1128's assignment member
// by member gave the place() copies as one ymm move, but 2082 bytes (the chain's loop unrolled, the parent
// not kept whole across FUN_0134b990 as the base keeps it in a 32-byte spill at 0x145a11c).
void Object016d64d8::FUN_01459630(int side)
{
    for (unsigned i = 0; i < count; ++i)
        takeRestPose(sets28.at(i).frames.at(side), model, values10.at(i));
    for (int k = 0; k < 5; ++k)
        arrayf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108[0] = arrayf0.at(1) + arrayf0.at(2);
    unknown108[1] = arrayf0.at(3) + arrayf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    for (int i = 1; i < 5; ++i)
        frames40.at(i) = place(frames40.at(i - 1), sets28.at(i).frames.at(side));
    entriesc8.at(unknowne4).frames[0].unknown0 = frames40.at(0).unknown0;
    Vector4Loop rotation;
    aim(&rotation, frames40.at(0), frames40.at(2), frames40.at(1), frames40.at(0).unknown10.xyzw);
    _mm_store_ps(&entriesc8.at(unknowne4).frames[0].unknown10.xyzw.x, _mm_load_ps(rotation.v));
    entriesc8.at(unknowne4).frames[1].unknown0 = frames40.at(2).unknown0;
    aim(&rotation, frames40.at(2), frames40.at(4), frames40.at(3), frames40.at(2).unknown10.xyzw);
    _mm_store_ps(&entriesc8.at(unknowne4).frames[1].unknown10.xyzw.x, _mm_load_ps(rotation.v));
    Float4A &turned = entriesc8.at(unknowne4).frames[1].unknown10.xyzw;
    turned.set(turned.w, turned.z, -turned.y, -turned.x);
    entriesc8.at(unknowne4).frames[2] = frames40.at(4);
    FrameTriple011b06a0 &entry = entriesc8.at(unknowne4);
    entry.distances[0] = distance(entry.frames[1].unknown0, entry.frames[0].unknown0);
    entry.distances[1] = distance(entry.frames[2].unknown0, entry.frames[1].unknown0);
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
void FUN_011b1830(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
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
    Vector4 turn = VECTOR_W;
    const Vector4 &half = VECTOR_HALF;
    const float hx = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float hy = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float hz = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    lane(turn.v, 0) = x * sx;
    lane(turn.v, 1) = y * sy;
    lane(turn.v, 2) = z * sz;
    lane(turn.v, 3) = cw;
    out->set(a.x, a.y, a.z, a.w);
    FUN_0134b990(&reinterpret_cast<const Float4A &>(turn), out);
    out->set(length * out->x, length * out->y, length * out->z, out->w);
}

/* slot 5, FUN_014607d0: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d64d8::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown118;
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown11c;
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

/* slot 9, FUN_01462f10: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d6468::FUN_01462f10(float t, const Frame016c1128 &from,
                                           const Frame016c1128 &to, const Float4A &pivot)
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
