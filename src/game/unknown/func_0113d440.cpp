/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_debugcolor013e8e90.h"
#include "tlg_game_directionto.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_heading.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_level0140b610.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_framevalues.h"
#include "tlg_game_name.h"
#include "tlg_game_unit_x.h"
#include "tlg_game_vector.h"
#include "tlg_game_object014068b0.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_object016c1640.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object013cd320_inline.h"
#include "tlg_game_reach013ff4e0.h"
#include "tlg_game_limb01459630.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_clamp.h"
#include "tlg_game_float4_operators.h"
#include "tlg_game_grid0097bb30.h"
#include "tlg_game_halfaxes0111e0ed.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016ab5d0.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016cde08.h"
#include "tlg_types.h"

/* derived names: FUN_0113d440 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c7d72[13];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad3690(D_15cb5dd, false);
Name D_5ad3694(D_15cb5e6, false);
Name D_5ad3698(D_15ca420, false);

/* FUN_0141d000: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_0110cc00, FUN_0141cc20). */
template void Array05943280<Element0141d000>::resize(unsigned);

/* FUN_0141d310 */
template void Array05943280<FrameEntry0113d440>::resize(unsigned);

/* FUN_0141d410 */
FrameSet0113d440::FrameSet0113d440()
{
    frames.resize(4);
}

/* derived name: slot 0 of Object016d5ce0, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5ce0
 * (tlg_game_object0140dc00.h) */
void Object016d5ce0::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01431750: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5ce0::Object016d5ce0(unsigned count) : model(0), count(count)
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

/* FUN_0141cc20: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6 (FUN_0140d390's bytes, func_010ef520.cpp,
 * with this file's part and element). Called twice by the holder's
 * constructor FUN_0110cc00 */
Object016d5d70::Object016d5d70()
    : Object016d5ce0(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108()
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

/* FUN_0141d0e0: the same over the other class, two frame entries, then
 * slot 10 (FUN_0140d6a0's bytes) */
Object016d5dc0::Object016d5dc0()
    : Object016d5ce0(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c()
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

/* derived name: slot 3 of Object016d5d70, its key function: the base holds
 * one body for it and 18 other slots (FUN_014328e0, leaf_014328e0.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Track016d5d70 */
void Object016d5d70::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: slot 3 of Object016d5dc0, its key function, as
 * Object016d5d70's above: the vtable emitted here, merged by the link stage
 * with the identical one of Track016d5dc0 */
void Object016d5dc0::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W: every frame set of the poser made `count` frames long */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void FUN_0141ce50(FramePoser013fccf0 *self, int count) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

void FUN_00fdae80(Float4A &rotation, int axis, float sine, float cosine); /* derived name */

extern int D_5945a14; /* derived name: the count of the objects made */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int number); /* derived name */

void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
void FUN_0140b340(void *out, const Float4 &value);                       /* derived name */
/* derived name: whether a point lies on the grid (0x1132eb7 to 0x1132f0f); what the last three hand over is not read: 0
 * at the four calls, the last two as 64-bit words in the callee (0x97bc3b, 0x97bc45) */
int FUN_0097bc20(Grid0097bb30 *grid, const Float4A *point, int unknown2, void *unknown3,
                 void *unknown4);
const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                               const Float4 &value);         /* derived name; leaf_013d0100.cpp */
void FUN_00978520(Grid0097bb30 *grid, const Float4A *point); /* derived name */

/* derived name: normalized() (tlg_game_vector.h) with another vector where the length is under the epsilon, w its own
 * (0x112c7d2 to 0x112c92e: VECTOR_W for the short one, 0x112c7ab). The length is compared with the four limits once, as
 * there: those of lanes 1, 2 and 0 stand in registers together (0x112c754 to 0x112c764), each tested for the divisor and
 * again for the choice (0x112c838 and 0x112c8b6, 0x112c853 and 0x112c8c6, 0x112c84a and 0x112c87e). */
static inline Float4A normalizedOr(const Float4A &v, const Float4A &otherwise) /* derived name */
{
    const float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    bool shorter[4]; /* derived name */
    for (int i = 0; i < 4; ++i)
        shorter[i] = length < lane(VECTOR_EPSILON.v, i);
    const Float4A divisor =
        select(Float4A(length, length, length, length), VECTOR_ONE.floats(), shorter);
    const Float4A unit =
        select(Float4A(v[0] / divisor.x, v[1] / divisor.y, v[2] / divisor.z, v[3] / divisor.w),
               otherwise, shorter);
    return Float4A(unit.x, unit.y, unit.z, v[3]);
}

/* derived name: a copy of an object, none for a type with flag 2 (as leaf_00618dc0.cpp's; 0x112be69 to 0x112be8e) */
static inline Object016b9108 *copyOf(Object016b9108 *source)
{
    if (source && !(source->type->flags & 2))
        return FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return 0;
}

/* derived names: a point moved onto a plane given by its normal and a point of it, along the normal made unit length;
 * nothing is done for a normal whose three components are all under 1e-10 in size. Local to this file (the base holds one
 * copy per file that uses it: FUN_010c37e0, FUN_00fbd2c0, FUN_012cf650, FUN_0124b740), the normal and the plane's point by
 * reference: the link passes their lanes in xmm0 to xmm5. Never inlined (D106): every call site a call (0x112cefa,
 * 0x112d115, 0x112d31d, two more in FUN_011331c0), no copy of the body in line in the base; without the mark the three
 * written here are taken in line. */
static NOINLINE void FUN_0113e1a0(Float4 *point, const Float4A &normal,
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
    const Float4 move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

void FUN_0113d640(float *value, float target, float speed, float step,
                  float threshold); /* derived name */

void FUN_0113e290(Float4A *value, const Float4A &target, float speed,
                  float step); /* derived name */

void FUN_00fbd3b0(Float4A *rotation, float sine, float cosine, int axis); /* derived name */

void FUN_00616e70(Float4A *rotation, const Float4A *by); /* derived name; leaf_00616e70.cpp */

void FUN_0113ef30(Float4 *point, const Float4 *goal, const Float4A *turn, float level,
                  float time); /* derived name; leaf_0113ef30.cpp */

void FUN_013707d0(Quaternion *out, float degrees); /* derived name; leaf_013707d0.cpp */

/* derived name: the path the condor follows, as a reference of the caller's own: taken for a test and dropped
 * (0x112cc35 to 0x112ccb3), then taken again for its direction (0x112ccd0 to 0x112cd8d) */
static inline Ref00503fb0<Object016ab1d8> detailPathOf(const Object016a8430 &condor)
{
    return condor.part5d8;
}

/* derived name: the settings of an instance's head */
static inline Object016cdd88 *baseParamOf(Object016c1640 &bird)
{
    return static_cast<Object016cdd88 *>(bird.ref2c0.get());
}

int FUN_014312a0(const Float4 &rotation, Float4 &axisAngle); /* derived name; below */

/* derived name: the angle of a cosine, in degrees (0x112e20a, 0x112e25a) */
static inline float degreesOf(float cosine)
{
    return acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
}

/* derived name: how far an angle has gone from one to another, 0 to 1: two sites, the two lanes of 0x112ea1d to
 * 0x112ea72 (70 to 100 degrees, 20 to 50) */
static inline float shareOf(float angle, float from, float to)
{
    const float within = angle < from ? from : minimum(angle, to);
    return (within - from) / (to - from);
}

/* derived name: the chain's seven frames of a pose as segments, each its length and its rotation. INFERRED as a function
 * from its two sites in FUN_0112bcd0 (pose 3, 0x1130b3d to 0x1130e21; pose 6, 0x1130e29 on): the chain is read once for
 * the seven and the list of its sets at each. */
static inline void segmentsOf(const Object016d5cb0 &chain, int pose,
                              Array05943280<Element016d5cb0> &segments)
{
    for (int i = 0; i < 7; ++i) {
        const Frame016c1128 &local = chain.local(i, pose);
        Element016d5cb0 &segment =
            segments[i]; /* read once for the two stores (0x1119e1a, 0x1119e8e) */
        segment.reach94 =
            sqrtf(local.unknown0.x * local.unknown0.x + local.unknown0.y * local.unknown0.y +
                  local.unknown0.z * local.unknown0.z);
        segment.unknown70 = local.unknown10.xyzw;
    }
}

/* derived names: a segment as a frame, its length along x and its rotation; and a segment set from one: the way there and
 * back is sqrtf(x * x), which leaves the length without its sign (0x11311a6, 0x11311df, 0x1131283), and the rotation
 * goes through the frame's (0x11311aa to 0x11311c3, 0x11311e3 to 0x11311fc, 0x1131273 to 0x1131297). The frame alone:
 * 0x11315c8 to 0x11315fe, 0x1131609 to 0x113163f, 0x1131a64 to 0x1131b03 */
static inline Frame016c1128 frameOf(const Element016d5cb0 &segment)
{
    return Frame016c1128(Float4A(segment.reach94, 0.0f, 0.0f, 1.0f), segment.unknown70);
}

static inline void setSegment(Element016d5cb0 &segment, const Frame016c1128 &frame)
{
    segment.reach94 =
        sqrtf(frame.unknown0.x * frame.unknown0.x + frame.unknown0.y * frame.unknown0.y +
              frame.unknown0.z * frame.unknown0.z);
    segment.unknown70 = frame.unknown10.xyzw;
}

/* derived name: a position and a rotation just made, stored as a segment: the rotation one copy of four plain
 * floats, unaligned at both ends (0x11316b9, 0x11316bd). The frame is made ahead of the segment's read: its array's data
 * is read behind the blend's call (0x1131643, 0x1131660), its place's three lanes together ahead of their products (0x1131648
 * to 0x1131658; 0x1132c33 to 0x1132c43) */
static inline void storeAsSegment(const JointFrame013eb0a0 &frame, Element016d5cb0 &segment)
{
    const Vector0077bac0 place(frame.position);
    segment.reach94 = sqrtf(place.x * place.x + place.y * place.y + place.z * place.z);
    segment.unknown70.data() = frame.rotation;
}

/* derived names: a pair and a vector moved from one toward another by a weight, as lerp013d43c0() moves a number, the end
 * read ahead of the start. The pair's way is made whole, then scaled, then the start added (0x112c1a4 to 0x112c1ed); a
 * vector goes lane by lane, z's difference, product and sum behind the stores of x and y at each of the four
 * (0x112c284, 0x112c2ff, 0x112c37a, 0x112c3f5). The end is taken by value: its z is read with its x and y at each of
 * the four (0x112c245, 0x112c2c0, 0x112c33b, 0x112c3b6), the start's behind the first sums (0x112c265). A vector's w is the start's, the same word where a set moves itself
 * (0x112c21f to 0x112c402 leave it). */
static inline Float2 lerp013d43c0(const Float2 &from, const Float2 &to, float weight)
{
    const Float2 way(to.x - from.x, to.y - from.y);
    return Float2(way.x * weight + from.x, way.y * weight + from.y);
}

static inline Float4 lerp013d43c0(const Float4 &from, Float4 to, float weight)
{
    return Float4((to.x - from.x) * weight + from.x, (to.y - from.y) * weight + from.y,
                  (to.z - from.z) * weight + from.z, from.w);
}

/* derived name: lanes() (tlg_game_rotation.h) for the aligned four floats: handed back by value, so the member made
 * from it is where the lanes are written, and each half of the constant is read ahead of its own two stores (the nine
 * vectors at +0x350 to +0x3ef of Object016c1640: 0x110ced8 to 0x110d077) */
static inline Float4A alignedLanes(const Vector4 &src)
{
    return Float4A(reinterpret_cast<const Float4Data &>(src));
}

/* derived names: the turn that brings the x axis to a direction, handed back by value: the last axis' stands in a
 * local's slot, shared with the getter's (-0x250: 0x11329a9), and the offsets' is handed on as it comes back, in a slot
 * of its own (-0x490: 0x1132a51, read at 0x1132a84 to 0x1132aa4) */
static inline Quaternion turnTo(const Float4 &direction)
{
    Quaternion turn;
    FUN_0140b340(&turn, direction);
    return turn;
}

/* derived name: a rotation undone: its four lanes read, then x, y and z negated (0x1132a84 to 0x1132adb) */
static inline Float4A conjugate(const Float4A &q)
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

/* derived name: two vectors' four lanes added by their shares. INFERRED as a function: the turned offset is made
 * (0x11322a3) ahead of the offset's read (0x11322e4) and of what is left of the share (0x11322cc), as an argument is, and
 * its slot (-0x460) is no other object's. Two more sites one after the other in FUN_01114f30 (0x1120123 to 0x11201b4,
 * 0x11201b8 to 0x1120200). */
static inline Float4A weighted(const Float4A &from, const Float4A &to, float share)
{
    return Float4A(from.x * (1.0f - share) + to.x * share, from.y * (1.0f - share) + to.y * share,
                   from.z * (1.0f - share) + to.z * share, from.w * (1.0f - share) + to.w * share);
}

/* derived name: a turn of `degrees` about an axis, over this file's VECTOR_HALF (0x112e4a2 to 0x112e5be, 0x112e5c6 to
 * 0x112e6cf): the half angle's sine as the cosine a quarter turn back, its cosine in w */
static inline void setTurn(Float4A &turn, const Float4 &axis, float degrees)
{
    const Vector4 &half = VECTOR_HALF;
    const float ax = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float ay = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float az = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float aw = degrees * 0.017453292f * lane(half.v, 3);
    const float cx = cosf(ax);
    const float cy = cosf(ay);
    const float cz = cosf(az);
    const float cw = cosf(aw);
    /* one value: its lanes are made, then stored together (0x112e58e to 0x112e5be, 0x112e69f to 0x112e6cf) */
    turn = Float4A(axis.x * cx, axis.y * cy, axis.z * cz, cw);
}

/* derived name: the neck's frames handed to the chain as its pose 6 (0x113065c to 0x11308f5): each in the space of the one before
 * it, the first under the chain's root, its length and its rotation; and each kept as its bone's. The list is read
 * once more ahead of the seven (0x113065c), its data at each (0x1130714). INFERRED as a function of its own, called once: its list is
 * released behind the call (0x11308fa to 0x113092e), ahead of the next part (0x1130933) that no branch reaches from
 * outside, and its slot is taken again (0x11315bb). The base holds no second site of it. */
inline void Command016c1640::neckToChain()
{
    const Array05943280<Frame016c1128> &neckFrames = *frames14e8;
    Frame016c1128 above(unknown10->root());
    Array01343a80<Element016d5cb0> segments;
    segments.resize(7);
    for (int i = 0; i < 7; ++i) {
        const Frame016c1128 placed(neckFrames.at(i));
        const Frame016c1128 local = toParentSpace(placed, above);
        segments[i].reach94 =
            sqrtf(local.unknown0.x * local.unknown0.x + local.unknown0.y * local.unknown0.y +
                  local.unknown0.z * local.unknown0.z);
        segments[i].unknown70 = local.unknown10.xyzw;
        above = placed;
        array1500.at(unknown10->bone(i)) = placed;
    }
    unknown10->FUN_01431450(6, segments);
}

/* derived name: a frame in its parent's space taken out of it, the inverse
 * of toParentSpace: the parent's frame copied lane by lane, the frame's
 * position turned by the parent's rotation and added to the parent's, and
 * the parent's rotation followed by the frame's. In
 * FUN_01430ae0 the parent's position, read for the copy (0x1430b21), stands
 * in registers over the turn and is added from them (0x1430bad): the file
 * sees that no call keeps the parent's address */
inline void fromParentSpace(Frame016c1128 &frame, const Frame016c1128 &parent) /* derived name */
{
    Float4A point;
    Frame016c1128 result(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    point = static_cast<const Float4Data &>(frame.unknown0);
    FUN_0134b990(&result.unknown10.xyzw, &point);
    const float x = parent.unknown0.x + point.x;
    const float y = parent.unknown0.y + point.y;
    const float z = parent.unknown0.z + point.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    FUN_00616e70(&result.unknown10.xyzw, &frame.unknown10.xyzw);
    frame = result;
}

/* derived name: the same for a frame handed on by value and handed back: the frame goes in a slot of its own and is copied
 * out of it behind the turn (0x1131b57 to 0x1131bb2, 0x1131d42 to 0x1131d85, 0x1132018 to 0x1132047) */
inline Frame016c1128 outOfParentSpace(Frame016c1128 frame,
                                      const Frame016c1128 &parent) /* derived name */
{
    fromParentSpace(frame, parent);
    return frame;
}

/* derived name: the neck's pose 6 moved toward what is to be followed, handed to the chain as its pose 8 and shared into every
 * key's (0x1130933 to 0x1133162). INFERRED as a function of its own, called once: its three lists are released
 * (0x1133099 to 0x1133162, and on the stopped way 0x1132420 to 0x1132473) ahead of the caller's last part (0x1133167),
 * the instance is read again at its head (0x1130937) though the caller holds it, and it takes nothing else from the
 * caller. The base holds no second site of it. */
inline void Command016c1640::followTarget()
{
    /* the instance, read once and kept for the three reads behind it (0x1130937; 0x1130970, 0x1130a37) */
    Object016c1640 *const self = owner;
    /* derived name: the bit masked at its load (0x1130944), brought down to 0 or 1 (0x1130af8) where it is joined */
    const int stopped = (self->unknown1c0[0] & 0x1000) != 0;
    int taken = 0; /* derived name: nothing is followed (0x1130958, 0x1130960) */
    if (unknown18->unknown10->unknown8 || unknown18->unknown6c) {
        taken = 1;
        followedShare.velocity = 0.0f;
    }

    /* the value the owner's animation holds, kept for the next step (0x1130970 to 0x1130a1f) */
    int lowered = 0; /* derived name (0x1130a00, 0x1130a0e, 0x113124f) */
    if (const CharacterAnimationExt *const animation =
            static_cast<const CharacterAnimationExt *>(self->unknown448->component(D_57db090))) {
        const float value = animation->unknown4a28 ? animation->unknown4a28->unknown4 : 0.0f;
        if (value < clipValue) {
            lowered = 1;
            unknown1964 = 0.0f;
        }
        clipValue = value;
    }

    /* the state's strength gone while the share still stands (0x1130a28 to 0x1130a57): 0 or 1 in a whole register
     * (0x11309d8, 0x1130a57), kept (0x1130a8f) for the offsets (0x11321fe, 0x1132308) */
    int faded = 0; /* derived name */
    if (unknown1968 > 0.0f && self->unknown460->unknown2068 < 1e-10f)
        faded = 1;

    /* the chain's poses 3 and 6 as segments, and the seven made of them (0x1130a63 to 0x1130b38, one after another, then
     * each made seven long): arrays with a lock, made free behind the heap's index (0x1130a9c, 0x1130ad3, 0x1130b16),
     * so each reads the thread's heap for itself */
    Array01343a80<Element016d5cb0> segments3;
    Array01343a80<Element016d5cb0> segments6;
    Array01343a80<Element016d5cb0> blended;
    segments3.resize(7);
    segments6.resize(7);
    blended.resize(7);
    segmentsOf(*unknown10, 3, segments3);
    segmentsOf(*unknown10, 6, segments6);

    /* the segments and the root as they stand, held at once (0x1131163 to 0x1131242), or as what is to be followed
     * alone (0x1131258 to 0x11314d5); the root is copied with each of the seven (0x113121f to 0x113123e, 0x11312a0) */
    if ((taken | stopped) || unknown1968 < 1e-5f) {
        for (int i = 0; i < 7; ++i) {
            setSegment(segments18f0[i], frameOf(segments3[i]));
            setSegment(segments1908[i], frameOf(segments3[i]));
            unknown1964 = 1.0f;
            frame1940 = unknown10->root();
            frame1920 = frame1940;
        }
    }
    if (lowered) {
        for (int i = 0; i < 7; ++i) {
            setSegment(segments1908[i], frameOf(segments3[i]));
            frame1940 = unknown10->root();
        }
    }

    /* not while the instance is stopped (0x11314de): what is behind it releases the three lists and goes back to
     * the caller's last part, as the way here does (0x1131726 to 0x1132479, 0x1133099 to 0x1133167) */
    if (!stopped) {
        /* what is held moves to what is to be followed, over the instance's time (0x11314e7 to 0x11315a0): each segment
         * (0x11315b0 to 0x11316d2), then the root (0x11316d8 to 0x113171b) */
        if (unknown1964 < 1.0f) {
            unknown1964 +=
                self->unknown404 < 1e-10f ? 1.0f : unknown18->unknown10->step14 / self->unknown404;
            unknown1964 = clampTo(unknown1964, 0.0f, 1.0f);
            for (int i = 0; i < 7; ++i) {
                storeAsSegment(
                    blend(frameOf(segments18f0[i]), frameOf(segments1908[i]), unknown1964),
                    segments18f0[i]);
            }
            setFrame(frame1920, blend(frame1920, frame1940, unknown1964));
        }

        /* pose 3, what is held and pose 6, each segment taken out of the space of the one before it (0x1131785 to
         * 0x11321e8), the held ones under the root's place with the held rotation (0x11317ed, 0x1131808): what turns and
         * moves a held frame into pose 3's is its offset, w pose 3's (0x1131d51) */
        /* the root and the held rotation are read ahead of the arrays' making (0x1131775, 0x1131785, 0x1131788,
         * 0x11317bd to 0x11317c9; the first array's first store 0x11317cd) */
        const Frame016c1128 &root = unknown10->root();
        /* copied whole, as aboveBlended is below: the address of its rotation is made here (0x1131804) and read through
         * there (0x1132b51) */
        Frame016c1128 above3(root);
        Frame016c1128 aboveHeld(Float4A(root.unknown0), Float4A(frame1920.unknown10.xyzw));
        Frame016c1128 above6(root);
        Frame016c1128 followed[7]; /* derived name: pose 6's */
        Frame016c1128 offsets[7];  /* derived name */
        Float4A bend(
            VECTOR_W); /* derived name: from the held end's x axis to pose 6's (0x1132173) */
        Float4A neckEnd(0.0f, 0.0f, 0.0f,
                        0.0f); /* derived name: pose 6's last place (0x11320be, 0x113218a) */
        /* the lists read at a signed index: the test of the last one stays 32 bits wide beside a 64-bit counter (`cmp eax,
         * 0x900` at 0x11320b6) */
        for (int i = 0; i < 7; ++i) {
            const Frame016c1128 posed = outOfParentSpace(frameOf(segments3.at(i)), above3);
            above3 = Frame016c1128(Float4A(posed.unknown0), Float4A(posed.unknown10.xyzw));
            const Frame016c1128 held = outOfParentSpace(frameOf(segments18f0.at(i)), aboveHeld);
            aboveHeld = Frame016c1128(Float4A(held.unknown0), Float4A(held.unknown10.xyzw));

            /* the way first (0x1131e1f, 0x1131e6c, 0x1131e83), then the rotation, both stored behind it */
            const Float4A apart(posed.unknown0.x - held.unknown0.x,
                                posed.unknown0.y - held.unknown0.y,
                                posed.unknown0.z - held.unknown0.z, posed.unknown0.w);
            const Float4A undone(-held.unknown10.xyzw.x, -held.unknown10.xyzw.y,
                                 -held.unknown10.xyzw.z, held.unknown10.xyzw.w);
            Float4A turn;
            FUN_013439c0(&turn, &undone, &posed.unknown10.xyzw);
            offsets[i].unknown0.data() = apart;
            offsets[i].unknown10.xyzw = turn;

            /* the lanes of the next one's parent read back from the list (0x1132051 to 0x11320a8) */
            followed[i] = outOfParentSpace(frameOf(segments6.at(i)), above6);
            above6 = Frame016c1128(static_cast<const Float4Data &>(followed[i].unknown0),
                                   static_cast<const Float4Data &>(followed[i].unknown10.xyzw));
            if (i == 6) {
                const AxisValue01353470 heldAxis = axisX(held.unknown10.xyzw);
                const AxisValue01353470 followedAxis = axisX(followed[i].unknown10.xyzw);
                FUN_013d0100(bend, &heldAxis, followedAxis.unaligned());
                /* the words read back above, held over the calls: the list is not read again (0x1132178 to
                 * 0x1132190) */
                neckEnd = above6.unknown0;
            }
        }

        /* an offset with a length is bent, none at the first and wholly at the last (0x1132230 to 0x11322fb) */
        for (int i = 0; i < 7; ++i) {
            Float4A &offset = offsets[i].unknown0;
            if (sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z) > 1e-10f) {
                const float share = i / 6.0f;
                offset = weighted(offset, turnedPoint(offset, bend), share);
            }
        }

        /* the offsets as they were last left once the strength is gone (0x1132318 to 0x1132417), else kept for that
         * (0x113247e to 0x1132579) */
        if (faded) {
            for (int i = 0; i < 7; ++i)
                offsets[i] = frames1980[i];
        } else {
            for (int i = 0; i < 7; ++i)
                frames1980[i] = offsets[i];
        }

        /* pose 6 moved by the offsets (0x1132581 to 0x1132767), each frame's x axis laid along its way to the next
         * (0x1132770 to 0x113297f), the last one's turned by the x axis of its offset's rotation (-0x120 at 0x113298c, in
         * the array at -0x1f0; 0x1132985 to 0x1132a0e) */
        for (int i = 0; i < 7; ++i)
            followed[i].unknown0.unaligned() += offsets[i].unknown0.unaligned();
        for (int i = 0; i < 6; ++i) {
            const Float4A &here = followed[i].unknown0;
            const Float4A &next = followed[i + 1].unknown0;
            /* a copy of the axis handed back, as the two below: both its words are read ahead of the first store
             * (0x11327d3 to 0x11327f0; 0x113299b, 0x11329a2; 0x1132a43, 0x1132a4a), where the two ends' axes above are
             * the objects handed back, a word read and stored after the other (0x11320f2 to 0x1132125) */
            const Float4A axis = axisX(followed[i].unknown10.xyzw);
            const Float4A way = normalizedOr(
                Float4A(next.x - here.x, next.y - here.y, next.z - here.z, next.w), axis);
            Float4A turn;
            FUN_01401f60(&turn, &axis, way.unaligned());
            followed[i].unknown10.xyzw = product(turn, followed[i].unknown10.xyzw);
        }
        const Float4A lastAxis = axisX(offsets[6].unknown10.xyzw);
        const Quaternion lastTurn = turnTo(lastAxis.unaligned());
        /* assigned as a rotation: its address is the one the array's making stored through, kept in a register for the
         * product's argument and the store (rbx: 0x11329df, 0x11329ed, 0x1132a0e). INFERRED from it */
        followed[6].unknown10 = product(followed[6].unknown10, lastTurn);
        FUN_0113d0f0(followed);

        /* what an offset's rotation turns beyond its x axis goes into each frame (0x1132a30 to 0x1132b15) */
        for (int i = 0; i < 7; ++i) {
            const Float4A axis = axisX(offsets[i].unknown10.xyzw);
            /* the turn, the turn undone and the product stored back are values of their calls, not locals: each has a
             * slot of its own (-0x490 at 0x1132a51, -0x4a0 at 0x1132aad, -0x4b0 at 0x1132a1c; so have the two products
             * above, -0x470 at 0x11325a2 and -0x480 at 0x11329e3), where the twist's is shared (-0x240). The turn's slot
             * stands ahead of the undone one's: INFERRED from it: a statement of its own, the call's value named */
            const Quaternion &turn = turnTo(axis.unaligned());
            const Float4A twist = product(conjugate(turn.xyzw), offsets[i].unknown10.xyzw);
            followed[i].unknown10.xyzw = product(followed[i].unknown10.xyzw, twist);
        }

        /* the frames handed to the chain as its pose 8, each in the space of the one before it, as the neck's are as its
         * pose 6 (0x1132b1b to 0x1132d09) */
        Frame016c1128 aboveBlended(root);
        for (int i = 0; i < 7; ++i) {
            /* made a pair again ahead of the segment: its rotation read as four plain floats (0x1132c4b), kept beside
             * the length's making (0x1132c58) and copied so into the segment (0x1132ca7, 0x1132caf), where the neck's
             * goes over as one aligned vector (0x1130876, 0x113087c) */
            const Frame016c1128 local = toParentSpace(followed[i], aboveBlended);
            storeAsSegment(JointFrame013eb0a0(local.unknown0, local.unknown10.xyzw), blended[i]);
            aboveBlended = followed[i];
        }
        const Float4A end(followed[6].unknown0);
        unknown10->FUN_01431450(8, blended);

        /* how far pose 6 goes over to pose 8: nothing in two of the instance's states (0x1132d0e to 0x1132d69). The
         * strength (derived name) is read ahead of the state (0x1132d15, 0x1132d1d), as the neck's is (0x112cba6). The share is made ahead of the two
         * states' test and taken back in them: INFERRED from the tests' order, 21 first (0x1132d53, 0x1132d58) */
        float share = 0.0f; /* derived name */
        const float followStrength = unknown18->unknownc8 * unknown18->unknownc8;
        const Object0112cbb2 *const state = self->unknown460;
        if (!state->unknown2c) {
            share = followStrength * state->unknown2068;
            if (state->unknown4 == 21 || state->unknown4 == 18)
                share = 0.0f;
        }

        /* less of it where the owner's grid is met by the old end, the new one, or half their way beyond either
         * (0x1132d71 to 0x1132f30) */
        if (Grid0097bb30 *const grid =
                static_cast<Object016ab5d0 *>(self->owner.get())->held4d8.get()) {
            const Vector0077bac0 way(end.x - neckEnd.x, end.y - neckEnd.y, end.z - neckEnd.z);
            if (way.x * way.x + way.y * way.y + way.z * way.z >= 0.5f) {
                static const float D_1557450[4] = {0.0f, 0.3f, 0.6f, 0.8f}; /* derived name */
                const Float4A points[4] = {neckEnd,
                                           Float4A(neckEnd.x + way.x * 0.5f,
                                                   neckEnd.y + way.y * 0.5f,
                                                   neckEnd.z + way.z * 0.5f, neckEnd.w),
                                           end,
                                           Float4A(end.x + way.x * 0.5f, end.y + way.y * 0.5f,
                                                   end.z + way.z * 0.5f, end.w)};
                for (int i = 0; i < 4; ++i) {
                    if (FUN_0097bc20(grid, &points[i], 0, 0, 0)) {
                        share *= D_1557450[i];
                        break;
                    }
                }
            }
        }
        followedShare.target = share;
        followedShare.step(unknown18->unknown10->step14);
        const float weight =
            fade013e7030::clamp(followedShare.value, 0.0f, 1.0f); /* derived name */
        unknown1968 = weight;

        /* every key's pose 6 moved toward its pose 8 (0x1133015 to 0x1133097): the chain read once ahead of them
         * (0x1133024), its count and its frames at each (0x1133040, 0x113308f); the weight handed on is the value just
         * stored, kept over the calls (0x113301c, 0x113306e) */
        Object016d5cb0 *const chain = unknown10;
        for (unsigned i = 0; i < chain->keyCount(); ++i) {
            Frame016c1128 &frame = chain->frame(i, 6);
            JointFrame013eb0a0 between;
            FUN_00f861d0(between, frame, chain->frame(i, 8), weight);
            setFrame(frame, between);
        }
    }
}

/* derived name: the neck laid from the head's bone as the skeleton stands to the head's new place, and its frames turned
 * (0x112e735 to 0x1130656). INFERRED as a function of its own, called once: the instance is read again at its head
 * (0x112e735) though the caller holds it, it takes nothing else from the caller, and its locals' slots are taken again
 * behind it (the pose's -0x240 at 0x1133015, the curve's ends -0x2a0 and -0x2b0 at 0x11311f4 and 0x11314ae, the frame's
 * axis -0x450 at 0x1132031). The base holds no second site of it. */
inline void Command016c1640::layNeck()
{
    /* the instance, read anew (0x112e735) and kept for the whole part */
    Object016c1640 *const instance = owner;
    const Object016cdd88 *const settings = baseParamOf(*instance);
    float bend = 1.0f;    /* derived name: of the last two joints' angle (0x112f01a) */
    float stretch = 1.0f; /* derived name: of the neck's curve (0x112f242) */
    /* how straight the neck lies: the way from the first frame of +0x14e8 to the head's place against the y axis of
     * unknown18's rotation (20 to 50 degrees) and against the head's x axis turned back (70 to 100 degrees) */
    if (!(instance->unknown1c0[0] & 0x4000)) {
        const Float4A up = axisY(unknown18->rotation30);
        const Float4A &first = frames14e8->at(0).unknown0;
        const Float4A way = normalizedOr(Float4A(point1400.x - first.x, point1400.y - first.y,
                                                 point1400.z - first.z, point1400.w),
                                         up);
        const float raised = degreesOf(way.x * up.x + way.y * up.y + way.z * up.z);
        const AxisValue01353470 ahead = axisX(rotation1410);
        const float bent = degreesOf(-way.x * ahead.x - way.y * ahead.y - way.z * ahead.z);
        const float share = shareOf(bent, 70.0f, 100.0f) * shareOf(raised, 20.0f, 50.0f);
        const float held = share < 0.7f ? 0.7f : minimum(share, 1.0f);
        /* one less it made in each place (0x112eab6, 0x112eb2c) */
        if (unknown18->unknown6c)
            straight1a60 = 1.0f - held;
        FUN_0113d640(&straight1a60, 1.0f - held, 8.0f, unknown18->unknown10->step14, 1e-10f);
        bend = 1.0f - straight1a60 + straight1a60 * instance->unknown40c;
        stretch = 1.0f - straight1a60 + straight1a60 * instance->unknown410;
    } else {
        if (unknown18->unknown6c)
            straight1a60 = 0.0f;
        FUN_0113d640(&straight1a60, 0.0f, 8.0f, unknown18->unknown10->step14, 1e-10f);
    }
    instance->unknown460->unknown20e4 = straight1a60;

    /* the head's bone as the skeleton stands (0x112ebe9, 0x112ebfe) */
    Frame016c1128 pose;
    const int bone = unknown10->bone(0);
    instance->FUN_013ce2d0(&pose.unknown0, bone, instance->poses);
    instance->FUN_013ce660(&pose.unknown10, bone, instance->poses);

    /* the head's place turned about its z axis: by the angle between the x axes of the last two of the seven joints,
     * laid out as the elements of the track are, or by the settings' own */
    Frame016c1128 aimed(point1400, rotation1410);
    if (!(instance->unknown1c0[0] & 0x400)) {
        Array01343a80<Element016d5cb0> chain;
        chain.resize(7);
        /* read once for the seven, its array at each (0x112ec81; 0x112ec93, 0x112ed0b) */
        const Object016d5cb0 &way = *unknown10;
        for (int i = 0; i < 7; ++i) {
            const Frame016c1128 &joint = way.local(i, 0);
            chain[i].reach94 =
                sqrtf(joint.unknown0.x * joint.unknown0.x + joint.unknown0.y * joint.unknown0.y +
                      joint.unknown0.z * joint.unknown0.z);
            chain[i].unknown70 = joint.unknown10.xyzw;
        }
        const AxisValue01353470 upper = axisX(chain[5].unknown70);
        const AxisValue01353470 last = axisX(chain[6].unknown70);
        const float degrees =
            bend * degreesOf(upper.x * last.x + upper.y * last.y + upper.z * last.z);
        Quaternion turnZ;
        FUN_013707d0(&turnZ, degrees);
        FUN_00616e70(&aimed.unknown10.xyzw, &turnZ.xyzw);
        instance->unknown460->unknown20e0 = degrees;
    } else {
        Quaternion turnZ;
        FUN_013707d0(&turnZ, settings->headToNeckAngle);
        FUN_00616e70(&aimed.unknown10.xyzw, &turnZ.xyzw);
        instance->unknown460->unknown20e0 = settings->headToNeckAngle;
    }

    /* the pivot set's bone lengths (0x112f0ee to 0x112f13f) */
    float boneLenMin = 0.25f;
    float boneLenMax = 0.5f;
    if (const Object016cde08 *const set = instance->ref2d8.get()) {
        boneLenMin = set->neckBoneLenMin;
        boneLenMax = set->neckBoneLenMax;
    }
    instance->unknown460->unknown20e8 = boneLenMin;
    instance->unknown460->unknown20ec = boneLenMax;

    /* the neck's curve from the head's bone as the skeleton stands to its new place, along the x axis of each, each
     * tangent as long as the way between them by `stretch` (0x112f147 to 0x112f242); its points in equal steps are the
     * frames' positions (0x112f25e to 0x112f3c1), the list read once ahead of them (0x112f147, 0x112f38d) */
    Array05943280<Frame016c1128> &frames = *frames14e8;
    /* each end is copied whole, by one move, the first write of its slot (0x112f180, 0x112f1b6): assigned */
    Float4A start;
    Float4A end;
    const AxisValue01353470 fromAxis = axisX(pose.unknown10.xyzw);
    start = pose.unknown0;
    const AxisValue01353470 toAxis = axisX(aimed.unknown10.xyzw);
    end = aimed.unknown0;
    const Float4 startAxis(fromAxis.x, fromAxis.y, fromAxis.z, 0.0f);
    const Float4 endAxis(toAxis.x, toAxis.y, toAxis.z, 0.0f);
    /* read from the frames and not from the copies (0x112f1ae, 0x112f1cd, 0x112f1dd) */
    const Vector0077bac0 way(aimed.unknown0.x - pose.unknown0.x, aimed.unknown0.y - pose.unknown0.y,
                             aimed.unknown0.z - pose.unknown0.z);
    const float reach = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z) * stretch;
    Float4A point(0.0f, 0.0f, 0.0f, 0.0f);
    Float4 tangent(0.0f, 0.0f, 0.0f, 0.0f);
    float at = 0.0f;
    for (int i = 0; i <= unknown14b0; ++i) {
        Curve00517a50::FUN_00517a50(&point.unaligned(), &tangent, start, end, startAxis * reach,
                                    endAxis * reach, at);
        frames.at(i).unknown0 = point;
        at += unknown14b4;
    }

    /* where an end's axis points against the way, the curve runs back past that end: the place where it is level with the
     * end again, by ten halvings (0x112f40b to 0x112f61c, 0x112f660 to 0x112f860) */
    float first = 0.0f;
    if (startAxis.x * way.x + startAxis.y * way.y + startAxis.z * way.z < 0.0f) {
        float low = 0.0f;
        float high = 1.0f;
        first = 0.5f;
        for (int i = 0; i < 10; ++i) {
            Curve00517a50::FUN_00517a50(&point.unaligned(), &tangent, start, end, startAxis * reach,
                                        endAxis * reach, first);
            if ((point.x - start.x) * way.x + (point.y - start.y) * way.y +
                    (point.z - start.z) * way.z <
                0.0f)
                low = first;
            else
                high = first;
            first = (low + high) * 0.5f;
        }
    }
    float last = 1.0f;
    if (endAxis.x * way.x + endAxis.y * way.y + endAxis.z * way.z < 0.0f) {
        float low = 0.0f;
        float high = 1.0f;
        last = 0.5f;
        for (int i = 0; i < 10; ++i) {
            Curve00517a50::FUN_00517a50(&point.unaligned(), &tangent, start, end, startAxis * reach,
                                        endAxis * reach, last);
            if ((point.x - end.x) * way.x + (point.y - end.y) * way.y + (point.z - end.z) * way.z <
                0.0f)
                low = last;
            else
                high = last;
            last = (low + high) * 0.5f;
        }
    }

    /* the frames between the ends, evenly spaced along the curve between `first` and `last` (0x112f888 to 0x112fbc9): from
     * each one on, the rest are laid in equal steps (the last frame at 1: 0x112f9a0) and the way from each to the one
     * before it kept in its w (0x112fab5); the frame's place is then moved on by the mean way over its own */
    for (int i = 1; i < unknown14b0; ++i) {
        float total = 0.0f;
        int count = 0;
        for (int j = i; j <= unknown14b0; ++j) {
            const float place = j == unknown14b0
                                    ? 1.0f
                                    : first + (last - first) * static_cast<float>(j - i + 1) /
                                                  static_cast<float>(unknown14b0 - i + 1);
            Curve00517a50::FUN_00517a50(&frames.at(j).unknown0.unaligned(), &tangent, start, end,
                                        startAxis * reach, endAxis * reach, place);
            Float4A &here = frames.at(j).unknown0;
            const Float4A &before = frames.at(j - 1).unknown0;
            const Vector0077bac0 apart(here.x - before.x, here.y - before.y, here.z - before.z);
            const float length = sqrtf(apart.x * apart.x + apart.y * apart.y + apart.z * apart.z);
            here.w = length;
            total += length;
            ++count;
        }
        /* one division by the count, multiplied in twice (0x112fb40, 0x112fb54, 0x112fb58) */
        const float inverse = 1.0f / static_cast<float>(count);
        first += (last - first) * inverse * (total * inverse) / frames.at(i).unknown0.w;
        Curve00517a50::FUN_00517a50(&point.unaligned(), &tangent, start, end, startAxis * reach,
                                    endAxis * reach, first);
        frames.at(i).unknown0 = point;
    }

    /* the head's bone as the skeleton stands, its number read anew (0x112fc20 to 0x112fc36) and kept for the three reads
     * (r13), beside the place of its parent */
    Frame016c1128 laid;
    Float4A parentPlace(0.0f, 0.0f, 0.0f, 0.0f);
    const int headBone = unknown10->bone(0);
    instance->FUN_013ce2d0(&laid.unknown0, headBone, instance->poses);
    instance->FUN_013ce660(&laid.unknown10, headBone, instance->poses);
    instance->FUN_013ce2d0(&parentPlace, instance->bone(headBone)->parentIndex, instance->poses);

    /* its x axis laid along its way from the parent: the axis is made first (0x112fc8c), then the way (0x112fc91 to
     * 0x112fd27) */
    const AxisValue01353470 boneAxis = axisX(laid.unknown10.xyzw);
    const Float4A boneWay = directionTo(parentPlace, laid.unknown0);
    const Object0020d4b0 straighten(boneAxis, boneWay);
    laid.unknown10.xyzw = product(straighten.rotation.xyzw, laid.unknown10.xyzw);

    /* two frames, each copied whole (0x112fd7f to 0x112fdbe): the head's new one and the bone's as it was laid */
    const Frame016c1128 goal(point1400, rotation1410);
    const Frame016c1128 rest(laid);
    /* here the way is read first (0x112fdce to 0x112fdfe), then the axis (0x112fe06), and the way made unit behind it
     * (0x112fe30 to 0x112fe90) */
    const Vector0077bac0 goalWay(goal.unknown0.x - rest.unknown0.x,
                                 goal.unknown0.y - rest.unknown0.y,
                                 goal.unknown0.z - rest.unknown0.z);
    const AxisValue01353470 restAxis = axisX(rest.unknown10.xyzw);
    const float squared = goalWay.x * goalWay.x + goalWay.y * goalWay.y + goalWay.z * goalWay.z;
    const float scale = squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
    const Object0020d4b0 swing(
        restAxis, Float4A(scale * goalWay.x, scale * goalWay.y, scale * goalWay.z, 0.0f));
    /* what the head's rotation is turned by beyond that swing (0x112feb5 to 0x112ff1f) */
    const Float4A swung = product(swing.rotation.xyzw, rest.unknown10.xyzw);
    const Float4A undone(-swung.x, -swung.y, -swung.z, swung.w);
    /* kept as one vector: the product's slot is read whole once (0x112ff43) and the lanes are taken from that register,
     * ahead of its negation (0x112ff64 to 0x112ff8c, 0x112ffa8); INFERRED from the order: the swing's lanes stand behind
     * its negation (0x112ffbc to 0x112ffd2) */
    const Vector4 twist(product(goal.unknown10.xyzw, undone));

    /* the frames' rotations: the twist and the swing shared out evenly from none at the first (0x112ff24 to 0x113062d),
     * and each frame's x axis laid along its way to the next, the axis made first (0x1130536, 0x1130559) */
    const int lastFrame = frames.size() - 1;
    /* one division ahead of the frames, its 1 read above the test (0x112ff29, 0x112ff60) */
    const float perFrame = 1.0f / static_cast<float>(lastFrame);
    for (int i = 0; i < lastFrame; ++i) {
        const float share = static_cast<float>(i) * perFrame;
        /* each from the rotation that turns nothing, its two words read in the frame (0x1130000, 0x1130007; 0x11301ac,
         * 0x11301b3 behind the first arc's calls); the twist and the swing do not change in them and are read whole once
         * ahead of them, each with its lanes and its negation (0x112ff43 to 0x112ffa8, 0x112ffb4 to 0x112fff0) */
        /* each kept as one vector, as the twist is: the blend's three ways out meet in one register, stored once behind
         * them (0x11301d5, 0x113026d, 0x1130295, the store 0x11302a2; the second's 0x1130506) */
        const Vector4 twisted(slerp(unitRotation(), twist.data(), share));
        const Vector4 swayed(slerp(unitRotation(), swing.rotation.xyzw, share));
        const Float4A carried =
            product(product(twisted.floats(), swayed.floats()), rest.unknown10.xyzw);
        const AxisValue01353470 frameAxis = axisX(carried);
        const Float4A frameWay = directionTo(frames.at(i).unknown0, frames.at(i + 1).unknown0);
        const Object0020d4b0 along(frameAxis, frameWay);
        /* made in a slot the axis has left (0x11305ef), then copied whole (0x113061f) */
        Float4A aligned;
        FUN_013439c0(&aligned, &along.rotation.xyzw, &carried);
        frames.at(i).unknown10.xyzw = aligned;
    }
    /* the last one takes the head's own, whatever the count (0x1130633 to 0x1130656) */
    frames.at(lastFrame).unknown10.xyzw = goal.unknown10.xyzw;
}

/* derived name: whether a rotation is within 45 degrees of another, by its x and its y axis (0x112e0c8 to 0x112e28d).
 * INFERRED as a function, called once: the base keeps 1 for near on every way (0x112e07e, 0x112e280, 0x112e28d), as an
 * answer handed back is kept; a flag of the caller's cleared behind the test is kept as its opposite */
static inline bool isNear(const Float4A &rotation, const Float4A &last)
{
    const AxisValue01353470 placeX = axisX(rotation);
    const AxisValue01353470 lastX = axisX(last);
    const float cosineX = dot(placeX.x, placeX.y, placeX.z, lastX.x, lastX.y, lastX.z);
    const AxisValue01353470 placeY = axisY(rotation);
    const AxisValue01353470 lastY = axisY(last);
    /* its three products are made ahead of the first test (0x112e1ca to 0x112e202), as a call's value is */
    const float cosineY = dot(placeY.x, placeY.y, placeY.z, lastY.x, lastY.y, lastY.z);
    if (degreesOf(cosineX) > 45.0f || degreesOf(cosineY) > 45.0f)
        return false;
    return true;
}

/* derived name: the neck's and the head's ratios, their ease, the head's place and the turn it is given (0x112cba3 to
 * 0x112e734). INFERRED as a function of its own, called once: behind FUN_011331c0 the instance is read again (0x112cba3)
 * and its settings with it (0x112cbc0), though the caller holds those settings to its end (-0x6c8, 0x113317d); both are
 * then kept over the whole part (the instance in r15 to 0x112de18, no second read at 0x112ddbc), and the next part reads
 * the instance anew (0x112e735). It names no local of the caller, and its locals' slots are taken again behind it
 * (-0x210 from 0x112d596, -0x1f0 from 0x112d746, -0x3d0 from 0x112d7a3, -0x3f0 from 0x112e030). The base holds no second
 * site of it. */
inline void Command016c1640::placeHead()
{
    Object016c1640 *const bird = owner;
    const float strength = unknown18->unknownc8 * unknown18->unknownc8;
    const float neckScale = strength * bird->unknown460->unknown1d90;
    const float headScale = strength * bird->unknown460->unknown1dc8;
    /* read behind the scales' own reads (0x112cbc0; 0x112cbaa, 0x112cbb2) */
    Object016cdd88 *const param = baseParamOf(*bird);
    float across = 1.0f; /* derived name (0x112bd01; 0x112d4f7, 0x112d534, 0x112d546) */
    if (condor13d8 && bird->unknown460->unknown2c && condor13d8->part5d8.get()) {
        /* read once behind the null test and ahead of the raise (0x112cc18), kept over the raise and the release, tested
         * behind them (0x112ccb3). An int: the word is masked where it is read (0x112cc1f) and the masked word tested
         * whole */
        const int hidden = unknown18e0 & 1;
        if (detailPathOf(*condor13d8).get()) {
            if (!hidden) {
                const Float4A direction = detailPathOf(*condor13d8).get()->BaseDir;
                const Float4A moved(point6c0.x - point1540.x, point6c0.y - point1540.y,
                                    point6c0.z - point1540.z, 0.0f);
                Float4A side = axisX(rotation1550);
                const Float4A up = axisY(rotation1550);
                const Float4A position = unknown18->position20;

                /* three points about the position, each put on the plane through it across `up`, and the ways to them:
                 * along the path, along the way moved, to the side (0x112ce61 to 0x112d4de) */
                Float4 ahead(position.x + direction.x, position.y + direction.y,
                             position.z + direction.z, position.w);
                FUN_0113e1a0(&ahead, up, position);
                const Float4A pathWay =
                    normalizedOr(Float4A(ahead.x - position.x, ahead.y - position.y,
                                         ahead.z - position.z, ahead.w),
                                 side);
                Float4 next(position.x + moved.x, position.y + moved.y, position.z + moved.z,
                            position.w);
                FUN_0113e1a0(&next, up, position);
                const Float4A movedWay = normalizedOr(
                    Float4A(next.x - position.x, next.y - position.y, next.z - position.z, next.w),
                    side);
                Float4 beside(position.x + side.x, position.y + side.y, position.z + side.z,
                              position.w);
                FUN_0113e1a0(&beside, up, position);
                side = normalizedOr(Float4A(beside.x - position.x, beside.y - position.y,
                                            beside.z - position.z, beside.w),
                                    side);
                if (pathWay.x * movedWay.x + pathWay.y * movedWay.y + pathWay.z * movedWay.z >
                    0.0f) {
                    across = 1.0f;
                } else {
                    /* 0 is stored ahead of the jump (0x112d534) and stays where the place is not at least 0 (0x112d53c); else
                     * the smaller of it and 1 (0x112d53e) */
                    const float place =
                        side.x * pathWay.x + side.y * pathWay.y + side.z * pathWay.z;
                    across = 0.0f;
                    if (place >= 0.0f)
                        across = minimum(place, 1.0f);
                }
            }
        }
    }
    FUN_0113d640(&easedSide, across, 5.0f, timeStep, 1e-10f);
    if (unknown18->unknown6c)
        easedSide = 1.0f;
    /* INFERRED as a local: kept over the release of the support (0x112d663, 0x112d6b2) for the head (0x112d764) */
    const float eased = fade013e7030::clamp(easedSide, 0.0f, 1.0f);
    easedSide = eased;

    float neck = eased * neckScale;
    /* the neck support of the owner */
    Grid0097bb30 *support = 0;
    if (bird->owner.get())
        support = static_cast<Object016ab5d0 *>(bird->owner.get())->neckSupport();
    /* derived name: the answer kept as a byte (0x112d6bf, 0x112d6df, 0x112d710) and tested again as one (0x112da33) */
    const bool supported = support != 0;
    if (supported && (baseParamOf(*bird)->ctrlFlags & 0x20) &&
        (baseParamOf(*bird)->ctrlFlags & 0x100) && !support->unknown1d8)
        neck = 1.0f;
    /* derived name: an int (`movzx esi, al` at 0x112d729, `test ecx, ecx` at 0x112d9bf) */
    int forced = 0;
    if (bird->ref2d0.get())
        forced = bird->ref2d0.get()->forceParentCheck == 1;

    Vector4Loop radius(param->parentRadiusNeck[0], param->parentRadiusNeck[1],
                       param->parentRadiusHead[0], param->parentRadiusHead[1]);
    if (unknown18->unknown6c)
        parentRadius = radius;
    float head = eased * headScale;
    FUN_0113e290(&parentRadius.floats(), radius.floats(), 4.0f, unknown18->unknown10->step14);

    /* the way to the parent's place, parentOfs turned with its frame: under the radii each ratio falls with it */
    const Float4A from = unknown18->position80;
    Frame016c1128 parent = frame1460;
    Float4A ofs;
    FUN_01343bb0(&ofs, param->parentOfs, parent.unknown10.xyzw);
    /* the three sums made before any is stored (0x112d811, 0x112d821, 0x112d829; 0x112d831 to 0x112d841) */
    add(parent.unknown0, ofs);
    if (unknown18->parentRatio >= param->parentValidRatio)
        parentTime = param->parentValidTime;
    bird->parentRatio33c[0] = unknown18->parentRatio;
    if (parentTime > 0.0f) {
        const float way = distance(from, parent.unknown0);
        float neckLimit =
            clampUnit013d43c0((way - parentRadius[0]) / (parentRadius[1] - parentRadius[0]));
        float headLimit =
            clampUnit013d43c0((way - parentRadius[2]) / (parentRadius[3] - parentRadius[2]));
        if (supported && (baseParamOf(*bird)->ctrlFlags & 0x20) && !forced &&
            (baseParamOf(*bird)->ctrlFlags & 0x100) &&
            (support->adjustNeckCurrentTime > 0.0f || support->unknown884 > 0.0f) &&
            !support->isUnsteady()) {
            neckLimit = 1.0f;
            headLimit = 1.0f;
        }
        if (neckLimit < neck)
            neck = neckLimit;
        if (headLimit < head)
            head = headLimit;
        parentTime -= timeStep;
    }
    if (supported && !forced &&
        bird->unknown460->unknown3be0 * bird->unknown460->unknown3ba4 > 0.0f) {
        /* INFERRED as locals: stored here alone, ahead of the tests (0x112da74, 0x112da82), and stored again clamped
         * (0x112db24, 0x112db43); the ratios themselves stay in a register */
        float neckEscape = neck;
        float headEscape = head;
        if (support->holdEscapeRatios(neckEscape, headEscape)) {
            neck = neckEscape;
            head = headEscape;
        }
    }

    /* the ratios as they are followed are kept (xmm7 and a slot, 0x112dc7d) for the support (0x112dd85), the place
     * (0x112dfac) and the turn (0x112e2b1): the debug's ratio does not reach them */
    neckRatio.amp = param->blendBaseRatioAmp;
    neckRatio.fric = param->blendBaseRatioFric;
    neckRatio.target = neck;
    neckRatio.step(timeStep);
    float neckNow = neckRatio.value;
    headRatio.amp = param->blendBaseRatioAmp;
    headRatio.fric = param->blendBaseRatioFric;
    headRatio.target = head;
    headRatio.step(timeStep);
    float headNow = headRatio.value;
    if (unknown18->unknown6c) {
        neckRatio.reset();
        headRatio.reset();
        /* two plain zeros (0x112dd25, 0x112dd29): the head's value is read on the ways of its step alone (0x112dc74,
         * 0x112dd0a), none of them behind this test */
        neckNow = 0.0f;
        headNow = 0.0f;
    }
    if (support && (baseParamOf(*bird)->ctrlFlags & 0x20) &&
        (baseParamOf(*bird)->ctrlFlags & 0x100)) {
        support->neckRatio = neckNow;
        support->headRatio = headNow;
    }

    if (bird->unknown310[0] & 8)
        headRatio.value = neckRatio.value = bird->unknown3f0.x;

    /* the head's place: the frame kept for it, or the rig's root taken through the seven joints. Each way copies the
     * position and the rotation by value: four 64-bit words, split (0x112ddc6, 0x112de03, 0x112df21). The place is an
     * object of its own (0x112df78): the axes of its rotation are taken by its address (0x112e0c8) */
    Float4A position;
    Quaternion rotation;
    if (!(bird->unknown1c0[0] & 0x80000)) {
        const Frame016c1128 &kept = bird->trackf40.frames240[1];
        position = Float4A(kept.unknown0);
        rotation = Quaternion(kept.unknown10.xyzw);
    } else {
        const Frame016c1128 &root = bird->rig1a00.frames20[0];
        position = Float4A(root.unknown0);
        rotation = Quaternion(root.unknown10.xyzw);
        for (int i = 0; i < 7; ++i) {
            const Frame016c1128 &joint = unknown10->local(i, 0);
            Frame016c1128 next(static_cast<const Float4Data &>(position),
                               static_cast<const Float4Data &>(rotation.xyzw));
            Float4A point;
            point = static_cast<const Float4Data &>(joint.unknown0);
            FUN_0134b990(&next.unknown10.xyzw, &point);
            const float x = position.x + point.x;
            const float y = position.y + point.y;
            const float z = position.z + point.z;
            next.unknown0.x = x;
            next.unknown0.y = y;
            next.unknown0.z = z;
            FUN_00616e70(&next.unknown10.xyzw, &joint.unknown10.xyzw);
            position = Float4A(next.unknown0);
            rotation = Quaternion(next.unknown10.xyzw);
        }
    }
    const Frame016c1128 place(static_cast<const Float4Data &>(position),
                              static_cast<const Float4Data &>(rotation.xyzw));

    /* the place moved toward the one kept by the neck's ratio, the way between them made whole, then scaled, then added
     * (0x112dfee to 0x112e00e: three differences, three products, three sums); w the place's (0x112e02a) */
    const Float4 &here = place.unknown0.unaligned();
    const Float4 &kept = pointe60.unaligned();
    const Vector0077bac0 way(kept.x - here.x, kept.y - here.y, kept.z - here.z);
    const Vector0077bac0 moved(way.x * neckNow, way.y * neckNow, way.z * neckNow);
    point1400.unaligned() = Float4(moved.x + here.x, moved.y + here.y, moved.z + here.z, here.w);

    /* the rotation at +0xe70 as the place sees it: turned by the place's own, undone (0x112dfc3 to 0x112e05e) */
    const Float4A back(-place.unknown10.xyzw.x, -place.unknown10.xyzw.y, -place.unknown10.xyzw.z,
                       place.unknown10.xyzw.w);
    Float4A turn;
    FUN_013439c0(&turn, &back, &rotatione70);

    /* whether the place's rotation is near the last one; followed at once, there is no last one (0x112e070 to
     * 0x112e0ba) */
    bool near = true; /* derived name */
    if (unknown18->unknown6c) {
        turn = Float4A(VECTOR_W);
        rotation1490 = turn;
        rotation14a0 = turn;
    } else {
        near = isNear(place.unknown10.xyzw, rotation14a0);
    }

    /* the turn by half and by the head's ratio (0x112e290 to 0x112e2c3); where half of it has gone over to the other side
     * of the last half, both are made again the long way round (0x112e2c8 to 0x112e6cf) */
    Float4A half;
    FUN_013f33a0(&half, &turn, 0.5f);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, headNow);
    const AxisValue01353470 x0 = axisX(half);
    const AxisValue01353470 x1 = axisX(rotation1490);
    const AxisValue01353470 y0 = axisY(half);
    const AxisValue01353470 y1 = axisY(rotation1490);
    if (near) {
        /* both made ahead of the first test: each lane of the y axes is cut from its word where the second is tested
         * (0x112e3aa to 0x112e3e6), not behind its call (0x112e329, 0x112e330) */
        const float alongX = x0.x * x1.x + x0.y * x1.y + x0.z * x1.z;
        const float alongY = y0.x * y1.x + y0.y * y1.y + y0.z * y1.z;
        if ((alongX < 0.0f || alongY < 0.0f) && !unknown18->unknowncc) {
            Float4A axisAngle(0.0f, 0.0f, 0.0f, 0.0f);
            FUN_014312a0(turn.unaligned(), axisAngle.unaligned());
            const Float4 around(-axisAngle.x, -axisAngle.y, -axisAngle.z, 360.0f - axisAngle.w);
            setTurn(scaled, around, around.w * headNow);
            setTurn(half, around, around.w * 0.5f);
        }
    }
    Float4A aim;
    FUN_013439c0(&aim, &place.unknown10.xyzw, &scaled);
    rotation1410 = aim;
    rotation1490 = half;
    rotation14a0 = place.unknown10.xyzw;
}

/* derived names: the step of the bird's head. The step's time and its rate are kept and the instance's status begins
 * anew; the pivot set asked for is taken (the one at +0x2e8 once, else the one at +0x2e0, else the first), and the set
 * at +0x2d8, a copy of it when there is none, moves towards it by pivotSetInterp. */
// In this file for the vector constants it reads (0x5ad3520 to 0x5ad3580: 0x112c6ed, 0x112c754, 0x112c7ab, 0x112c830).
// NONMATCHING: written whole (0x112bcd0 to 0x11331b2) and not equal: round 2448F, 29,891 bytes of 29,922. Open in
// it: `this`, spilled at once in the base (0x112bceb) and held in a register here; the order of the interpolation's
// loads (0x112bfed); the way of a released object, which joins the flag's one test in the base (0x112cc2b to
// 0x112ccb3) and has a test of its own here; ctrlFlags 0x20 and 0x100, two tests about `forced` in the base (0x112d9b4
// to 0x112d9c8) and one here; the order of the two axes' sums, x and y first in the base (0x112e15e)
// and x and z here; the releases of the chain's lists, two sets in the base (0x1131726 to 0x1132479,
// 0x11330a7 to 0x1133167) and one here; the address of the root's rotation, kept over the chain's loop in the base
// (0x1131804, 0x1132b51); the swing's lanes, all read ahead of their negation in the base (0x1132a84 to 0x1132abf).
void Command016c1640::FUN_0112bcd0(float step)
{
    Object016c1640 *const gaze = owner;
    Object016cdd88 *const base = static_cast<Object016cdd88 *>(gaze->ref2c0.get());
    timeStep = step;
    rate = 1.0f / step;
    unknown18e4 = unknown18e0;
    unknown18e0 = 0;
    gaze->lastStatus = gaze->status;
    gaze->status = 0;
    if (unknown18->unknowncc)
        base->command |= 1;

    if (gaze->ref2e8.get()) {
        pivotSet = gaze->ref2e8.get();
        gaze->ref2e8.clear();
    } else {
        pivotSet = gaze->ref2e0.get() ? gaze->ref2e0.get() : gaze->ref2d0.get();
    }

    if ((base->ctrlFlags & 0x200) && pivotSet) {
        if (!gaze->ref2d8.get())
            gaze->ref2d8.set(copyOf(pivotSet));
        Object016cde08 &current = *gaze->ref2d8.get();
        const float weight = clampUnit013d43c0(base->pivotSetInterp * timeStep);
        const Object016cde08 &target = *pivotSet;

        for (int i = 0; i < 5; ++i) {
            const unsigned from = current.references28[i].size();
            const unsigned to = target.references28[i].size();
            const unsigned count = to < from ? to : from;
            for (unsigned j = 0; j < count; ++j) {
                /* a local of the loop, not a returned temporary: its slot (-0x130 to -0xe0: 0x112bfe1, 0x112c08c) is
                 * the getter's axis's as well (-0x110: 0x112f15a, 0x112f173) */
                const Object016cdd18::Param param = current.references28[i].at(j)->param.lerp(
                    target.references28[i].at(j)->param, weight);
                current.references28[i].at(j)->param = param;
            }
        }

        const unsigned from = current.pitchBorder.size();
        const unsigned to = target.pitchBorder.size();
        const unsigned count = to < from ? to : from;
        for (unsigned j = 0; j < count; ++j)
            current.pitchBorder.at(j) =
                lerp013d43c0(current.pitchBorder.at(j), target.pitchBorder.at(j), weight);

        current.limitRange = lerp013d43c0(current.limitRange, target.limitRange, weight);
        current.limitRatio = lerp013d43c0(current.limitRatio, target.limitRatio, weight);
        current.ofsPos = lerp013d43c0(current.ofsPos, target.ofsPos, weight);
        current.ofsRot = lerp013d43c0(current.ofsRot, target.ofsRot, weight);
        current.rootInterpPos = lerp013d43c0(current.rootInterpPos, target.rootInterpPos, weight);
        current.rootInterpRot = lerp013d43c0(current.rootInterpRot, target.rootInterpRot, weight);
        current.neckBoneLenMin =
            lerp013d43c0(current.neckBoneLenMin, target.neckBoneLenMin, weight);
        current.neckBoneLenMax =
            lerp013d43c0(current.neckBoneLenMax, target.neckBoneLenMax, weight);
        current.pivotSlideRadius =
            lerp013d43c0(current.pivotSlideRadius, target.pivotSlideRadius, weight);
        current.escapePivotName = target.escapePivotName;
        current.neckSupportAdjust = target.neckSupportAdjust;
        current.neckSupportEscape = target.neckSupportEscape;
        current.neckSupportPeep = target.neckSupportPeep;
        current.neckSupportDiversion = target.neckSupportDiversion;
        current.neckSupportBHNSInterp = target.neckSupportBHNSInterp;
        current.neckSupportTurnSideCheck = target.neckSupportTurnSideCheck;
        current.neckSupportForbidWalkFast = target.neckSupportForbidWalkFast;
        current.neckSupportForbidWalk = target.neckSupportForbidWalk;
        current.neckSupportTurnSpeedBiasEnable = target.neckSupportTurnSpeedBiasEnable;
        current.neckSupportTurnSpeedBias = target.neckSupportTurnSpeedBias;
        current.neckSupportExcludeRightPivot = target.neckSupportExcludeRightPivot;
        current.neckSupportExcludeLeftPivot = target.neckSupportExcludeLeftPivot;
        current.neckSupportPoseLimitAngle = target.neckSupportPoseLimitAngle;
        current.neckSupportPoseLimitAngleMove = target.neckSupportPoseLimitAngleMove;
        current.neckSupportTargetPivotInterpolationSpeed =
            target.neckSupportTargetPivotInterpolationSpeed;
        current.neckSupportEscapeHeadDown = target.neckSupportEscapeHeadDown;
        current.neckSupportEscapeHeadDownLimitUp = target.neckSupportEscapeHeadDownLimitUp;
        current.neckSupportEscapeHeadDownLimitDown = target.neckSupportEscapeHeadDownLimitDown;
        current.neckSupportNormalEscapePivotOnly = target.neckSupportNormalEscapePivotOnly;
        current.nsCeilHeightCheck = target.nsCeilHeightCheck;
        current.nsNeckSpeedMin = target.nsNeckSpeedMin;
        current.nsNeckSpeeddMax = target.nsNeckSpeeddMax;
        current.nsNeckAccelarationTime = target.nsNeckAccelarationTime;
        current.nsNeckSpeedMinMove = target.nsNeckSpeedMinMove;
        current.nsNeckSpeeddMaxMove = target.nsNeckSpeeddMaxMove;
        current.nsNeckAccelarationTimeMove = target.nsNeckAccelarationTimeMove;
        current.nsHeadSpeed = target.nsHeadSpeed;
        current.nsHeadSpeedMove = target.nsHeadSpeedMove;
        current.nsPivotCheckScale = target.nsPivotCheckScale;
        current.nsPivotCheckInterpScale = target.nsPivotCheckInterpScale;
    }

    if (base->ctrlFlags & 0x20) {
        Grid0097bb30 *const support =
            static_cast<Object016ab5d0 *>(gaze->owner.get())->held4d8.get();
        if (support) {
            if (support->aiStatus == 4) {
                const Float4A &from = support->position;
                Float4A way = normalizedOr(Float4A(point4a0.x - from.x, point4a0.y - from.y,
                                                   point4a0.z - from.z, point4a0.w),
                                           Float4A(VECTOR_W));
                const Float4A &turn = support->rotation;
                way = turnedPoint(way, Float4A(-turn.x, -turn.y, -turn.z, turn.w));
                FUN_00978520(support, &way);
            } else if (support->aiStatus == 1) {
                Float4A forward;
                FUN_01343bb0(&forward, Float4A(VECTOR_Z), rotation1550);
                FUN_00978520(support, &forward);
            } else {
                FUN_00978520(support, 0);
            }
            if (!support->baseParam)
                support->baseParam = base;

            const Name *name = 0;
            if (support->isPathWalk == 1)
                name = &support->pathWalkPivotSetName;
            else if (support->aiStatus == 0 && support->unknown5c4 > 0.0f)
                name = support->hillPitch < 0.0f ? &support->narrowUpHillPivotSetName
                                                 : &support->narrowDownHillPivotSetName;
            if (name) {
                const AtomicRef0045c470<Object016cde08> asked = Object016cde08::find(*name);
                if (asked.get())
                    gaze->ref2e8 = asked;
            }
        }
    }

    FUN_011331c0();
    placeHead();
    layNeck();

    neckToChain();

    followTarget();

    /* on both ways (0x1133167 to 0x113317d) */
    owner->unknown310[1] = owner->unknown310[0];
    base->command = 0;
}

/* derived name: a value clamped to [low, high] */
static inline float clamp0113f6f0(float value, float low, float high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: a point turned by a rotation through FUN_0134b990, from an
 * aligned copy of the point, the result read back through the pointer it
 * returns as four plain floats (`vmovups xmm0, [rax]`, 0x113f7ee) */
static inline void turnInto0113f6f0(Float4A &out, const Float4A &rotation,
                                    const Float4Data &position) /* derived name */
{
    Float4A point(position);
    const Float4Data &turned = *FUN_0134b990(&rotation, &point);
    out.set(turned.x, turned.y, turned.z, turned.w);
}

/* derived name: a direction turned about the y axis to the edge of a cone:
 * the angle (degrees) whose cosine is the negated one given, against half
 * the cone's; inside the half the direction is copied, outside it is
 * rotated by the difference (its sign by the side) through FUN_0134b990.
 * In this file for its VECTOR_W (0x5ad3520). */
void FUN_0113f6f0(Float4A *out, const Float4Data *in, int side, float cone,
                  float cosine) /* derived name */
{
    const float half = cone * 0.5f;
    const float angle = acosf(clamp0113f6f0(-cosine, -1.0f, 1.0f)) * 57.295776f;
    if (angle < half) {
        /* copied as four plain floats: unaligned on both sides (`vmovups`
         * load and store, 0x113f768) */
        out->data() = *in;
        return;
    }
    const float turn = (side ? angle - half : half - angle) * 0.017453292f;
    Float4A rotation;
    rotation = VECTOR_W.floats();
    FUN_00fdae80(rotation, 1, sinf(turn), cosf(turn));
    turnInto0113f6f0(*out, rotation, *in);
}

/* derived names: a turn of `degrees` about `axis`: the half angle's sine as
 * the cosine a quarter turn back in x, y and z, lane by lane over this
 * file's VECTOR_HALF, and its cosine in w */
static inline void setTurn(Vector4 &turn, const Vector4 &axis, float degrees) /* derived name */
{
    const Vector4 &half = VECTOR_HALF;
    const float backX = degrees * lane(half.v, 0) - 90.0f;
    const float backY = degrees * lane(half.v, 1) - 90.0f;
    const float backZ = degrees * lane(half.v, 2) - 90.0f;
    const float ax = backX * 0.017453292f;
    const float ay = backY * 0.017453292f;
    const float az = backZ * 0.017453292f;
    const float aw = degrees * 0.017453292f * lane(half.v, 3);
    const float x = lane(axis.v, 0);
    const float y = lane(axis.v, 1);
    const float z = lane(axis.v, 2);
    const float cx = cosf(ax);
    const float cy = cosf(ay);
    const float cz = cosf(az);
    const float cw = cosf(aw);
    turn.floats().set(x * cx, y * cy, z * cz, cw);
}

/* the seven directions of a fan: the unit's VECTOR_Z in the middle, then
 * 20, 40 and 60 degrees to either side about y, each turned by the fan's
 * turn through FUN_0134b990, with their sines and cosines */
inline void Fan016c1640::setDirections(Vector4 &turn)
{
    directions[3] = VECTOR_Z;
    sines[3] = 0.0f;
    cosines[3] = 1.0f;
    for (int j = 1; j <= 3; ++j) {
        /* thirds of the half angle in radians: 0x3eb2b8c3 and 0x3f32b8c3 (0x110dc9c, 0x110ddde), one unit in the last
         * place above 20 and 40 degrees turned to radians */
        const float radians = 60.0f * 0.017453292f * j / 3.0f;
        const float sine = sinf(radians);
        const float cosine = cosf(radians);
        Float4A left(-sine, 0.0f, cosine, 1.0f);
        const Float4 turnedLeft = FUN_0134b990(&turn.floats(), &left)->unaligned();
        Float4A right(sine, 0.0f, cosine, 1.0f);
        const Float4 turnedRight = FUN_0134b990(&turn.floats(), &right)->unaligned();
        directions[3 - j].set(turnedLeft.x, turnedLeft.y, turnedLeft.z, turnedLeft.w);
        sines[3 - j] = -sine;
        cosines[3 - j] = cosine;
        directions[3 + j].set(turnedRight.x, turnedRight.y, turnedRight.z, turnedRight.w);
        sines[3 + j] = sine;
        cosines[3 + j] = cosine;
    }
}

/* the first part of the member at +0x650 (inlined in FUN_0110cc00) */
inline Look016c1640::Look016c1640()
    : source0(0), unknown10(), unknown20(lanes(VECTOR_X)), unknown30(lanes(VECTOR_X)),
      unknown40(0.0f), unknown50(_mm_setzero_ps()), unknown60(0), unknown64(1), unknown68(1),
      unknown6c(1), unknown70(_mm_setzero_ps()), unknown90(_mm_setzero_ps()), unknowna0(0),
      sourceb0(0), unknownb8(0), unknownc0(), unknowne0(VECTOR_W.v), unknownf0(0), unknownf4(0),
      unknownf8(0), unknownfc(1.0f, 1.0f, 10.0f, 2.4f), unknown110()
{
}

/* the fields behind the two parts (inlined in FUN_0110cc00): each fan turned
 * 45 degrees past the one before about the unit's VECTOR_Z */
inline Sight016c1640::Sight016c1640()
    : source220(0), unknown730(_mm_setzero_ps()), unknown740(VECTOR_W), unknown750(VECTOR_W.v),
      unknown770(), unknown790(0.0f, 0.0f, 0.0f, 0.0f), unknown7a0(), unknown7b0(60.0f),
      unknown7b4(18.0f)
{
    unknown760 = 0;
    float degrees = 0.0f;
    for (int i = 0; i < 5; ++i) {
        Fan016c1640 &fan = fans[i];
        fan.setAngle(60.0f);
        Vector4 turn = VECTOR_W;
        setTurn(turn, VECTOR_Z, degrees);
        fan.turn = turn;
        fan.setDirections(turn);
        degrees += 45.0f;
    }
}

/* derived name: an element's members set again (tlg_game_object0140dc00.h),
 * each axis copied lane by lane from this file's VECTOR_X and VECTOR_W */
inline void Axes016d5cb0::reset()
{
    unknown0 = VECTOR_W;
    unknown10 = VECTOR_W;
    unknown20 = VECTOR_X;
    unknown30 = VECTOR_X;
    unknown40 = 0.0f;
}

inline void Element016d5cb0::reset()
{
    unknown140 = VECTOR_X;
    unknown150 = _mm_setzero_ps();
    unknown160 = VECTOR_X;
    unknown110 = VECTOR_W;
    unknown120 = VECTOR_W;
}

/* FUN_0141ea00: the axes set again from this file's VECTOR_W and VECTOR_X,
 * the value at +0x220 cleared, then each of the 7 elements reset */
void Object016d5cb0::FUN_0141ea00()
{
    axes1e0.reset();
    for (unsigned i = 0; i < 7; ++i)
        elements[i].reset();
}

/* slot 3: the frame at `frame` of each of the seven frame sets made the one
 * between its frames `from` and `to`, the fraction going from start to end in
 * six equal steps */
void Object016d5cb0::FUN_01431a70(int frame, int from, int to, float start, float end)
{
    const float range = end - start;
    for (int i = 0; i < 7; ++i) {
        Array01343a80<Frame016c1128> &frames = sets28.at(i).frames;
        Frame016c1128 &target = frames.at(frame);
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, frames.at(from), frames.at(to), start + range * (i / 6.0f));
        setFrame(target, between);
    }
}

/* derived names: FUN_0110cc00, the holder's constructor (made by
 * FUN_01100360): the two bases, the tuning values, the members built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (Object016c1520's constructor, func_010ef520.cpp, with this
 * class's members) */
Object016c1640::Object016c1640(const Name &name)
    : Object00c1b7f0(name), unknown194(0), unknown198(), unknown1c0(),
      tuning1e0{1.65f, -0.375f, 0.0f,  0.0f,  0.225f, 0.45f, 0.0f,  0.0f,   0.15f, 0.3f,
                0.0f,  0.0f,    0.0f,  0.33f, 0.0f,   0.0f,  0.0f,  0.225f, 0.0f,  0.0f,
                0.35f, 0.2f,    0.4f,  0.2f,  0.2f,   0.65f, 0.45f, 0.85f,  0.55f, 0.55f,
                0.85f, 0.48f,   0.85f, 0.52f, 0.52f,  2.4f,  1.25f, 1.5f,   1.25f, 1.25f},
      unknown280(0), unknown290(0.0f, 1.0f, 0.0f, 0.0f), unknown2a0(60.0f), unknown2a4(3),
      unknown2a8(0.6f), unknown2ac(1.0f), unknown2b0(1.0f), unknown2b4(), dispFlag(0), status(0),
      lastStatus(0), unknown304(7.0f), unknown308(-14.5f), unknown30c(1.0f), unknown310(),
      unknown324(), unknown330(0), unknown338(1.0f), parentRatio33c(),
      unknown350(alignedLanes(VECTOR_W)), unknown360(alignedLanes(VECTOR_W)), unknown370(0),
      points380{alignedLanes(VECTOR_W), alignedLanes(VECTOR_W), alignedLanes(VECTOR_W),
                alignedLanes(VECTOR_W), alignedLanes(VECTOR_W), alignedLanes(VECTOR_W),
                alignedLanes(VECTOR_W)},
      unknown3f0(0.0f, 10.0f, 1.0f, 1.0f), unknown400(0.0f), unknown404(0.5f), unknown408(1),
      unknown40c(0.2f), unknown410(2.5f), unknownf20(_mm_setzero_ps()), unknownf30(VECTOR_W.v)
{
    done418 = false;
    unknown41c = -1;
    unknown420 = -1;
    active424 = 0;
    unknown428 = 0;
    name414 = Name(D_15c7d72, false);
    registry = 0;
    unknown448 = 0;
    unknown450 = 0;
}

/* derived names: the object whose position and rotation at +0x20 a locator
 * of kind 1 takes; the rest is not traced */
struct Held014310d0 { /* derived name */
    u8 unknown0[0x20];
    Float4A position; /* +0x20 */
    Float4A rotation; /* +0x30 */
};

/* derived name: a unit's vector as the aligned four floats it is, copied
 * whole (lanes() in tlg_game_rotation.h, for a copy lane by lane) */
static inline const Float4A &whole(const Vector4 &v)
{
    return reinterpret_cast<const Float4A &>(v);
}

/* derived names: a position and a rotation, no turn at the origin from the
 * constructor; copied whole */
struct Pose014310d0 { /* derived name */

    Pose014310d0() : position(0.0f, 0.0f, 0.0f, 0.0f)
    {
        rotation.xyzw = whole(VECTOR_W);
    }

    Float4A position;
    Quaternion rotation;
};

/* derived names: four axes, x, y, z and w: the unit's own vectors whole from
 * the constructor (0x142ffaa), or copied lane by lane from the four given
 * (0x14300bd); copied whole, 64 bytes */
struct Axes014310d0 { /* derived name */

    Axes014310d0()
    {
        x = whole(VECTOR_X);
        y = whole(VECTOR_Y);
        z = whole(VECTOR_Z);
        w = whole(VECTOR_W);
    }

    Axes014310d0(const Vector4 &x_, const Vector4 &y_, const Vector4 &z_, const Vector4 &w_)
        : x(x_), y(y_), z(z_), w(w_)
    {
    }

    Float4A x;
    Float4A y;
    Float4A z;
    Float4A w;
};

struct Locator014310d0;

/* derived names: what a locator of kind 2 follows: the link, else the parent
 * of the skeleton's bone, from the poses when given (FUN_014310d0) */
struct Follow014310d0 { /* derived name */

    Follow014310d0() : skeleton(0), bone(-1), link(0), poses(0) {}

    Object013cd320 *skeleton; /* +0x0 */
    int bone;                 /* +0x8 */
    Locator014310d0 *link;    /* +0x10 */
    Frame016c1128 *poses;     /* +0x18 */
};

/* derived names: what a locator of kind 1 is fixed to: the held object,
 * else the skeleton's joint (FUN_014310d0); the last word is not traced. Its
 * nulls at +0x10 are cleared together ahead of the locator's kind
 * (0x1430055 in FUN_0142ff60) */
struct Attachment014310d0 { /* derived name */

    Attachment014310d0() : skeleton(0), joint(-1), held(0), unknown18(0) {}

    Object013cd320 *skeleton; /* +0x0 */
    int joint;                /* +0x8 */
    const Held014310d0 *held; /* +0x10 */
    u64 unknown18;            /* +0x18 */
};

/* derived names: a locator (FUN_01430ae0, FUN_01430f20 ask it for its
 * parent's pose, FUN_014310d0): kind 2 takes the pose of what it follows,
 * kind 1 of what it is attached to, kind 0 no turn at the origin. The rest is not traced. */
struct Locator014310d0 { /* derived name */

    /* no turn at the origin, linked to nothing (in FUN_0142ff60 twice, and
     * in FUN_011283b0 for its locators from +0x120 on): each member its own
     * default first, then both frames and both sets of axes from the unit's
     * vectors */
    Locator014310d0()
    {
        kind = 0;
        pose.position = VECTOR_W;
        localPose.position = pose.position;
        pose.rotation.xyzw = VECTOR_W;
        localPose.rotation = pose.rotation;
        localAxes = Axes014310d0(VECTOR_X, VECTOR_Y, VECTOR_Z, VECTOR_W);
        axes = localAxes;
    }

    /* +0x0, +0x10: the local position and rotation taken into the
     * parent's space (FUN_01430f20 stores them at 0x1430ffe) */
    Pose014310d0 pose;
    /* +0x20, +0x30: the position and rotation FUN_01430f20 starts from,
     * each copied whole to the link (the link read again before every
     * store, 0x143102d) */
    Pose014310d0 localPose;
    Axes014310d0 axes;      /* +0x40 */
    Axes014310d0 localAxes; /* +0x80 */
    int kind;               /* +0xc0 */
    u8 unknownc4[0x4];
    Follow014310d0 follow;         /* +0xc8 */
    Attachment014310d0 attachment; /* +0xe8 */

    /* derived name: a locator of kind 2 hands both its frames to its link,
     * or its local frame to the poses at its bone; then FUN_014303e0. The
     * tail of FUN_01430ae0 and FUN_01430f20, the same bytes (0x1430c1d,
     * 0x143100c) */
    void handDown();
};

/* derived name: the frame of a locator of kind 1: its joint's pose where it
 * has a joint and nothing is held, else the held object's, else no turn. A
 * function of its own, inlined: its frame's slot is held to the end of the
 * whole choice, so FUN_013ce660 is called and returned from (0x143114d)
 * where kind 2 leaves by the same call (0x143128b). The held object is read
 * where it is tested: with a joint and an object the first test goes to the
 * copy past the second (0x143111b to 0x143119b) */
static inline void heldFrame(const Locator014310d0 *self, Frame016c1128 &out) /* derived name */
{
    const int joint = self->attachment.joint;
    if (joint >= 0 && !self->attachment.held) {
        Object013cd320 *skeleton = self->attachment.skeleton;
        skeleton->FUN_013ce2d0(&out.unknown0, joint, skeleton->poses);
        skeleton->FUN_013ce660(&out.unknown10, joint, skeleton->poses);
    } else if (self->attachment.held) {
        out = Frame016c1128(self->attachment.held->position, self->attachment.held->rotation);
    } else {
        const Float4A unit(VECTOR_W);
        out.unknown0 = unit;
        out.unknown10.xyzw = unit;
    }
}

/* derived name: the locator's pose into out (in this file for its
 * VECTOR_W, 0x5ad3520) */
void FUN_014310d0(const Locator014310d0 *self, Frame016c1128 *out) /* derived name */
{
    switch (self->kind) {
    case 0: {
        const Float4A unit(VECTOR_W);
        out->unknown0 = unit;
        out->unknown10.xyzw = unit;
        break;
    }
    case 2:
        if (self->follow.link) {
            FUN_014310d0(self->follow.link, out);
        } else {
            Object013cd320 *skeleton = self->follow.skeleton;
            const int parent = skeleton->bone(self->follow.bone)->parentIndex;
            if (self->follow.poses) {
                *out = self->follow.poses[parent];
            } else {
                skeleton->FUN_013ce2d0(&out->unknown0, parent, skeleton->poses);
                skeleton->FUN_013ce660(&out->unknown10, parent, skeleton->poses);
            }
        }
        break;
    case 1:
        heldFrame(self, *out);
        break;
    }
}

Float4A *FUN_0135b050(const Quaternion *rotation,
                      Float4A *point);    /* derived name; leaf_0135b050.cpp */
void FUN_014303e0(Locator014310d0 *self); /* derived name; not written */

inline void Locator014310d0::handDown()
{
    if (kind == 2) {
        if (follow.link) {
            follow.link->localPose.position = localPose.position;
            follow.link->localPose.rotation = localPose.rotation;
            follow.link->pose.position = pose.position;
            follow.link->pose.rotation = pose.rotation;
        } else if (follow.poses) {
            follow.poses[follow.bone] = Frame016c1128(localPose.position, localPose.rotation.xyzw);
        }
    }
    FUN_014303e0(this);
}

/* derived names: the locator's pose taken out of its parent's space as its
 * local frame; then as FUN_01430f20 */
void FUN_01430ae0(Locator014310d0 *self) /* derived name */
{
    Frame016c1128 parent;
    FUN_014310d0(self, &parent);
    Frame016c1128 frame;
    frame.unknown0 = self->pose.position;
    frame.unknown10 = self->pose.rotation;
    fromParentSpace(frame, parent);
    self->localPose.position = frame.unknown0;
    self->localPose.rotation = frame.unknown10;
    self->handDown();
}

/* derived names: the locator's local frame taken into its parent's space
 * (the position less the parent's, turned back by the parent's rotation, the
 * rotation turned by its conjugate) as its pose; a locator of kind 2 hands
 * both frames to its link, or its local frame to the poses at its bone; then
 * FUN_014303e0 */
void FUN_01430f20(Locator014310d0 *self) /* derived name */
{
    Frame016c1128 parent;
    FUN_014310d0(self, &parent);
    const Frame016c1128 frame = toParentSpace(
        Frame016c1128(self->localPose.position, self->localPose.rotation.xyzw), parent);
    self->pose.position = frame.unknown0;
    self->pose.rotation = frame.unknown10;
    self->handDown();
}

/* derived names: a rotation as an axis and an angle: turned to the half
 * where w is not negative (against this file's VECTOR_ZERO, 0x5ad3590), the
 * angle (degrees) into w; 0 with the axis untouched for no turn, else the
 * axis made unit length (zero when it has none) and 1 (called from six
 * sites) */
int FUN_014312a0(const Float4 &rotation, Float4 &axisAngle) /* derived name */
{
    Vec4 q;
    lane(q, 0) = rotation.x;
    lane(q, 1) = rotation.y;
    lane(q, 2) = rotation.z;
    lane(q, 3) = rotation.w;
    makeWPositive(q);
    const float w = lane(q, 3);
    axisAngle.w = acosf(clamp0113f6f0(w, -1.0f, 1.0f)) * (2.0f * 180.0f / 3.14159265f);
    if (w >= 1.0f)
        return 0;
    const float x = lane(q, 0);
    const float y = lane(q, 1);
    const float z = lane(q, 2);
    const float length2 = x * x + y * y + z * z;
    const float scale = length2 < 1e-30f ? 0.0f : 1.0f / sqrtf(length2);
    axisAngle.x = lane(q, 0) * scale;
    axisAngle.y = lane(q, 1) * scale;
    axisAngle.z = lane(q, 2) * scale;
    return 1;
}

/* derived name: the element's frame moved forward along its x axis by the
 * element's reach and turned by one of its two turns, handed back and stored
 * back; the result's rotation first this file's VECTOR_W. FUN_01114f30 calls
 * it over the seven elements (0x111abea to 0x111ad45) and FUN_01435a60, with
 * the same arguments, over the seven again (0x111adad to 0x111af22), each
 * result a temporary copied whole: two functions that hand a frame back, not
 * two constructors of one signature */
// NONMATCHING: 297 bytes for 294: every instruction of the base's and one more, `mov rax, rbx`, the
// result's address handed back. The base's is local to the file of its one caller, FUN_01114f30 (seven
// calls, 0x111abea to 0x111ad45, each result a temporary copied whole; both read the one VECTOR_W at
// 0x5ad3520, 0x1435980 and 0x1114fcd), where the link drops that copy: static, with a caller, it is equal
// (77 of 77, round 2486F). With an out parameter instead it is 74 of 77 (round 2628Q): the base moves the
// frame's store at 0x143598e below a store through rbx, which only a result's pointer lets it do. It waits
// for FUN_01114f30 to be written.
JointFrame013eb0a0 FUN_01435930(Element016d5cb0 *self, int second)
{
    const JointFrame013eb0a0 frame(self->frame->position, self->frame->rotation);
    JointFrame013eb0a0 out;
    out.rotation = Float4A(VECTOR_W);
    const AxisValue01353470 axis = axisX(frame.rotation);
    const float reach = self->reach94;
    const float x = frame.position.x + reach * axis.x;
    const float y = frame.position.y + reach * axis.y;
    const float z = frame.position.z + reach * axis.z;
    const float w = frame.position.w;
    out.position.x = x;
    out.position.y = y;
    out.position.z = z;
    out.position.w = w;
    if (second)
        out.rotation = product(frame.rotation, self->unknown120);
    else
        out.rotation = product(frame.rotation, self->unknown70);
    Frame01435930 &target = *self->frame;
    target.position = out.position;
    target.rotation = out.rotation;
    return out;
}

/* derived name: the rotation that takes the x axis to a direction
 * (leaf_0140b340.cpp) */

/* derived name: FUN_01435930's move and turn, then out's rotation turned
 * further by the rotation at +0xe0 conjugated by the turn that takes the x
 * axis to that rotation's own x axis; stored back as FUN_01435930 does */
// NONMATCHING: 525 bytes for 522: the base's and `mov rax, rbx`. By value as FUN_01435930 (seven calls
// in FUN_01114f30, 0x111adad to 0x111af22), local with it to that caller's file; it waits for that
// caller to be written.
JointFrame013eb0a0 FUN_01435a60(Element016d5cb0 *self, int second)
{
    const JointFrame013eb0a0 frame(self->frame->position, self->frame->rotation);
    JointFrame013eb0a0 out;
    out.rotation = Float4A(VECTOR_W);
    const AxisValue01353470 axis = axisX(frame.rotation);
    const float reach = self->reach94;
    const float x = frame.position.x + reach * axis.x;
    const float y = frame.position.y + reach * axis.y;
    const float z = frame.position.z + reach * axis.z;
    const float w = frame.position.w;
    out.position.x = x;
    out.position.y = y;
    out.position.z = z;
    out.position.w = w;
    if (second)
        out.rotation = product(frame.rotation, self->unknown120);
    else
        out.rotation = product(frame.rotation, self->unknown70);
    Float4 aim;
    setAxis(aim, axisX(self->unknowne0));
    Float4A turn;
    FUN_0140b340(&turn, aim);
    const Float4A own = product(Float4A(-turn.x, -turn.y, -turn.z, turn.w), self->unknowne0);
    const Float4A offset = product(turn, own);
    const Float4A rotation = product(out.rotation, offset);
    out.rotation = rotation;
    Frame01435930 &target = *self->frame;
    target.position = out.position;
    target.rotation = rotation;
    return out;
}

/* derived name: the axis of a direction's smallest lane (func_0102fcb0.cpp) */
void FUN_013f3530(Float4 &out, const Float4 &direction); /* derived name */

/* derived names: a locator set from the skeleton's bone and its parent bone:
 * each frame taken from the poses given or else from the skeleton's poses,
 * the bone's frame kept as the locator's local frame and, taken into the
 * parent bone's space, as its pose (FUN_011331c0 calls it four times) */
void FUN_0113e6e0(Locator014310d0 *locator, Object013cd320 *skeleton, int bone,
                  const Frame016c1128 *poses) /* derived name */
{
    const int parentBone = skeleton->bone(bone)->parentIndex; /* derived name */
    Frame016c1128 parent;
    if (poses) {
        parent = poses[parentBone];
    } else {
        skeleton->FUN_013ce2d0(&parent.unknown0, parentBone, skeleton->poses);
        skeleton->FUN_013ce660(&parent.unknown10, parentBone, skeleton->poses);
    }
    Frame016c1128 frame;
    if (poses) {
        frame = poses[bone];
    } else {
        skeleton->FUN_013ce2d0(&frame.unknown0, bone, skeleton->poses);
        skeleton->FUN_013ce660(&frame.unknown10, bone, skeleton->poses);
    }
    locator->localPose.position = frame.unknown0;
    locator->localPose.rotation = frame.unknown10;
    const Frame016c1128 pose = toParentSpace(frame, parent);
    locator->pose.position = pose.unknown0;
    locator->pose.rotation = pose.unknown10;
}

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
void FUN_0113e970(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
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

/* slot 6: the current entry's second frame turned from the direction to
 * its third frame toward the direction to the target's position, then its
 * third frame the target and its fourth the next (FUN_014622f0's body,
 * func_011af640.cpp) */
void Object016d5dc0::FUN_01434330(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry0113d440 &entry = entries.at(unknowne8);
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

/* derived names: FUN_0140c010's shape (func_010c30a0.cpp) with this file's
 * VECTOR_Z as the axis (`lea rsi` of the copy 0x5ad3530 at 0x143604e): the
 * vector FUN_00f541c0 makes of the value's three lanes (read at 0x1436040..
 * 0x1436049), assigned to the result with one aligned move, the result
 * returned. FUN_01435fd0 reads through the returned reference.
 * kept out of line (NOINLINE, D106): the base calls it at its one site
 * (k106.tsv, round 1864S), 94 bytes: under the link's threshold, so this
 * build would inline it at the written call */
NOINLINE const Float4Data &FUN_01436020(Float4A &result, const Float4 &value) /* derived name */
{
    result = FUN_00f541c0(VECTOR_Z.data(), value.x, value.y, value.z);
    return result;
}

/* derived names: a direction (a unit vector) kept within a cone about the x
 * axis: as it is while its angle from the axis, in degrees, is under the
 * limit; else the x axis turned toward it by the limit, less as the angle
 * goes from `inner` to `outer` (nothing left there), about the x axis's
 * cross product with it (VECTOR_X where the two are in line). The turn is
 * built over VECTOR_W as FUN_00f54500 (func_00f509e0.cpp) builds its own,
 * each half angle's sine the cosine a quarter turn back over VECTOR_HALF.
 * The untouched direction is copied lane by lane, x kept from the first
 * read (0x14360f9 to 0x143610f): four plain floats. FUN_014270b0
 * (0x1427443) and FUN_01428de0 (0x14295f2) call it; nothing is left in rax
 * for them. */
void FUN_01436080(Float4A *out, const Float4Data &direction, float limit, float inner,
                  float outer) /* derived name */
{
    const float angle = acosf(clamp0113f6f0(direction.x, -1.0f, 1.0f)) * 57.295776f;
    if (angle < limit) {
        *out = direction;
        return;
    }
    Float4 axis(0.0f, -direction.z, direction.y, 0.0f);
    const float square = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (square < 1e-10f) {
        axis = unitX();
    } else {
        const float scale = 1.0f / sqrtf(square);
        axis = Float4(axis.x * scale, axis.y * scale, axis.z * scale, 0.0f);
    }
    const float past = (clamp0113f6f0(angle, inner, outer) - inner) / (outer - inner);
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    const float degrees = limit * (1.0f - past);
    const Vector4 &half = VECTOR_HALF;
    const float backX = degrees * lane(half.v, 0) - 90.0f;
    const float backY = degrees * lane(half.v, 1) - 90.0f;
    const float backZ = degrees * lane(half.v, 2) - 90.0f;
    const float hx = backX * 0.017453292f;
    const float hy = backY * 0.017453292f;
    const float hz = backZ * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    turn.set(axis.x * sx, axis.y * sy, axis.z * sz, cw);
    const AxisValue01353470 turned = axisX(turn);
    out->set(turned.x, turned.y, turned.z, turned.w);
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0113f050(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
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

/* slot 5, FUN_014328f0: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5d70::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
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

/* slot 7, FUN_01434520: FUN_013ff4e0's body (func_0108cf60.cpp) */
void Object016d5dc0::slot7(const Frame016c1128 &target)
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
    FUN_014341e0(entries.at(unknowne8).frames, 2, goal);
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
    FUN_014341e0(entries.at(unknowne8).frames, 1, entries.at(unknowne8).frames[2].unknown0);
    setFrame(entries.at(unknowne8).frames[3], target);
}

/* slot 9, FUN_01434f50: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5dc0::slot9(float t, const Frame016c1128 &from, const Frame016c1128 &to,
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

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_01400700's twin over this file's entry and VECTOR_Z: the current
 * entry's frames given to the keys (func_0108cf60.cpp) */
void Object016d5dc0::FUN_0142fc20()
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
void Object016d5d70::FUN_0142e6c0()
{
    Element0141d000 &record = recordsc8.at(unknowne8);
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

/* derived names: what a locator is held in at +0x10 (the first of the
 * objects FUN_011283b0, FUN_011290c0 and FUN_01129620 build, each from this
 * constructor, and the one at +0x1170 of FUN_01129d60's); the 0x10 bytes
 * before it are not set here */
struct Place0142ff60 { /* derived name */
    Place0142ff60();

    u8 unknown0[0x10];
    Locator014310d0 locator; /* +0x10 */
};

/* FUN_0142ff60: the locator made, then made anew (0x14301a7 on) */
Place0142ff60::Place0142ff60()
{
    locator = Locator014310d0();
}

/* derived names: FUN_01459630's body (func_011af640.cpp) over this file's
 * class and record */
void Object016d5d70::FUN_0141d950(int side)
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
    FUN_0113f050(&aimed0, &to0, &up0, x0, y0, z0, axis0.x, axis0.y, axis0.z);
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
    FUN_0113f050(&aimed1, &to1, &up1, x1, y1, z1, axis1.x, axis1.y, axis1.z);
    _mm_store_ps(rotation1, _mm_load_ps(aimed1.v));
    Float4A &turned = recordsc8.at(unknowne4).frame20.unknown10.xyzw;
    const Float4A aim(turned);
    turned.set(aim.w, aim.z, -aim.y, -aim.x);
    recordsc8.at(unknowne4).frame40 = frames40.at(4);
    Element0141d000 &entry = recordsc8.at(unknowne4);
    entry.lengths[0] = distance(entry.frame20.unknown0, entry.frame0.unknown0);
    entry.lengths[1] = distance(entry.frame40.unknown0, entry.frame20.unknown0);
}

/* derived names: FUN_01459de0's body (func_011af640.cpp) over this file's
 * class and frame entry */
void Object016d5dc0::FUN_0141e100(int side)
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
    FUN_0113f050(&aimed, &to, &up, x, y, z, axis.x, axis.y, axis.z);
    _mm_store_ps(rotation, _mm_load_ps(aimed.v));
    entries.at(unknowne4).frames[2] = frames40.at(3);
    entries.at(unknowne4).frames[3] = frames40.at(4);
    FrameEntry0113d440 &record = entries.at(unknowne4);
    unknown10c[0] = distance(record.frames[1].unknown0, record.frames[3].unknown0);
    record.unknown80 = distance(record.frames[2].unknown0, record.frames[1].unknown0);
}

inline void Object016d5ce0::takePoses(int frame)
{
    for (unsigned i = 0; i < count; ++i)
        takePose(sets28.at(i).frames.at(frame), *model, values10.at(i));
}

inline void Object016d5ce0::copyFrames(int to, int from)
{
    for (unsigned i = 0; i < count; ++i)
        setFrame(sets28.at(i).frames.at(to), sets28.at(i).frames.at(from));
}

inline void Object016d5ce0::drawBack(int to, int from, float weight)
{
    for (unsigned i = 0; i < count; ++i) {
        Frame016c1128 &frame = sets28.at(i).frames.at(to);
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, sets28.at(i).frames.at(from), frame, weight);
        setFrame(frame, between);
    }
}

/* as FUN_01408960 (func_010c30a0.cpp) gives its frames to its own model: the rotation made a unit, the position with w 1 */
inline void Object016d5ce0::givePoses(int frame)
{
    for (unsigned i = 0; i < count; ++i) {
        FadeModel013d4610 *const skeleton = model;
        const Frame016c1128 &given = sets28.at(i).frames.at(frame);
        const int index = bone(i);
        const Float4A rotation = given.unknown10.xyzw;
        skeleton->poses[index].transform.rotation.xyzw = normalizedRotation(rotation);
        Float4A position;
        position = given.unknown0;
        Float4A &target = skeleton->poses[index].transform.position;
        target = position;
        target.w = 1.0f;
    }
}

/* defined in leaf_0141ec90.cpp and leaf_0141ee00.cpp */
struct Object0141ec90;
struct Object0141ee00;
void FUN_0141ec90(Object0141ec90 *self);
void FUN_0141ee00(Object0141ee00 *self);

/* defined in leaf_0113e920.cpp; the second not written */
void FUN_0113e920(Float4 &out, const Float4 &v, float nx, float ny, float nz); /* derived name */
void FUN_0141f490(Gaze016c1640 *self);                                         /* derived name */

/* defined in leaf_0141f2a0.cpp and leaf_0113e080.cpp */
struct JointChain;
void FUN_0141f2a0(JointChain *self);
void FUN_0113e080(Float4A *point, const Float4A *a, const Float4A *b);

/* derived name: a track's keys drawn in a colour: nothing in this build, where its call still makes the
 * palette for its argument, its table filled with no reader behind (0x1116491, 0x1116656, 0x1116800,
 * 0x11169bb). INFERRED: the entry asked for, which the bytes do not show */
static inline void drawKeys(const Object016d5ce0 &, const Float4A &) {}

/* defined in leaf_0113f570.cpp */
void FUN_0113f570(Array05943280<float> *values, const Array05943280<float> *targets, float speed,
                  float step); /* derived name */

/* derived name: a point turned by a rotation, both copied: the rotation whole as the aligned vector (0x1118067),
 * the point whole as the engine's four-byte aligned one (0x1118089); what comes back is made the aligned vector of the
 * engine's one (0x11180a0, 0x11180a4) */
static inline Float4A turnedBy(const Float4A &rotation, const Float4 &point)
{
    Float4A by;
    by = rotation;
    Float4A turned;
    turned.unaligned() = point;
    return Float4A(FUN_0134b990(&by, &turned)->unaligned());
}

/* derived name: a point in a frame's own space, the frame a copy (0x1118205 to 0x111828b, 0x11182d4 to 0x11183e0) */
static inline Float4A pointWithin(const Frame016c1128 frame, const Float4A &point)
{
    Float4A local(point.x - frame.unknown0.x, point.y - frame.unknown0.y,
                  point.z - frame.unknown0.z, point.w);
    FUN_0135b050(&frame.unknown10, &local);
    return local;
}

inline void Object016d5d70::poseUnder(const Frame016c1128 &under)
{
    frame60 = under;
    unknowne8 = 1;
    for (unsigned i = 0; i < count; ++i)
        values80.at(i) = length(sets28.at(i).frames.at(0).unknown0);
    FUN_013e7a70(&frame60, 0);
    FUN_0141ef70();
    drawKeys(*this, debugColor(0));
}

inline void Object016d5d70::poseBetween(const Frame016c1128 &under, const Frame016c1128 &end)
{
    frame60 = under;
    framea0 = end;
    unknowne8 = 2;
    for (unsigned i = 0; i < count; ++i)
        values80.at(i) = length(sets28.at(i).frames.at(0).unknown0);
    FUN_013e7a70(&frame60, 0);
    FUN_0141ef70();
    drawKeys(*this, debugColor(0));
}

inline void Object016d5d70::reachEnd()
{
    FUN_0113d700(framea0);
    FUN_0142e6c0();
    Object016d5ce0::toLocal(1);
    drawKeys(*this, debugColor(0));
    drawKeys(*this, debugColor(0));
}

inline void Object016d5dc0::poseBetween(const Frame016c1128 &under, const Frame016c1128 &end)
{
    frame60 = under;
    framea0 = end;
    unknowne8 = 2;
    for (unsigned i = 0; i < count; ++i)
        values80.at(i) = length(sets28.at(i).frames.at(0).unknown0);
    FUN_013e7a70(&frame60, 0);
    FUN_0141f2a0(reinterpret_cast<JointChain *>(this));
    drawKeys(*this, debugColor(0));
}

inline void Object016d5dc0::reachEnd()
{
    FUN_0142ed50(framea0);
    FUN_0142fc20();
    Object016d5ce0::toLocal(1);
    drawKeys(*this, debugColor(0));
    drawKeys(*this, debugColor(0));
}

inline void Object016d5dc0::poseUnder(const Frame016c1128 &under)
{
    frame60 = under;
    unknowne8 = 1;
    for (unsigned i = 0; i < count; ++i)
        values80.at(i) = length(sets28.at(i).frames.at(0).unknown0);
    FUN_013e7a70(&frame60, 0);
    FUN_0141f2a0(reinterpret_cast<JointChain *>(this));
    drawKeys(*this, debugColor(0));
}

/* derived name: what the states of an instance's parameters are to the shares of its gaze. INFERRED as a function: the
 * six from 4 on are read from a table whose entries for 5, 6 and 7 differ from the other three (0x1118d10 to 0x1118d2f);
 * what it hands back for them is not in the bytes */
static inline int gazeKindOf(int state)
{
    switch (state) {
    case 4:
    case 8:
    case 9:
        return 1;
    case 5:
    case 6:
    case 7:
        return 2;
    default:
        return 0;
    }
}

/* derived name: whether a vector has no length: three sites, one after another (0x111919b, 0x11191b9, 0x11191ee) */
static inline bool vanishes(const Float4A &v)
{
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}

/* derived name: the head's rotation walked to the one asked for: its x axis and its y axis each by FUN_0113e290 (0x111996a,
 * 0x111999a), and the rotation that looks along the first with the second above (0x11199d6), VECTOR_W where there is none
 * (0x1119ab2). INFERRED as a function of its own from its four vectors' slots, taken again behind it (0x111abcd, 0x111ad5b,
 * 0x111a6cf). */
inline void Command016c1640::drawRotationToAsked(const Float4A &asked)
{
    Vector4Loop front;
    Vector4Loop up;
    Vector4Loop askedFront;
    Vector4Loop askedUp;
    front.floats() = static_cast<const Float4Data &>(axisX(rotation1450.floats()));
    up.floats() = static_cast<const Float4Data &>(axisY(rotation1450.floats()));
    askedFront.floats() = static_cast<const Float4Data &>(axisX(asked));
    askedUp.floats() = static_cast<const Float4Data &>(axisY(asked));
    FUN_0113e290(&front.floats(), askedFront.floats(), 8.5f, unknown18->unknown10->step14);
    FUN_0113e290(&up.floats(), askedUp.floats(), 8.5f, unknown18->unknown10->step14);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up.floats(), 0.0f, 0.0f, 0.0f, front.v[0], front.v[1], front.v[2],
                     1)) {
        matrix.getRotation(rotation1450);
    } else {
        const Float4A w(VECTOR_W);
        rotation1450.set(w.x, w.y, w.z, w.w);
    }
}

/* derived name: the neck's seven frames from its root (0x111a1a0 to 0x111a447): each at its segment's reach along the x axis
 * of the one before it, turned by the segment's two rotations. INFERRED as a function of its own: it reads the neck alone.
 * Then the seven laid back from the last, which is the frame asked for: each as it stands to the one behind it (0x111a531 to
 * 0x111a97a); and each segment's rotation at +0x120 the one that takes it there from the one before (0x111a980 to 0x111aaf2). */
inline void Command016c1640::layNeckToAsked(Object016d5cb0 &neck, const Frame016c1128 &asked)
{
    Array01343a80<Frame016c1128> frames;
    frames.resize(7);
    Frame016c1128 above(neck.root());
    for (int i = 0; i < 7; ++i) {
        JointFrame013eb0a0 placed;
        placed.rotation = Float4A(VECTOR_W);
        const AxisValue01353470 axis = axisX(above.unknown10.xyzw);
        const float reach = neck.elements[i].reach94;
        const float x = above.unknown0.x + reach * axis.x;
        const float y = above.unknown0.y + reach * axis.y;
        const float z = above.unknown0.z + reach * axis.z;
        const float w = above.unknown0.w;
        placed.position.x = x;
        placed.position.y = y;
        placed.position.z = z;
        placed.position.w = w;
        placed.rotation = product(above.unknown10.xyzw, neck.elements[i].unknowna0);
        placed.rotation = product(placed.rotation, neck.elements[i].unknownb0);
        above = Frame016c1128(placed.position, placed.rotation);
        frames[i] = Frame016c1128(placed.position, placed.rotation);
    }

    /* drawn for the debugger: nothing in this build but the colours made (0x111a44d to 0x111a52c); which of them is not in
     * the bytes */
    const Object016c1640 &drawn = *neck.source198->owner;
    if (drawn.unknown194 == 1 && (drawn.unknown1c0[3] & 0x40))
        drawKeys(neck, debugColor(0));

    Array01343a80<Frame016c1128> goals;
    goals.resize(7);
    goals[6] = asked;
    Frame016c1128 behind(frames[6]);
    Frame016c1128 behindGoal(static_cast<const Float4Data &>(asked.unknown0),
                             static_cast<const Float4Data &>(asked.unknown10.xyzw));
    for (int i = 5; i >= 0; --i) {
        Frame016c1128 goal = toParentSpace(frames[i], behind);
        fromParentSpace(goal, behindGoal);
        behind = frames[i];
        behindGoal = Frame016c1128(static_cast<const Float4Data &>(goal.unknown0),
                                   static_cast<const Float4Data &>(goal.unknown10.xyzw));
        goals[i] = goal;
    }

    above = neck.root();
    for (int i = 0; i < 7; ++i) {
        const Frame016c1128 local = toParentSpace(goals[i], above);
        neck.elements[i].unknown120 = local.unknown10.xyzw;
        above = goals[i];
    }
}

/* derived name: the head's frame drawn to the one the parameters ask for, taken at once where the followed object says so
 * (0x111979e to 0x11197d6); nothing under the flag 0x20 (0x111960e). The frame drawn so is placed by the followed object's
 * (0x1119ae7 to 0x1119bf6), and the neck's segments are its pose 6 (0x1119e0e to 0x111a16a). The segments are placed from the root twice, by
 * FUN_01435930 (0x111abea to 0x111ad78) and by FUN_01435a60 (0x111adad to 0x111af44). What parts the two is
 * blended in along the neck (0x111b3fe to 0x111b9a0) and added to its next pose (0x111c1d0 to 0x111c41b), whose frames are then
 * turned along it and handed to the chain as its pose 7 (0x111c421 to 0x111ce41), as followTarget() does with pose 8. */
inline void Command016c1640::drawToAsked()
{
    Object016c1640 *const self = owner;
    if (!(self->unknown1c0[0] & 0x20)) {
        Frame016c1128 asked(self->unknown460->frame20a0);
        normalizeRotation(asked.unknown10.xyzw);
        if (unknown18->unknown6c) {
            point1440 = asked.unknown0;
            rotation1450 = asked.unknown10.xyzw;
        }
        Vector4Loop place(asked.unknown0.vector());
        FUN_0113e290(&point1440.floats(), place.floats(), 8.5f, unknown18->unknown10->step14);
        drawRotationToAsked(asked.unknown10.xyzw);
        asked.unknown0 = point1440.floats();
        asked.unknown10.xyzw = rotation1450.floats();
        const Frame016c1128 under(unknown18->position20,
                                  static_cast<const Float4Data &>(unknown18->rotation30));
        fromParentSpace(asked, under);

        /* three lists, empty ahead of both blocks (0x1119bfc to 0x1119c66); the third made seven long behind the bend
         * (0x111b73f) */
        Array01343a80<Frame016c1128> turned;
        Array01343a80<Frame016c1128> placed;
        Array01343a80<Frame016c1128>
            offsets; /* derived name: from each of placed to that of turned */
        turned.resize(7);
        placed.resize(7);
        Object016d5cb0 &neck = *unknown10;
        segmentsOf(neck, 6, neck.elements);
        const int toAsked = !(neck.source198->owner->unknown1c0[0] & 0x100); /* derived name */
        if (toAsked)
            layNeckToAsked(neck, asked);
        neck.frame1c0 = neck.root();
        for (int i = 0; i < 7; ++i) {
            const JointFrame013eb0a0 frame = FUN_01435930(&neck.elements[i], toAsked);
            /* each half moved as one vector (0x111abef to 0x111ac0c) */
            _mm_store_ps(&placed[i].unknown0.x, frame.position.vector());
            _mm_store_ps(&placed[i].unknown10.xyzw.x, frame.rotation.vector());
        }
        neck.frame1c0 = neck.root();
        for (int i = 0; i < 7; ++i) {
            const JointFrame013eb0a0 frame = FUN_01435a60(&neck.elements[i], toAsked);
            _mm_store_ps(&turned[i].unknown0.x, frame.position.vector());
            _mm_store_ps(&turned[i].unknown10.xyzw.x, frame.rotation.vector());
        }

        {
            /* the neck's pose 6 placed again (0x111af4c to 0x111b5ec); both lists released behind the offsets (0x111b9a6 to
             * 0x111ba2a), ahead of the next part */
            Array01343a80<Frame016c1128> next;
            Array01343a80<Element016d5cb0> nextSegments;
            next.resize(7);
            nextSegments.resize(7);
            segmentsOf(*unknown10, 6, nextSegments);
            Frame016c1128 above(unknown10->root());
            for (int i = 0; i < 7; ++i) {
                Frame016c1128 frame = frameOf(nextSegments[i]);
                const Frame016c1128 under(above); /* copied for each (0x111b489 to 0x111b4be) */
                fromParentSpace(frame, under);
                next[i] = frame;
                above = Frame016c1128(static_cast<const Float4Data &>(frame.unknown0),
                                      static_cast<const Float4Data &>(frame.unknown10.xyzw));
            }

            /* derived name: from the last of placed's x axis to the pose's (0x111b602 to 0x111b716) */
            Float4A bend;
            _mm_store_ps(&bend.x, VECTOR_W.v);
            const Frame016c1128 last(placed[6]);
            const Frame016c1128 pose(above);
            const AxisValue01353470 lastAxis = axisX(last.unknown10.xyzw);
            const AxisValue01353470 poseAxis = axisX(pose.unknown10.xyzw);
            FUN_013d0100(bend, &lastAxis, poseAxis.unaligned());

            /* the rotation first (0x111b874), then the way (0x111b88b); an offset with a length is bent, none at the first
             * and wholly at the last (0x111b913 to 0x111b98c), as FUN_0112bcd0's are */
            offsets.resize(7);
            for (int i = 0; i < 7; ++i) {
                offsets[i].unknown10.xyzw =
                    *FUN_013cf1d0(&turned[i].unknown10.xyzw, conjugate(placed[i].unknown10.xyzw));
                offsets[i].unknown0 =
                    Float4A(turned[i].unknown0.x - placed[i].unknown0.x,
                            turned[i].unknown0.y - placed[i].unknown0.y,
                            turned[i].unknown0.z - placed[i].unknown0.z, turned[i].unknown0.w);
                Float4A &offset = offsets[i].unknown0;
                if (sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z) >
                    1e-10f) {
                    const float share = i / 6.0f;
                    offset = weighted(offset, turnedPoint(offset, bend), share);
                }
            }
        }

        /* pose 6 kept as pose 7 (0x111ba2f to 0x111ba87), and its segments (0x111bad2 to 0x111be0c) */
        unknown10->copyFrames(7, 6);
        Array01343a80<Element016d5cb0> movedSegments;
        movedSegments.resize(7);
        segmentsOf(*unknown10, 7, movedSegments);

        /* the pose as it stands (0x111be59) and as it is moved (0x111bf3e): both written alone */
        Array01343a80<Frame016c1128> standing;
        standing.resize(7);
        Array01343a80<Frame016c1128> result;
        result.resize(7);

        /* each placed under the one before it, kept as it stands, then moved by its offset (0x111c1d0 to 0x111c41b) */
        Frame016c1128 above(unknown10->root());
        Frame016c1128 aboveMoved(static_cast<const Float4Data &>(above.unknown0),
                                 static_cast<const Float4Data &>(above.unknown10.xyzw));
        Frame016c1128 moved[7]; /* derived name */
        for (int i = 0; i < 7; ++i) {
            Frame016c1128 frame = frameOf(movedSegments[i]);
            fromParentSpace(frame, aboveMoved);
            aboveMoved = Frame016c1128(static_cast<const Float4Data &>(frame.unknown0),
                                       static_cast<const Float4Data &>(frame.unknown10.xyzw));
            moved[i] = aboveMoved;
            standing[i] = moved[i];
            moved[i].unknown0.unaligned() += offsets[i].unknown0.unaligned();
        }

        /* each frame's x axis laid along its way to the next (0x111c440 to 0x111c5a3), the axis itself where there is no way
         * (0x111c53c to 0x111c557); the last one's turned by the x axis of its offset's rotation (0x111c5a9 to 0x111c63e) */
        for (int i = 0; i < 6; ++i) {
            const Float4A axis = axisX(moved[i].unknown10.xyzw);
            Float4A way = directionTo(moved[i].unknown0, moved[i + 1].unknown0);
            if (vanishes(way))
                way = axis;
            Float4A turn;
            FUN_01401f60(&turn, &axis, way.unaligned());
            moved[i].unknown10.xyzw = product(turn, moved[i].unknown10.xyzw);
        }
        const Float4A lastAxis = axisX(offsets[6].unknown10.xyzw);
        const Quaternion lastTurn = turnTo(lastAxis.unaligned());
        moved[6].unknown10 = product(moved[6].unknown10, lastTurn);

        /* kept as the command moves them (0x111c660), or each at its segment's reach along the one before it (0x111c7b0 to
         * 0x111c8a7) */
        if (!(self->unknown1c0[0] & 0x2000)) {
            FUN_0113d0f0(moved);
            for (int i = 0; i < 7; ++i)
                result[i] = moved[i];
        } else {
            for (int i = 0; i < 6; ++i) {
                const AxisValue01353470 axis = axisX(moved[i].unknown10.xyzw);
                const float reach = movedSegments[i + 1].reach94;
                moved[i + 1].unknown0 = Float4A(
                    moved[i].unknown0.x + reach * axis.x, moved[i].unknown0.y + reach * axis.y,
                    moved[i].unknown0.z + reach * axis.z, moved[i].unknown0.w);
                result[i + 1] = moved[i + 1];
            }
            result[0] = moved[0];
        }

        /* drawn for the debugger: nothing in this build but the colours made (0x111c8ab to 0x111cb2a); which of them is not in
         * the bytes */
        if (unknown18->owner->unknown194 == 1 && (unknown18->owner->unknown1c0[5] & 0x100)) {
            drawKeys(*unknown10, debugColor(0));
            drawKeys(*unknown10, debugColor(0));
        }
        if (unknown18->owner->unknown194 == 1 && (unknown18->owner->unknown1c0[3] & 0x40))
            drawKeys(*unknown10, debugColor(0));

        /* what an offset's rotation turns beyond its x axis goes into each frame (0x111cb2f to 0x111cc44) */
        for (int i = 0; i < 7; ++i) {
            const Float4A axis = axisX(offsets[i].unknown10.xyzw);
            const Quaternion &turn = turnTo(axis.unaligned());
            const Float4A twist = product(conjugate(turn.xyzw), offsets[i].unknown10.xyzw);
            moved[i].unknown10.xyzw = product(moved[i].unknown10.xyzw, twist);
        }

        /* the frames handed to the chain as its pose 7, each in the space of the one before it (0x111cc4a to 0x111ce41) */
        for (int i = 0; i < 7; ++i) {
            const Frame016c1128 local = toParentSpace(moved[i], above);
            storeAsSegment(JointFrame013eb0a0(local.unknown0, local.unknown10.xyzw),
                           movedSegments[i]);
            above = moved[i];
        }
        unknown10->FUN_01431450(7, movedSegments);
    }
}

/* derived names: a magnitude, and whether two numbers are one within 1e-5 of the larger, or 1e-5 itself. INFERRED as functions from two
 * sites, one after the other (0x111d2c2 to 0x111d2e2, 0x111d2c6 to 0x111d2e8), each held against 0, whose own magnitude is the -0.0 of
 * 0x111d2b2: the magnitude is written out, not fabsf(), as in main's leaf_0113fa30.cpp */
static inline float absolute(float x)
{
    return x > 0.0f ? x : -x;
}

static inline bool isNear(float a, float b)
{
    return absolute(a - b) < std::max(std::max(absolute(b), absolute(a)) * 1e-5f, 1e-5f);
}

/* derived name: the keys' pose 1 taken from their pose 6 (0x111d0d9 to 0x111d131) and, but for two of the instance's flags, moved toward
 * their pose 7 (0x111d133 to 0x111d1f0); then toward their pose 0 by what the neck's and the head's ratios leave (0x111d209 to
 * 0x111d4f2); the frames made from it (0x111d4f9 to 0x111d52d), and what the instance keeps (0x111d679 to 0x111d6b9). INFERRED as a
 * function of the command's: it reads its members alone, the instance again (0x111d0e0) though the caller holds it. */
inline void Command016c1640::poseToAsked()
{
    Object016c1640 *const self = owner;
    unknown10->copyFrames(1, 6);
    if (!(self->unknown1c0[0] & 0x20)) {
        const float drawn = unknown18->unknownfc; /* derived name */
        if (!(self->unknown1c0[0] & 0x80) && drawn > 1e-10f) {
            Object016d5cb0 *const chain = unknown10;
            for (unsigned i = 0; i < chain->keyCount(); ++i) {
                Frame016c1128 &frame = chain->frame(i, 1);
                JointFrame013eb0a0 between;
                FUN_00f861d0(between, frame, chain->frame(i, 7), drawn);
                setFrame(frame, between);
            }
        }
    }
    if (!(self->unknown1c0[0] & 0x200)) {
        /* the two ratios: the debugger's in place of both (0x111d25e to 0x111d270), the parameters' once the parent's time is out
         * (0x111d246 to 0x111d25a) */
        const Object0112cbb2 &asked = *self->unknown460;
        const float &askedHead = parentTime > 0.0f ? headRatio.value : asked.unknown1dc8;
        const float &askedNeck = parentTime > 0.0f ? neckRatio.value : asked.unknown1d90;
        const int held = unknown18->unknown6c; /* derived name (0x111d274) */
        const float neck = self->unknown310[0] & 0x20 ? self->unknown3f0.z : askedNeck;
        const float head = self->unknown310[0] & 0x20 ? self->unknown3f0.w : askedHead;

        /* whole where neither turns the bird, nothing from a tenth of either on (0x111d274 to 0x111d330) */
        float share = 0.0f; /* derived name */
        if (!held && !(neck > 0.1f) && !(head > 0.1f)) {
            /* each asked once, ahead of the first branch (0x111d2c2 to 0x111d2de) */
            const bool noNeck = isNear(neck, 0.0f); /* derived name */
            const bool noHead = isNear(head, 0.0f); /* derived name */
            if (noNeck && noHead)
                share = 1.0f;
            else if (noHead)
                share = 1.0f - neck * 10.0f;
            else if (noNeck)
                share = 1.0f - head * 10.0f;
            else
                share = 1.0f - (neck * 10.0f) * (head * 10.0f);
        }
        askedShare.target = share;
        askedShare.step(unknown18->unknown10->step14);
        askedShare.value = clampTo(askedShare.value, 0.0f, 1.0f);
        const float weight = askedShare.value;
        Object016d5cb0 *const chain = unknown10;
        for (unsigned i = 0; i < chain->keyCount(); ++i) {
            Frame016c1128 &frame = chain->frame(i, 1);
            JointFrame013eb0a0 between;
            FUN_00f861d0(between, frame, chain->frame(i, 0), weight);
            setFrame(frame, between);
        }
        self->unknown400 = askedShare.value;
    }

    /* the neck's frames from its pose 1, the last of them kept (0x111d4f9 to 0x111d52d); its object is read again for the
     * drawing (0x111d535) */
    Object016d5cb0 &posed = *unknown10; /* derived name */
    posed.FUN_013e7a70(&posed.frame60, 1);
    posed.frames240[3] = posed.frames40.at(6);
    const Float4A &colour = debugColor(4);
    unknown10->FUN_001af750(
        Float4A(colour.x, colour.y, colour.z, 1.0f),
        unknown18->owner->unknown194 == 1 && (unknown18->owner->unknown1c0[5] & 2), 0.15f);
    self->unknown324[0] = neckRatio.value;
    self->unknown324[1] = headRatio.value;
    frame1460 = unknown10->frames40.at(6);
}

/* derived names: where the line from a point to another meets the plane given by a point of it and its normal, `from`'s w with
 * it; nothing is done for two points in one place or for a line along the plane. Local to this file: both its callers are
 * here, the plane and the second point by reference: the link passes their lanes in registers, as FUN_0113e1a0's. Never
 * inlined (D106): both its references in the base are calls (0x111e75f, 0x111fd66), no copy of the body in line in the
 * base; without the mark both are taken in line. */
// NONMATCHING: 267 of 267 bytes, 56 of 56 instructions in the base's order; the registers differ (25 bytes) but for from's x and y.
static NOINLINE void FUN_01142390(Float4A *met, const Float4A *from, const Float4A &origin,
                                  const Float4A &normal, const Float4A &to) /* derived name */
{
    const float wayX = to.x - from->x;
    const float wayY = to.y - from->y;
    const float wayZ = to.z - from->z;
    const float lengthSquared = wayX * wayX + wayY * wayY + wayZ * wayZ;
    if (lengthSquared < 1e-30f)
        return;
    const float scale = 1.0f / sqrtf(lengthSquared);
    const float y = scale * wayY; /* 0x11423f9, ahead of x's 0x11423fe */
    const float x = scale * wayX;
    const float z = scale * wayZ;
    const float slope = x * normal.x + y * normal.y + z * normal.z;
    if (fabsf(slope) > 1e-10f) {
        const float d = -(from->x * normal.x + from->y * normal.y + from->z * normal.z);
        const float height = origin.y * normal.y + origin.x * normal.x + origin.z * normal.z;
        const float along = (height + d) / slope;
        const float stepX = along * x;
        const float stepY = along * y;
        const float stepZ = along * z;
        *met = Float4A(stepX + from->x, stepY + from->y, stepZ + from->z, from->w);
    }
}

/* defined in leaf_0113f4e0.cpp */
void FUN_0113f4e0(float *value, float *previous, float target, float time,
                  float rate); /* derived name */

/* derived name: what is left of a whole as a value goes from one bound to another: four sites (0x111da59 to 0x111da8b, 0x111ef13 to
 * 0x111ef2e, 0x111f1b9 to 0x111f1d4, 0x111f3c1 to 0x111f3ee) */
static inline float shareLeft(float value, float low, float high)
{
    return 1.0f - (clamp0113f6f0(value, low, high) - low) / (high - low);
}

/* derived name: a share eased in over its first half and out over its second, as func_00f84b30.cpp's (0xf84720 to 0xf84790) and
 * func_01061fe0.cpp's; here 0x111fe9d to 0x111ff04 with 0x112001c to 0x1120065, and 0x1122795 to 0x112285b */
static inline float easeInOutSine(float x)
{
    using fade013e7030::easeInSine;
    using fade013e7030::easeOutSine;
    return x < 0.5f ? easeInSine(x * 2.0f) * 0.5f : easeOutSine((x - 0.5f) * 2.0f) * 0.5f + 0.5f;
}

/* derived name: how far a point is from the root of the last step: three sites (0x111f9bd to 0x111fad3, 0x111fbf8 to 0x111fc5b,
 * 0x112020d to 0x112027b), the root read from the member at each */
inline float Object016d5cb0::fromRoot(const Float4A &point) const
{
    const float x = lane(unknown230, 0) - point.x;
    const float y = lane(unknown230, 1) - point.y;
    const float z = lane(unknown230, 2) - point.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived name: an axis made `far` long, its w kept: four sites (0x1120a8e to 0x1120ade, 0x1120aea to 0x1120b41, 0x1120b4d to
 * 0x1120ba1, 0x1120bad to 0x1120c02) */
static inline Vector4Loop axisReaching(const AxisValue01353470 &axis, float far)
{
    return Vector4Loop(far * axis.x, far * axis.y, far * axis.z, axis.w);
}

/* derived name: the neck's end as it is held (+0x3b0), pushed along the parameters' way where an ellipsoid at it comes over a height
 * (0x111d6c2 to 0x111dac5, 0x111e46d to 0x111e66b); then the way to its point from the parameters' frame, kept within 11 degrees of the
 * way to the end itself (0x111dad0 to 0x111e0c6). INFERRED as a function of the neck's: it reads its members alone. */
inline void Object016d5cb0::stepReach()
{
    unknown39c = 0;
    unknown3f0 = 0;
    frames3b0[0] = frames240[3];
    unknown410[2] = 0.0f;

    const Object0112cbb2 &asked = *source198->owner->unknown460;
    if (asked.unknown3bac * asked.unknown3b94 >= 1e-5f && !(source198->owner->unknown1c0[0] & 8)) {
        const float top = asked.unknown2234;
        const float low = asked.unknown223c;
        const float high = asked.unknown2240;
        const float alongY = asked.unknown2140.y;
        /* against the way (0x111d7b7 to 0x111d7dd) */
        const Float4A against(-asked.unknown2140.x, -alongY, -asked.unknown2140.z,
                              asked.unknown2140.w);
        Frame016c1128 body;
        _mm_store_ps(&body.unknown0.x, asked.unknown3ae0.vector());
        FUN_00fc6e40(&body.unknown10.xyzw, &asked.unknown3af0);
        place(body, frames3b0[0], body);

        /* how far the ellipsoid reaches against the way (0x111d8f5 to 0x111da0d) */
        Float4A turned(against);
        const Float4A back(
            static_cast<const Float4Data &>(*FUN_0135b050(&body.unknown10, &turned)));
        const Object0112cbb2 &axes = *source198->owner->unknown460;
        const float reach = FUN_0113fa30(back.x < 0.0f ? axes.unknown3b60 : axes.unknown3b5c,
                                         back.y < 0.0f ? axes.unknown3b6c : axes.unknown3b68,
                                         axes.unknown3b64, back.x, back.y, back.z);
        const float height = body.unknown0.y - reach * alongY;
        float push = 0.0f;
        if (height + unknown3a8 > top)
            push = shareLeft(top, low, high) * absolute(top - unknown3a8 - height);
        FUN_0113f4e0(&unknown3a0, &unknown3a4, push, push > unknown3a0 ? 9.0f : 3.5f,
                     source198->control->step);
        unknown39c = unknown3a0 > 0.001f;
        if (unknown39c) {
            /* no nearer the root than a share of what it was (0x111e4b9 to 0x111e66b) */
            Frame016c1128 pushed(frames3b0[0]);
            const Object0112cbb2 &scaled = *source198->owner->unknown460;
            const float share = scaled.unknown3bac * scaled.unknown3b94 * unknown3a0;
            const float placeX = pushed.unknown0.x + share * scaled.unknown2140.x;
            const float placeY = pushed.unknown0.y + share * scaled.unknown2140.y;
            const float placeZ = pushed.unknown0.z + share * scaled.unknown2140.z;
            /* the root read behind the three sums (0x111e532, 0x111e53b) */
            const Float4A root(lane(unknown230, 0), lane(unknown230, 1), lane(unknown230, 2),
                               lane(unknown230, 3));
            const float wayX = placeX - root.x;
            const float wayY = placeY - root.y;
            const float wayZ = placeZ - root.z;
            const float pushedLength = sqrtf(wayX * wayX + wayY * wayY + wayZ * wayZ);
            const float heldLength = distance(root, pushed.unknown0);
            const float kept =
                (pushedLength > heldLength ? heldLength + (pushedLength - heldLength) * 0.15f
                                           : pushedLength * 0.2f + heldLength * 0.8f) /
                pushedLength;
            pushed.unknown0 =
                Float4A(root.x + kept * wayX, root.y + kept * wayY, root.z + kept * wayZ, root.w);
            frames3b0[0] = pushed;
        }
    } else {
        unknown3a4 = 0.0f;
        unknown39c = 0;
        unknown3a0 = 0.0f;
    }

    /* the way from the parameters' frame, in its own space, to the neck's point and to its end, each of unit length */
    const Frame016c1128 pose(source198->owner->unknown460->frame3ab0);
    const Float4A up(axisY(pose.unknown10.xyzw));
    const Float4A point(
        pointOutOf(frames3b0[0].unknown0, frames3b0[0].unknown10, unknown400.floats()));
    Float4A aim(pointInto(pose, point));
    const float reached = length(aim);
    if (reached < 1e-10f) {
        aim = Float4A(VECTOR_Z);
    } else {
        const float scale = 1.0f / reached;
        aim.x = scale * aim.x;
        aim.y = scale * aim.y;
        aim.z = scale * aim.z;
    }
    Float4A endAim(pointInto(pose, frames3b0[0].unknown0));
    const float endLength = length(endAim);
    if (endLength < 1e-10f) {
        endAim = Float4A(VECTOR_Z);
    } else {
        const float scale = 1.0f / endLength;
        endAim.x = scale * endAim.x;
        endAim.y = scale * endAim.y;
        endAim.z = scale * endAim.z;
    }
    const float off = degreesOf(aim.x * endAim.x + aim.y * endAim.y + aim.z * endAim.z);
    if (off > 11.0f) {
        Float4A turn;
        FUN_01401f60(&turn, &aim, endAim.unaligned());
        Float4A part;
        FUN_013f33a0(&part, &turn, (off - 11.0f) / off);
        turn = part;
        Float4A turned(aim);
        aim = Float4A(static_cast<const Float4Data &>(*FUN_0134b990(&turn, &turned)));
        /* the point again by the turned way: the call is the base's (0x111e09c), what it makes is not read there */
        Float4A again(aim.x * reached, aim.y * reached, aim.z * reached, aim.w);
        FUN_0134b990(&pose.unknown10.xyzw, &again);
    }

    float push =
        0.0f; /* derived name: how far the probes ask the neck to be drawn back (0x111e0ce) */
    /* derived name: the farthest they may: with them, by the end's own depth more (0x111e424, 0x111e920) */
    float farthest = reached;
    if (source198->owner->unknown460->unknown3ba0 == 1) {
        /* two bodies round the way, at its start and at its end, each with an inner and an outer half axis every way */
        const HalfAxes0111e0ed inner(std::max(source198->owner->tuning1e0[21], 0.01f),
                                     std::max(source198->owner->tuning1e0[22], 0.01f),
                                     std::max(source198->owner->tuning1e0[23], 0.01f),
                                     std::max(source198->owner->tuning1e0[24], 0.01f),
                                     std::max(source198->owner->tuning1e0[20], 0.01f));
        HalfAxes0111e0ed innerEnd(std::max(source198->owner->tuning1e0[31], 0.01f),
                                  std::max(source198->owner->tuning1e0[32], 0.01f),
                                  std::max(source198->owner->tuning1e0[33], 0.01f),
                                  std::max(source198->owner->tuning1e0[34], 0.01f),
                                  std::max(source198->owner->tuning1e0[30], 0.01f));
        const HalfAxes0111e0ed outer(std::max(source198->owner->tuning1e0[26], 0.01f),
                                     std::max(source198->owner->tuning1e0[27], 0.01f),
                                     std::max(source198->owner->tuning1e0[28], 0.01f),
                                     std::max(source198->owner->tuning1e0[29], 0.01f),
                                     std::max(source198->owner->tuning1e0[25], 0.01f));
        HalfAxes0111e0ed outerEnd(std::max(source198->owner->tuning1e0[36], 0.01f),
                                  std::max(source198->owner->tuning1e0[37], 0.01f),
                                  std::max(source198->owner->tuning1e0[38], 0.01f),
                                  std::max(source198->owner->tuning1e0[39], 0.01f),
                                  std::max(source198->owner->tuning1e0[35], 0.01f));

        /* the end's upper ones less where the way up from it meets the height (0x111e198 to 0x111e847) */
        const Object0112cbb2 &limits = *source198->owner->unknown460;
        if (limits.unknown3bac * limits.unknown3b94 > 1e-10f && unknown39c == 1) {
            const float top = limits.unknown2234;
            Float4A turned(aim);
            const Float4A way(
                static_cast<const Float4Data &>(*FUN_0134b990(&pose.unknown10.xyzw, &turned)));
            const Float4A tip(way.x * reached + pose.unknown0.x, way.y * reached + pose.unknown0.y,
                              way.z * reached + pose.unknown0.z, pose.unknown0.w);
            Float4A facing;
            _mm_store_ps(&facing.x, VECTOR_W.v);
            Matrix010c25d0 matrix;
            if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, way.x, way.y, way.z, 1)) {
                Vector4Loop rotation;
                matrix.getRotation(rotation);
                _mm_store_ps(&facing.x, rotation.vector());
            } else {
                facing = Float4A(VECTOR_W);
            }
            const AxisValue01353470 above = axisY(facing);
            const Float4A over(outerEnd.up * above.x + tip.x, outerEnd.up * above.y + tip.y,
                               outerEnd.up * above.z + tip.z, tip.w);
            Float4A met(0.0f, 0.0f, 0.0f, 0.0f);
            const Float4A normal(source198->owner->unknown460->unknown2140);
            FUN_01142390(&met, &tip, Float4A(over.x, top, over.z, over.w), normal, over);
            const float room = distance(tip, met);
            if (room < outerEnd.up) {
                const Object0112cbb2 &scaled = *source198->owner->unknown460;
                const float held = std::max(
                    outerEnd.up + (room - outerEnd.up) * scaled.unknown3bac * scaled.unknown3b94,
                    unknown3a8);
                innerEnd.up = held * (innerEnd.up / outerEnd.up);
                outerEnd.up = held;
            }
        }

        farthest = reached + innerEnd.depth;
        const float perLength = 1.0f / length(aim); /* derived name (0x111e8b3 to 0x111e8dc) */

        /* the farthest any of the probes that hit asks (0x111ea60 to 0x111f459) */
        for (int i = 0; i < 13; ++i) {
            for (int j = 0; j < 10; ++j) {
                const Probe0111eaee &probe = source198->owner->unknown460->probes2250[i][j];
                if (!probe.hit)
                    continue;
                const float x = probe.length * probe.way.x;
                const float y = probe.length * probe.way.y;
                const float z = probe.length * probe.way.z;
                const float along = (x * aim.x + y * aim.y + z * aim.z) * perLength;
                float asks = 0.0f;
                if (along >= -outer.depth && along <= reached + outerEnd.depth) {
                    Quaternion facing;
                    _mm_store_ps(&facing.xyzw.x, VECTOR_W.v);
                    Matrix010c25d0 matrix;
                    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, aim.x, aim.y, aim.z, 33)) {
                        Vector4Loop rotation;
                        matrix.getRotation(rotation);
                        _mm_store_ps(&facing.xyzw.x, rotation.vector());
                    } else {
                        facing.xyzw = Float4A(VECTOR_W);
                    }
                    if (along < 0.0f) {
                        /* behind the start: the way from it (0x111ed4d to 0x111ef3f) */
                        const float away = sqrtf(x * x + y * y + z * z);
                        asks = reached + innerEnd.depth;
                        if (away >= 1e-10f) {
                            const float scale = 1.0f / away;
                            Float4A turned(x * scale, y * scale, z * scale, 0.0f);
                            const Float4Data &placed = *FUN_0135b050(&facing, &turned);
                            /* its four lanes read as one (0x111edf8) */
                            const Float4A local(placed.x, placed.y, placed.z, placed.w);
                            float near, far;
                            reachesAlong(inner, outer, local, near, far);
                            asks = shareLeft(away, near, far) * asks;
                        }
                    } else if (along < reached) {
                        /* beside the way: across it, the half axes between the two ends' (0x111ef4f to 0x111f3f6) */
                        const float acrossX = x - along * aim.x;
                        const float acrossY = y - along * aim.y;
                        const float acrossZ = z - along * aim.z;
                        const float away =
                            sqrtf(acrossX * acrossX + acrossY * acrossY + acrossZ * acrossZ);
                        if (away < 1e-10f) {
                            asks = reached - along + innerEnd.depth;
                        } else {
                            const float share = along / reached;
                            const float scale = 1.0f / away;
                            Float4A turned(scale * acrossX, scale * acrossY, scale * acrossZ, 0.0f);
                            const Float4A local(
                                static_cast<const Float4Data &>(*FUN_0135b050(&facing, &turned)));
                            float nearY, farY, nearX, farX;
                            if (local.y < 0.0f) {
                                nearY = share * innerEnd.down + (1.0f - share) * inner.down;
                                farY = share * outerEnd.down + (1.0f - share) * outer.down;
                            } else {
                                nearY = share * innerEnd.up + (1.0f - share) * inner.up;
                                farY = share * outerEnd.up + (1.0f - share) * outer.up;
                            }
                            if (local.x < 0.0f) {
                                nearX = share * innerEnd.left + (1.0f - share) * inner.left;
                                farX = share * outerEnd.left + (1.0f - share) * outer.left;
                            } else {
                                nearX = share * innerEnd.right + (1.0f - share) * inner.right;
                                farX = share * outerEnd.right + (1.0f - share) * outer.right;
                            }
                            const float far =
                                FUN_0113fa30(farX, farY, outer.depth, local.x, local.y, local.z);
                            const float near =
                                FUN_0113fa30(nearX, nearY, inner.depth, local.x, local.y, local.z);
                            asks = (reached - along + innerEnd.depth) * shareLeft(away, near, far);
                        }
                    } else {
                        /* past the end: the way from it (0x111efd8 to 0x111f1dc) */
                        const float pastX = x - reached * aim.x;
                        const float pastY = y - reached * aim.y;
                        const float pastZ = z - reached * aim.z;
                        const float away = sqrtf(pastX * pastX + pastY * pastY + pastZ * pastZ);
                        asks = innerEnd.depth;
                        if (away >= 1e-10f) {
                            const float scale = 1.0f / away;
                            Float4A turned(scale * pastX, scale * pastY, scale * pastZ, 0.0f);
                            const Float4Data &placed = *FUN_0135b050(&facing, &turned);
                            /* its four lanes read as one (0x111f09e) */
                            const Float4A local(placed.x, placed.y, placed.z, placed.w);
                            float near, far;
                            reachesAlong(innerEnd, outerEnd, local, near, far);
                            asks = shareLeft(away, near, far) * asks;
                        }
                    }
                }
                if (asks > push)
                    push = asks;
            }
        }
        push = softLimit01403bc0(push, reached, farthest);
        /* the palette made ready twice (0x111f606, 0x111f6c4): two things drawn, nothing in this build. INFERRED: which entries */
        drawKeys(*this, debugColor(0));
        drawKeys(*this, debugColor(0));
    }

    /* what is asked followed, faster up than down, and what share of the farthest it is (0x111f79c to 0x111f89b) */
    const Object0112cbb2 &follow = *source198->owner->unknown460;
    if (follow.unknown3be0 * follow.unknown3ba4 < 1e-10f) {
        unknown410[1] = 0.0f;
        unknown410[0] = 0.0f;
        unknown410[2] = 0.0f;
    } else {
        float time = 2.5f; /* derived name */
        if (push >= unknown410[0])
            time = 10.0f;
        FUN_0113f4e0(&unknown410[0], &unknown410[1], push, time, source198->control->step);
        push = unknown410[0];
        unknown410[2] = clampTo(push / farthest, 0.0f, 1.0f);
    }

    /* the way the end is drawn back by, against the way to it, out of the parameters' frame (0x111f8a2 to 0x111f995) */
    const Object0112cbb2 &shares = *source198->owner->unknown460;
    const float drawn = push * shares.unknown3be0 * shares.unknown3ba4 * source198->unknown100;
    if (drawn > 1e-5f && !(source198->owner->unknown1c0[0] & 8)) {
        unknown3f0 = 1;
        /* one value: its lanes are made (0x111f903 to 0x111f91c), then stored */
        const Float4A drawnWay(-drawn * aim.x, -drawn * aim.y, -drawn * aim.z, aim.w);
        lane(unknown420, 0) = drawnWay.x;
        lane(unknown420, 1) = drawnWay.y;
        lane(unknown420, 2) = drawnWay.z;
        lane(unknown420, 3) = drawnWay.w;
        Float4A turned(drawnWay);
        unknown420 =
            static_cast<const Float4Data &>(*FUN_0134b990(&pose.unknown10.xyzw, &turned)).vector();
    } else {
        unknown3f0 = 0;
        unknown420 = _mm_setzero_ps();
    }
}

/* derived name: the neck's end drawn back where it is asked to be, lifted over the root's plane and kept from its root, then walked to in the
 * source's space (0x111f99e to 0x1120ef9; what follows is not written). INFERRED as a function of its own: the state is read again behind the two arms that set
 * it, and tested once (0x111f97b to 0x111f9b0); it reads its members alone. */
inline void Object016d5cb0::stepDrawnBack()
{
    if (unknown3f0 == 1) {
        /* the end drawn back, by half in height in the source's frame (0x111f9b6 to 0x111fbef) */
        const Float4A rootPlace(lane(unknown230, 0), lane(unknown230, 1), lane(unknown230, 2),
                                lane(unknown230, 3));
        const Frame016c1128 root(
            static_cast<const Float4Data &>(rootPlace),
            static_cast<const Float4Data &>(look1a0->source0->frame1c8->unknown10.xyzw));
        const Frame016c1128 held(static_cast<const Float4Data &>(frames3b0[0].unknown0),
                                 static_cast<const Float4Data &>(frames3b0[0].unknown10.xyzw));
        Frame016c1128 drawnEnd(held);
        const float heldFar = fromRoot(frames3b0[0].unknown0);
        const Object0112cbb2 &pulls = *source198->owner->unknown460;
        const float pushedShare = clamp0113f6f0(
            pulls.unknown3bac * pulls.unknown3b94 * unknown3a0 / (0.5f * unknown3a8), 0.0f, 1.0f);
        Float4A back(lane(unknown420, 0), lane(unknown420, 1), lane(unknown420, 2),
                     lane(unknown420, 3));
        /* each copied whole, the height halved between (0x111fb58 to 0x111fb86), the two turned in one place */
        Float4A level;
        level = *FUN_0135b050(&root.unknown10, &back);
        level.y *= 0.5f;
        back = level;
        const Float4A moved(
            static_cast<const Float4Data &>(*FUN_0134b990(&root.unknown10.xyzw, &back)));
        drawnEnd.unknown0.x = held.unknown0.x + moved.x;
        drawnEnd.unknown0.y = held.unknown0.y + moved.y;
        drawnEnd.unknown0.z = held.unknown0.z + moved.z;
        float far = fromRoot(drawnEnd.unknown0);

        const float movedLength = length(moved);
        if (movedLength > 1e-5f) {
            /* over the root's plane across the way, the end is lifted over it, the more the farther past it (0x111fca4 to
             * 0x112027b) */
            const float scale = 1.0f / movedLength;
            const Float4A way(scale * moved.x, scale * moved.y, scale * moved.z, moved.w);
            Float4A met(0.0f, 0.0f, 0.0f, 0.0f);
            FUN_01142390(&met, &held.unknown0, root.unknown0, way, drawnEnd.unknown0);
            const float unit = 1.0f / sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
            const float acrossX = unit * way.x;
            const float acrossY = unit * way.y;
            const float acrossZ = unit * way.z;
            const float past = acrossX * drawnEnd.unknown0.x + acrossY * drawnEnd.unknown0.y +
                               acrossZ * drawnEnd.unknown0.z -
                               (acrossX * met.x + acrossY * met.y + acrossZ * met.z);
            static const Float4A D_5ad3b70(0.0f, 0.75f, 0.0f, 1.0f);
            if (past > -0.8f) {
                const float eased = easeInOutSine(shareOf(past, -0.8f, 0.15f));
                Float4A lifted(D_5ad3b70);
                FUN_0134b990(&root.unknown10.xyzw, &lifted);
                lifted = Float4A(root.unknown0.x + lifted.x, root.unknown0.y + lifted.y,
                                 root.unknown0.z + lifted.z, lifted.w);
                if (pushedShare > 1e-5f)
                    lifted = weighted(lifted,
                                      Float4A(met.x - 0.8f * way.x, met.y - 0.8f * way.y,
                                              met.z - 0.8f * way.z, met.w),
                                      pushedShare);
                drawnEnd.unknown0 = weighted(drawnEnd.unknown0, lifted, eased);
                far = fromRoot(drawnEnd.unknown0);
            }
        }

        /* nearer the root than it was, or than a share of the neck's whole length: raised to make up for it, and turned down
         * (0x112027f to 0x1120716) */
        const float limit = minimum(heldFar, restTotal * 0.775f);
        if (far < limit) {
            /* the constant is 1 less 0.8 as floats (0x3e4ccccc at 0x11202ac), not 0.2 */
            const float softness = restTotal * (1.0f - 0.8f);
            const float softened = soften01401530(limit - far, softness);
            const float missing =
                fade013e7030::easeSmooth(softened / softness * (1.0f - 0.85f * pushedShare));
            far = limit - softened;
            Float4A way(drawnEnd.unknown0.x - root.unknown0.x,
                        drawnEnd.unknown0.y - root.unknown0.y,
                        drawnEnd.unknown0.z - root.unknown0.z, drawnEnd.unknown0.w);
            FUN_0135b050(&root.unknown10, &way);
            Float4A local(static_cast<const Float4Data &>(way));
            const float flatSquared = local.x * local.x + local.z * local.z;
            const float flat = sqrtf(flatSquared);
            float height;
            if (flat < 1e-10f)
                height = local.y * (1.0f - missing) + missing * far;
            else
                height = sqrtf(std::max(far * far - flatSquared, 0.0f)) * missing +
                         local.y * (1.0f - missing);
            /* the turned way with its height replaced, written over the way whole (0x112061e to 0x1120635) */
            local.y = height;
            way = static_cast<const Float4Data &>(local);
            FUN_0134b990(&root.unknown10.xyzw, &way);
            /* moved by the root in its own place (0x112067b, 0x1120696, 0x112069f), then its four lanes copied
             * (0x1120684 to 0x11206c9) */
            add(way, root.unknown0);
            drawnEnd.unknown0 = static_cast<const Float4Data &>(way);
            const float turn = missing * (-30.0f * 0.017453292f);
            FUN_00fbd3b0(&drawnEnd.unknown10.xyzw, sinf(turn), cosf(turn), 2);
        }

        /* and never nearer than a softened share of it (0x112072d to 0x1120956) */
        const float nearest = unknown118[1] * restTotal;
        if (far < nearest) {
            const float softened =
                soften01401530(far - nearest, (unknown118[1] - unknown118[0]) * restTotal) +
                nearest;
            /* the way from the root scaled and put back on it, each step whole ahead of the next: the three differences
             * (0x1120920), the three products (0x112092c), the three sums (0x1120938), then the stores (0x1120944) */
            const Float4 place(lane(unknown230, 0), lane(unknown230, 1), lane(unknown230, 2),
                               lane(unknown230, 3));
            drawnEnd.unknown0 =
                Float4A((Float4(drawnEnd.unknown0) - place) * (softened / far) + place);
        }

        /* the frame kept in the source's space walked to it: its place, then its x and y axes (0x112095f to 0x1120da2) */
        const Frame016c1128 &hung = *look1a0->source0->frame1c8; /* derived name */
        /* its place taken from the end's by lanes, its rotation copied whole (0x1120966 to 0x11209bd), then turned back by
         * the frame it hangs from (0x11209c6, 0x1120a22) */
        JointFrame013eb0a0 asked; /* derived name */
        asked.position.w = drawnEnd.unknown0.w;
        asked.rotation = drawnEnd.unknown10.xyzw;
        const Float4 hungPoint(hung.unknown0); /* derived name */
        asked.position.x = drawnEnd.unknown0.x - hungPoint.x;
        asked.position.y = drawnEnd.unknown0.y - hungPoint.y;
        asked.position.z = drawnEnd.unknown0.z - hungPoint.z;
        FUN_0135b050(&hung.unknown10, &asked.position);
        FUN_013cf1d0(&asked.rotation, Float4A(-hung.unknown10.xyzw.x, -hung.unknown10.xyzw.y,
                                              -hung.unknown10.xyzw.z, hung.unknown10.xyzw.w));
        /* then the end made of the two again, the rotation through its member's address (0x1120a27 to 0x1120a61) */
        drawnEnd = Frame016c1128(asked.position, asked.rotation);
        FUN_0113e290(&frames3b0[1].unknown0, drawnEnd.unknown0, 8.5f, source198->control->step);
        Vector4Loop askedFront(axisReaching(axisX(drawnEnd.unknown10.xyzw), 6.0f));
        Vector4Loop askedUp(axisReaching(axisY(drawnEnd.unknown10.xyzw), 6.0f));
        Vector4Loop front(axisReaching(axisX(frames3b0[1].unknown10.xyzw), 6.0f));
        Vector4Loop above(axisReaching(axisY(frames3b0[1].unknown10.xyzw), 6.0f));
        FUN_0113e290(&front.floats(), askedFront.floats(), 8.0f, source198->control->step);
        FUN_0113e290(&above.floats(), askedUp.floats(), 8.0f, source198->control->step);
        Matrix010c25d0 matrix;
        if (FUN_00f52470(&matrix, &above.floats(), 0.0f, 0.0f, 0.0f, front.v[0], front.v[1],
                         front.v[2], 1)) {
            Vector4Loop rotation;
            matrix.getRotation(rotation);
            _mm_store_ps(&frames3b0[1].unknown10.xyzw.x, rotation.vector());
        } else {
            frames3b0[1].unknown10.xyzw = Float4A(VECTOR_W);
        }
        place(drawnEnd, *look1a0->source0->frame1c8, frames3b0[1]);
        frames3b0[0] = drawnEnd;
    } else {
        /* the frame by lanes (0x111ff10 to 0x111ff62), its parent read once (0x111ff47) */
        const Frame016c1128 &source = *look1a0->source0->frame1c8;
        frames3b0[1] = underParent(offsetFrom(frames3b0[0], source), source);
    }
}

/* derived name: the root's place as the neck's frame has it: the first point of its first set turned by the frame and put at it, the
 * three sums kept in the point, its four lanes read, then stored (0x111cff9 to 0x111d0a2, 0x1120f1f to 0x1120fd3, and behind 0x11193aa):
 * the point's slot is one for the sites (0x111d005, 0x1120f40) */
inline void Object016d5cb0::placeRoot()
{
    Float4A point(sets28.at(0).frames.at(0).unknown0);
    FUN_0134b990(&frame60.unknown10.xyzw, &point);
    add(point, frame60.unknown0);
    const Float4A place(static_cast<const Float4Data &>(point));
    lane(unknown230, 0) = place.x;
    lane(unknown230, 1) = place.y;
    lane(unknown230, 2) = place.z;
    lane(unknown230, 3) = place.w;
}

/* derived name: the neck's spring bent so that its tip goes from the frame kept with the neck to the end as it is held, where the held end
 * is moved at all (0x1120fda to 0x1121e3f): the frames and the stretches made again from pose 1 and the spring fitted to them; its two
 * inner points taken from the chain's last frame to the kept one, then from the kept one to the held end; the neck's pose 5 made of it.
 * INFERRED as a function of the neck's: it reads its members alone, its stretches among them. */
inline void Object016d5cb0::bendToHeld()
{
    if (unknown39c || unknown3f0) {
        FUN_013e7a70(&frame60, 1);
        updateStretches();
        FUN_01436470(unknownc4);

        /* the tip put at the kept frame: the second inner point carried with the frame, the first turned by 0.65 of what the way to
         * the tip turns (0x11210e4 to 0x1121542) */
        Frame016c1128 kept(frames240[3]);
        const Frame016c1128 tip(frames40.at(6));
        const Frame016c1128 goal(kept);
        Spring0113d440 &fitted = springs.at(unknownc4);
        reinterpret_cast<Float4A &>(fitted.unknown30) = kept.unknown0;
        Float4A inner(lane(fitted.unknown20, 0) - tip.unknown0.x,
                      lane(fitted.unknown20, 1) - tip.unknown0.y,
                      lane(fitted.unknown20, 2) - tip.unknown0.z, lane(fitted.unknown20, 3));
        FUN_0135b050(&tip.unknown10, &inner);
        const Float4A inTip(static_cast<const Float4Data &>(inner));
        lane(fitted.unknown20, 0) = inTip.x;
        lane(fitted.unknown20, 1) = inTip.y;
        lane(fitted.unknown20, 2) = inTip.z;
        lane(fitted.unknown20, 3) = inTip.w;
        /* read back lane by lane (0x1121256 to 0x112127a) */
        inner.x = lane(fitted.unknown20, 0);
        inner.y = lane(fitted.unknown20, 1);
        inner.z = lane(fitted.unknown20, 2);
        inner.w = lane(fitted.unknown20, 3);
        FUN_0134b990(&goal.unknown10.xyzw, &inner);
        /* the sums kept in the point (0x11212e0 on) */
        add(inner, goal.unknown0);
        const Float4A atGoal(static_cast<const Float4Data &>(inner));
        lane(fitted.unknown20, 0) = atGoal.x;
        lane(fitted.unknown20, 1) = atGoal.y;
        lane(fitted.unknown20, 2) = atGoal.z;
        lane(fitted.unknown20, 3) = atGoal.w;
        /* the two ways from the spring's root, each made one long with no test (0x1121378, 0x11213f8) */
        const float rootX = lane(fitted.unknown0, 0);
        const float rootY = lane(fitted.unknown0, 1);
        const float rootZ = lane(fitted.unknown0, 2);
        const Float4A tipWay(tip.unknown0.x - rootX, tip.unknown0.y - rootY, tip.unknown0.z - rootZ,
                             tip.unknown0.w);
        const float tipScale = 1.0f / length(tipWay);
        const Float4A toTip(tipScale * tipWay.x, tipScale * tipWay.y, tipScale * tipWay.z,
                            tipWay.w);
        const Float4A goalWay(goal.unknown0.x - rootX, goal.unknown0.y - rootY,
                              goal.unknown0.z - rootZ, goal.unknown0.w);
        const float goalScale = 1.0f / length(goalWay);
        const Float4A toGoal(goalScale * goalWay.x, goalScale * goalWay.y, goalScale * goalWay.z,
                             goalWay.w);
        Float4A turn;
        FUN_01401f60(&turn, &toTip, toGoal.unaligned());
        Float4A part;
        FUN_013f33a0(&part, &turn, 0.65f);
        turn = part;
        const float fromRootX = lane(fitted.unknown10, 0) - lane(fitted.unknown0, 0);
        const float fromRootY = lane(fitted.unknown10, 1) - lane(fitted.unknown0, 1);
        const float fromRootZ = lane(fitted.unknown10, 2) - lane(fitted.unknown0, 2);
        lane(fitted.unknown10, 0) = fromRootX;
        lane(fitted.unknown10, 1) = fromRootY;
        lane(fitted.unknown10, 2) = fromRootZ;
        inner.x = lane(fitted.unknown10, 0);
        inner.y = lane(fitted.unknown10, 1);
        inner.z = lane(fitted.unknown10, 2);
        inner.w = lane(fitted.unknown10, 3);
        const Float4A &turnedInner = *FUN_0134b990(&turn, &inner);
        const Float4A carried(turnedInner.x, turnedInner.y, turnedInner.z, turnedInner.w);
        lane(fitted.unknown10, 3) = carried.w;
        const float innerX = carried.x + lane(fitted.unknown0, 0);
        const float innerY = carried.y + lane(fitted.unknown0, 1);
        const float innerZ = carried.z + lane(fitted.unknown0, 2);
        lane(fitted.unknown10, 0) = innerX;
        lane(fitted.unknown10, 1) = innerY;
        lane(fitted.unknown10, 2) = innerZ;
        kept = goal;
        /* drawn for the debugger: nothing in this build but the colours made (0x112154b to 0x1121604); which of them is not in the
         * bytes */
        drawKeys(*this, debugColor(0));

        /* the tip put at the held end: the same, but by 0.35 of what the way from the root turns, the first inner point moved by a
         * quarter of the second's way and kept at the mean of its two lengths (0x1121609 to 0x1121d02) */
        Spring0113d440 &bent = springs.at(unknownc4);
        /* the second inner point as it stood, a point of four lanes: the place of its w is
         * made with the others (0x112186d, 0x1121872, 0x112189e, 0x11218ab) */
        const Float4A second(lane(bent.unknown20, 0), lane(bent.unknown20, 1),
                             lane(bent.unknown20, 2), lane(bent.unknown20, 3));
        /* the last point, written behind the turn (0x1121877, 0x1121933) */
        Float4A &last = reinterpret_cast<Float4A &>(bent.unknown30); /* derived name */
        const Frame016c1128 from(kept);
        const Frame016c1128 held(frames3b0[0]);
        Float4A toFrom(from.unknown0.x - lane(unknown230, 0), from.unknown0.y - lane(unknown230, 1),
                       from.unknown0.z - lane(unknown230, 2), from.unknown0.w);
        Float4A toHeld(held.unknown0.x - lane(unknown230, 0), held.unknown0.y - lane(unknown230, 1),
                       held.unknown0.z - lane(unknown230, 2), held.unknown0.w);
        const float fromLength = length(toFrom);
        const float heldLength = length(toHeld);
        if (fromLength > 1e-5f) {
            /* the three products, then the stores (0x1121836 to 0x1121857) */
            const float scale = 1.0f / fromLength;
            const float x = scale * toFrom.x;
            const float y = scale * toFrom.y;
            const float z = scale * toFrom.z;
            toFrom.x = x;
            toFrom.y = y;
            toFrom.z = z;
        }
        if (heldLength > 1e-5f) {
            const float scale = 1.0f / heldLength;
            const float x = scale * toHeld.x;
            const float y = scale * toHeld.y;
            const float z = scale * toHeld.z;
            toHeld.x = x;
            toHeld.y = y;
            toHeld.z = z;
        }
        FUN_01401f60(&turn, &toFrom, toHeld.unaligned());
        last = held.unknown0;
        inner = Float4A(lane(bent.unknown20, 0) - from.unknown0.x,
                        lane(bent.unknown20, 1) - from.unknown0.y,
                        lane(bent.unknown20, 2) - from.unknown0.z, lane(bent.unknown20, 3));
        FUN_0135b050(&from.unknown10, &inner);
        const Float4A inFrom(static_cast<const Float4Data &>(inner));
        lane(bent.unknown20, 0) = inFrom.x;
        lane(bent.unknown20, 1) = inFrom.y;
        lane(bent.unknown20, 2) = inFrom.z;
        lane(bent.unknown20, 3) = inFrom.w;
        inner.x = lane(bent.unknown20, 0);
        inner.y = lane(bent.unknown20, 1);
        inner.z = lane(bent.unknown20, 2);
        inner.w = lane(bent.unknown20, 3);
        FUN_0134b990(&held.unknown10.xyzw, &inner);
        add(inner, held.unknown0);
        const Float4A atHeld(static_cast<const Float4Data &>(inner));
        lane(bent.unknown20, 0) = atHeld.x;
        lane(bent.unknown20, 1) = atHeld.y;
        lane(bent.unknown20, 2) = atHeld.z;
        lane(bent.unknown20, 3) = atHeld.w;
        FUN_013f33a0(&part, &turn, 0.35f);
        const float offsetX = lane(bent.unknown10, 0) - lane(bent.unknown0, 0);
        const float offsetY = lane(bent.unknown10, 1) - lane(bent.unknown0, 1);
        const float offsetZ = lane(bent.unknown10, 2) - lane(bent.unknown0, 2);
        lane(bent.unknown10, 0) = offsetX;
        lane(bent.unknown10, 1) = offsetY;
        lane(bent.unknown10, 2) = offsetZ;
        inner.x = lane(bent.unknown10, 0);
        inner.y = lane(bent.unknown10, 1);
        inner.z = lane(bent.unknown10, 2);
        inner.w = lane(bent.unknown10, 3);
        const Float4A &turnedOffset = *FUN_0134b990(&part, &inner);
        const Float4A offset(turnedOffset.x, turnedOffset.y, turnedOffset.z, turnedOffset.w);
        lane(bent.unknown10, 3) = offset.w;
        const Float4A moved((lane(bent.unknown20, 0) - second.x) * 0.25f + offset.x,
                            (lane(bent.unknown20, 1) - second.y) * 0.25f + offset.y,
                            (lane(bent.unknown20, 2) - second.z) * 0.25f + offset.z, offset.w);
        lane(bent.unknown10, 0) = moved.x;
        lane(bent.unknown10, 1) = moved.y;
        lane(bent.unknown10, 2) = moved.z;
        const float movedLength = length(moved);
        if (movedLength > 1e-10f) {
            const float scale = (length(offset) + movedLength) * 0.5f / movedLength;
            lane(bent.unknown10, 0) = scale * moved.x;
            lane(bent.unknown10, 1) = scale * moved.y;
            lane(bent.unknown10, 2) = scale * moved.z;
        }
        const float placedX = lane(bent.unknown10, 0) + lane(bent.unknown0, 0);
        const float placedY = lane(bent.unknown10, 1) + lane(bent.unknown0, 1);
        const float placedZ = lane(bent.unknown10, 2) + lane(bent.unknown0, 2);
        lane(bent.unknown10, 0) = placedX;
        lane(bent.unknown10, 1) = placedY;
        lane(bent.unknown10, 2) = placedZ;
        /* as above (0x1121d06 to 0x1121dbf) */
        drawKeys(*this, debugColor(0));

        /* the held end kept with the neck and as the spring's tip, and pose 5 made (0x1121dc4 to 0x1121e3f) */
        frames240[3] = held;
        Spring0113d440 &spring = springs.at(unknownc4);
        spring.unknown30 = held.unknown0.vector();
        spring.unknown40 = held.unknown10.xyzw;
        FUN_014369d0(unknownc4);
        Object016d5ce0::toLocal(5);
    } else {
        /* nothing held: pose 5 is pose 1 as it stands (0x112301e to 0x1123066) */
        copyFrames(5, 1);
    }
}

/* derived name: the neck drawn over to its pose 5 by the larger of the two shares its own step and the drawing back are made by (0x1121e3f
 * to 0x112210c), whole at once from 1 on; the lengths, the frames and the stretches made again from pose 1. Its last frame is kept with
 * it (0x1122115 to 0x1122140). A member: it writes the lengths and the stretches, which the chain keeps to itself. */
inline void Object016d5cb0::drawToPose5()
{
    const Object0112cbb2 &asked = *source198->owner->unknown460;
    const float stepped = asked.unknown3bac * asked.unknown3b94 *
                          minimum(unknown3a0 * 20.0f, 1.0f); /* derived name */
    const float drawn = asked.unknown3be0 * asked.unknown3ba4 *
                        minimum(unknown410[0] * 4.0f, 1.0f); /* derived name */
    /* the first kept only where it is the larger (0x1121ea4) */
    const float share = stepped > drawn ? stepped : drawn;
    if (share >= 1e-10f) {
        if (share > 1.0f) {
            copyFrames(1, 5);
        } else {
            for (unsigned i = 0; i < count; ++i) {
                Frame016c1128 &frame = sets28.at(i).frames.at(1);
                JointFrame013eb0a0 between;
                FUN_00f861d0(between, frame, sets28.at(i).frames.at(5), share);
                setFrame(frame, between);
            }
        }
        for (unsigned i = 0; i < count; ++i)
            values80.at(i) = length(sets28.at(i).frames.at(1).unknown0);
        FUN_013e7a70(&frame60, 1);
        updateStretches();
    }
    frames240[3] = frames40.at(6);
}

/* derived name: the elements set from the neck's pose 1, how much of what its limits let it each is bent by, and what the seven together
 * leave of the source's share (0x112228a to 0x1122879) */
inline void Object016d5cb0::measureBend()
{
    frame1c0 = frame60;
    segmentsOf(*this, 1, elements);
    float bent = 0.0f;
    for (int i = 0; i < 7; ++i) {
        Element016d5cb0 &element = elements[i];
        const Float4A axis = axisX(product(conjugate(element.unknowna0), element.unknown70));
        const float angle = degreesOf(axis.x);
        const Float4 limits(element.unknown80);
        const float limit = FUN_013e8270(axis.unaligned(), limits);
        element.unknown20->bent = clamp0113f6f0(angle, 0.0f, limit) / limit;
        bent += shareOf(elements[i].unknown20->bent, 0.45f, 1.0f);
    }
    axes1e0.unknown40 = easeInOutSine(1.0f - bent / 7.0f) * source198->unknownfc;

    /* each element's frame taken anew, then carried along its own x axis and turned (0x1122890 to 0x1122949) */
    for (int i = 0; i < 7; ++i) {
        Element016d5cb0 &element = elements[i];
        element.unknown30.unknown0 = element.frame->position;
        element.unknown30.unknown10.xyzw = element.frame->rotation;
        const AxisValue01353470 along = axisX(element.unknown30.unknown10.xyzw);
        const float reach = element.reach94;
        element.unknown50.unknown0 =
            Float4A(reach * along.x + element.unknown30.unknown0.x,
                    reach * along.y + element.unknown30.unknown0.y,
                    reach * along.z + element.unknown30.unknown0.z, element.unknown30.unknown0.w);
        element.unknown50.unknown10.xyzw =
            product(element.unknown30.unknown10.xyzw, element.unknown70);

        /* the element's own turn as two, the one its x axis makes and what is left about that axis, each made less by how
         * far the element is bent, then put together again (0x1122969 to 0x1122c40); the elements are read again */
        Element016d5cb0 &bending = elements[i];
        const Float4A axis = axisX(bending.unknownd0);
        Float4A swing(turnTo(axis.unaligned()).xyzw);
        const Share01112260 &share = *bending.unknown20;
        /* derived name: read once, ahead of the fall (0x1122a49; the bend 0x1122a4d) */
        const float swingShare = share.unknown0[0];
        const float swingRest =
            1.0f - swingShare; /* derived name: ahead of the fall (0x1122a6b, 0x1122a6f) */
        const float swingLeft = 1.0f - shareOf(share.bent, 0.15f, 0.925f);
        Float4A lessSwing;
        FUN_013f33a0(
            &lessSwing, &swing,
            swingLeft * bending.frame->axes.unknown40 *
                (swingRest +
                 swingShare * (1.0f - 0.8f * bending.unknown0->owner->unknown460->unknowna8c8)));
        /* assigned: both words of the constant are read (0x1122ab4, 0x1122ac2) ahead of the first store (0x1122b11) */
        Float4A twist;
        twist = Float4A(VECTOR_W);
        const Float4A undone = conjugate(swing);
        swing = lessSwing;
        FUN_013439c0(&twist, &undone, &bending.unknownd0);
        const Share01112260 &twistShare = *bending.unknown20;
        const float twistPart =
            twistShare.unknown0[0]; /* derived name: as the swing's (0x1122b8d) */
        const float twistRest =
            1.0f - twistPart; /* derived name: as the swing's (0x1122bb5, 0x1122bb9) */
        const float twistLeft = 1.0f - shareOf(twistShare.bent, 0.05f, 0.75f);
        Float4A lessTwist;
        FUN_013f33a0(
            &lessTwist, &twist,
            twistLeft *
                (twistRest +
                 twistPart * (1.0f - 0.45f * bending.unknown0->owner->unknown460->unknowna8c8)) *
                bending.frame->axes.unknown40);
        twist = lessTwist;
        bending.unknownd0 = product(swing, twist);

        /* the turn added to the element's, its own taken again from it (0x1122c2d to 0x1122ce4), and the frame the next
         * element starts from (0x1122cee to 0x1122d1d) */
        bending.unknown50.unknown10.xyzw =
            product(bending.unknown50.unknown10.xyzw, bending.unknownd0);
        bending.unknown70 =
            product(conjugate(bending.unknown30.unknown10.xyzw), bending.unknown50.unknown10.xyzw);
        const Element016d5cb0 &placed = elements[i];
        Frame01435930 &next = *placed.frame; /* read once (0x1122cf5) */
        next.position = placed.unknown50.unknown0;
        next.rotation = placed.unknown50.unknown10.xyzw;
    }
    FUN_014362f0(1);
}

/* derived name: the middle of the track's link (0x11158c5 to 0x1115b92). INFERRED as a function of the
 * track's: it reads its members alone. */
inline void Track016d5d38::placeLink()
{
    /* the mean of the link's two ends and of a point along the x axis of each */
    const int linked = current; /* derived name */
    Link01078df0 &link = links.at(linked);
    const Float4A far(link.second.unknown0); /* derived name */
    Float4A sum(link.first.unknown0);
    add(sum, far);
    /* derived name: one local, written twice (0x1115a9a, 0x1115b3e) */
    Float4A offset(-1.3913406f, 0.0f, 0.0f, 1.0f);
    FUN_0134b990(&link.first.unknown10.xyzw, &offset);
    sum.x = sum.x + offset.x + link.first.unknown0.x;
    sum.y = sum.y + offset.y + link.first.unknown0.y;
    sum.z = sum.z + offset.z + link.first.unknown0.z;
    const Frame016c1128 &second = links.at(linked).second;
    offset = Float4A(1.3913406f, 0.0f, 0.0f, 1.0f);
    FUN_0134b990(&second.unknown10.xyzw, &offset);
    sum.x = sum.x + offset.x + second.unknown0.x;
    sum.y = sum.y + offset.y + second.unknown0.y;
    sum.z = sum.z + offset.z + second.unknown0.z;
    link.vector.floats() = Float4A(sum.x * 0.25f, sum.y * 0.25f, sum.z * 0.25f, sum.w);
}

/* derived name: the mean of keys 2 to 6's points 5 along their y axes: two sites (0x1115c71 to 0x1115ef3; FUN_01152ef0's five calls,
 * 0x1153c89 to 0x1153e79). INFERRED as a function of the track's: it reads its members alone */
inline Float4A Track016d5d38::meanAbove() const
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    for (int i = 2; i < 7; ++i) {
        const Frame016c1128 &next = frames40.at(i);
        const AxisValue01353470 up = axisY(next.unknown10.xyzw);
        x = x + up.x * 5.0f + next.unknown0.x;
        y = y + up.y * 5.0f + next.unknown0.y;
        z = z + up.z * 5.0f + next.unknown0.z;
    }
    return Float4A(x * 0.2f, y * 0.2f, z * 0.2f, 0.0f);
}

/* derived name: the frame on the way from key 2 to key 6 and how far the keys between lie off it (its matrix from 0x1115bd6, its spreads to 0x1116304). INFERRED as a function of the
 * track's: it reads its members alone. */
inline void Track016d5d38::placeWay()
{
    /* a point on the way from key 2 to key 6, and there a rotation along that way, its up toward
     * the mean of the five keys' points 5 along their y axes */
    const Frame016c1128 &key = frames40.at(2);
    const Float4A &end = frames40.at(6).unknown0;
    const float wayX = end.x - key.unknown0.x;
    const float wayY = end.y - key.unknown0.y;
    const float wayZ = end.z - key.unknown0.z;
    const Float4A point(key.unknown0.x + wayX * 0.5f, key.unknown0.y + wayY * 0.5f,
                        key.unknown0.z + wayZ * 0.5f, key.unknown0.w);
    const Float4A mean(meanAbove());
    const Float4A up(mean.x - point.x, mean.y - point.y, mean.z - point.z, 0.0f);
    Vector4Loop rotation;
    look(rotation, up, Float4(wayX, wayY, wayZ, 0.0f), 1);
    frame140.unknown0 = point;
    frame140.unknown10.xyzw = rotation.floats();
    for (int i = 0; i < 4; ++i)
        spread1a8[i] = 0.0f;

    /* how far keys 3 to 5 lie off the straight way from key 2 to key 6, in the frame on that way and
     * scaled by the root of 2: the farthest to each side is kept */
    for (int i = 3; i < 6; ++i) {
        /* each point copied whole (0x1116105, 0x1116113, 0x1116121) */
        Float4A nearest, from, to;
        _mm_store_ps(&nearest.x, frames40.at(i).unknown0.vector());
        _mm_store_ps(&from.x, frames40.at(2).unknown0.vector());
        _mm_store_ps(&to.x, frames40.at(6).unknown0.vector());
        FUN_0113e080(&nearest, &from, &to);
        const Float4A &place = frames40.at(i).unknown0;
        Float4A away(place.x - nearest.x, place.y - nearest.y, place.z - nearest.z, place.w);
        const Float4A &local = *FUN_0135b050(&frame140.unknown10, &away);
        const float localY = local.y;
        const float localZ = local.z;
        if (fabsf(sqrtf(localY * localY + localZ * localZ)) > 1e-5f) {
            const float acrossZ = fabsf(localZ);
            const float acrossY = fabsf(localY);
            static const float D_5ad35b8 = sqrtf(2.0f);
            /* the side asked ahead of the two (0x11162ad, 0x11162b5) */
            const int sideZ = localZ >= 0.0f ? 3 : 2;
            const float farZ = D_5ad35b8 * acrossZ;
            const float farY = D_5ad35b8 * acrossY;
            if (farZ > spread1a8[sideZ])
                spread1a8[sideZ] = farZ;
            const int sideY = localY >= 0.0f ? 0 : 1;
            if (farY > spread1a8[sideY])
                spread1a8[sideY] = farY;
        }
    }
}

/* derived name: an angle past a limit let on softly toward an end; one of no size, or within the limit, stays. The size is asked
 * first and the limit second (0x1118827, 0x1118842), as where a direction is held inside its limits (func_010c30a0.cpp's and
 * func_012cef10.cpp's softened()) */
static inline float softened(float angle, float limit, float end)
{
    const float size = fabsf(angle);
    if (size > 1e-10f && size >= limit)
        return softLimit01403bc0(angle, limit, end);
    return angle;
}

/* derived name: the head's frame and the turn it asks of the track (0x11181cd to 0x11189d6). INFERRED as a function of the
 * track's: it reads its members alone. */
inline void Track016d5d38::turnHead()
{
    /* the head's frame at key 6, turned as the frame the gaze's source hangs on; in it the ways to the neck's two
     * ends, the way up counted for less than the way down */
    frame160.unknown0 = frames40.at(6).unknown0;
    frame160.unknown10.xyzw = look130->source0->frame1c8->unknown10.xyzw;
    /* each kept lane by lane out of the point handed back (0x1118290 to 0x11182cd, 0x1118403 to 0x1118442) */
    Float4A held160(
        static_cast<const Float4Data &>(pointWithin(frame160, neck138->frames240[0].unknown0)));
    const Frame016c1128 &source160 = *neck138->look1a0->source0->frame1c8;
    Float4A asked160(static_cast<const Float4Data &>(
        pointWithin(frame160, Float4A(placed(source160.unknown0, source160.unknown10.xyzw,
                                             neck138->frames240[2].unknown0.unaligned())))));
    held160.y = (held160.y >= 0.0f ? 0.2f : 0.4f) * held160.y;
    asked160.y = (asked160.y >= 0.0f ? 0.2f : 0.4f) * asked160.y;
    const float heldLength =
        sqrtf(held160.x * held160.x + held160.y * held160.y + held160.z * held160.z);
    const float askedLength =
        sqrtf(asked160.x * asked160.x + asked160.y * asked160.y + asked160.z * asked160.z);
    if (heldLength > 1e-10f) {
        const float scale = 1.0f / heldLength;
        held160.x = scale * held160.x;
        held160.y = scale * held160.y;
        held160.z = scale * held160.z;
    } else {
        held160 = Float4A(VECTOR_X);
    }
    if (askedLength > 1e-10f) {
        const float scale = 1.0f / askedLength;
        asked160.x = scale * asked160.x;
        asked160.y = scale * asked160.y;
        asked160.z = scale * asked160.z;
    } else {
        asked160 = held160; /* the held way as it stands (0x11185f3 to 0x11185fc) */
    }
    /* each turned where it stands, by a copy of the frame's rotation (0x1118623 to 0x1118675, 0x111867e to 0x11186bb) */
    Float4A heldTurn;
    heldTurn = frame160.unknown10.xyzw;
    turnInto0113f6f0(held160, heldTurn, held160);
    Float4A askedTurn;
    askedTurn = frame160.unknown10.xyzw;
    turnInto0113f6f0(asked160, askedTurn, asked160);
    Float4A between;
    FUN_01401f60(&between, &held160, asked160.unaligned());

    /* that turn held softly under the track's limits, its share of it taken, and the track's own turn led by it */
    makeWPositive(between);
    const float turnedBy160 = degreesOf(between.w) * 2.0f;
    if (turnedBy160 > 0.02f) {
        const float kept = softened(turnedBy160, unknown1a0, unknown1a4);
        Float4A scaled;
        FUN_013f33a0(&scaled, &between, kept * shares1b8->at(0).unknown0[1] / turnedBy160);
        between = scaled;
    }
    FUN_0113ef30(&unknown180.floats().unaligned(), &unknown190.floats().unaligned(), &between,
                 shares1b8->at(0).unknown0[2], source128->control->step);
}

/* derived name: the neck's frames 3 added up from a root (0x1116bab to 0x1116d02). INFERRED as a function of the neck's: it reads
 * its members and the root alone. */
inline void Object016d5cb0::placeFrom(const Frame016c1128 &root)
{
    Frame016c1128 placed(root);
    float placedX = placed.unknown0.x;
    float placedY = placed.unknown0.y;
    float placedZ = placed.unknown0.z;
    for (int i = 0; i < 7; ++i) {
        Float4A offset;
        offset = static_cast<const Float4Data &>(sets28.at(i).frames.at(3).unknown0);
        const Float4A &moved = *FUN_0134b990(&placed.unknown10.xyzw, &offset);
        placedX += moved.x;
        placedY += moved.y;
        placedZ += moved.z;
        placed.unknown0.x = placedX;
        placed.unknown0.y = placedY;
        placed.unknown0.z = placedZ;
        rotateBy(placed.unknown10.xyzw, sets28.at(i).frames.at(3).unknown10.xyzw);
    }
    frames240[0] = placed;
}

/* derived name: the same way along seven frames handed over (0x1116e79 to 0x1116feb) */
inline void Object016d5cb0::placeAlong(const Array01343a80<Frame016c1128> &steps,
                                       const Frame016c1128 &root)
{
    Frame016c1128 along(root);
    float alongX = along.unknown0.x;
    float alongY = along.unknown0.y;
    float alongZ = along.unknown0.z;
    for (int i = 0; i < 7; ++i) {
        Float4A offset(steps.at(i).unknown0);
        const Float4A &moved = *FUN_0134b990(&along.unknown10.xyzw, &offset);
        alongX += moved.x;
        alongY += moved.y;
        alongZ += moved.z;
        along.unknown0.x = alongX;
        along.unknown0.y = alongY;
        along.unknown0.z = alongZ;
        rotateBy(along.unknown10.xyzw, steps.at(i).unknown10.xyzw);
    }
    frames240[1] = along;
}

/* derived name: the neck's elements and its frames 3 at rest, from the parameters at +0x460 (0x11153b3 to 0x1115555) */
inline void Object016c1640::restNeck()
{
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    for (int i = 0; i < 7; ++i) {
        trackf40.elements.at(i).reach94 = unknown460->elementsa3f0[i].reach;
        trackf40.elements.at(i).unknowna0 = unknown460->elementsa3f0[i].unknown10;
        trackf40.elements.at(i).unknownb0 = unknown460->elementsa3f0[i].unknown20;
        trackf40.elements.at(i).unknownc0 = unknown460->elementsa3f0[i].unknown30;
        trackf40.elements.at(i).unknownd0 = unknown460->elementsa3f0[i].unknown50;
        trackf40.elements.at(i).unknown80 = unknown460->elementsa3f0[i].unknown80;
        trackf40.elements.at(i).unknown90 = unknown460->elementsa3f0[i].unknown90;
        trackf40.elements.at(i).unknowne0 = unknown460->elementsa3f0[i].unknown60;
        const Element011153d0 &from = unknown460->elementsa3f0[i];
        const float reach = from.reach;
        FUN_013439c0(&turn, &from.unknown10, &from.unknown20);
        Frame016c1128 &frame = trackf40.sets28.at(i).frames.at(3);
        frame.unknown0 = Float4A(reach, 0.0f, 0.0f, 1.0f);
        frame.unknown10.xyzw = turn;
    }
}

/* derived name: the gaze's frame, a little before and under the first of the two the tracks hang on (from 0x111701b on) */
inline Frame016c1128 Object016c1640::aimGaze(Frame016c1128 upright)
{
    /* where the neck's root looks: its x axis laid flat across the fade's up, or toward the fade's own
     * way where little of it is left; then kept near the way of the track's frame set upright */
    const Vector4 above(member470.unknown50.data());
    Frame016c1128 gaze; /* made behind the up is read (0x111703a, 0x1117043) */
    Float4A way(axisX(rig1a00.frames20[0].unknown10.xyzw));
    Float4A flat;
    FUN_0113e920(flat.unaligned(), way.unaligned(), lane(above.v, 0), lane(above.v, 1),
                 lane(above.v, 2));
    way = flat;
    const float flatLength = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
    if (flatLength > 0.35f) {
        const float scale = 1.0f / flatLength;
        way.x = scale * way.x;
        way.y = scale * way.y;
        way.z = scale * way.z;
    } else {
        way = weighted(member470.unknown40.floats(), way, minimum(flatLength, 0.35f) / 0.35f);
        const float scale = 1.0f / sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
        way.x = scale * way.x;
        way.y = scale * way.y;
        way.z = scale * way.z;
    }
    const Float4A upward(axisY(upright.unknown10.xyzw));
    Float4A swing;
    FUN_01401f60(&swing, &upward, above.floats().unaligned());
    rotateBy(swing, upright.unknown10.xyzw);
    const Float4A ahead(axisX(swing));
    Float4A toward;
    FUN_0113e970(&toward, &way.unaligned(), &ahead.unaligned(), 0.4f);
    /* derived names: the way in parts, held over the turn (0x1117507 to 0x1117561) and handed to its copy (0x11175c8,
     * 0x11175e3, 0x11175f5) */
    const float wayX = way.x;
    const float wayY = way.y;
    const float wayZ = way.z;
    const float off = degreesOf(toward.x * wayX + toward.y * wayY + toward.z * wayZ);
    if (off > 6.4f) {
        const float crossX = wayY * toward.z - wayZ * toward.y;
        const float crossY = wayZ * toward.x - wayX * toward.z;
        const float crossZ = wayX * toward.y - wayY * toward.x;
        const float scale = 1.0f / sqrtf(crossX * crossX + crossY * crossY + crossZ * crossZ);
        Float4A back;
        _mm_store_ps(&back.x, VECTOR_W.v);
        setTurn(back, Float4(scale * crossX, scale * crossY, scale * crossZ, 0.0f),
                (off + 6.4f) * 0.5f);
        Float4A held(wayX, wayY, wayZ, way.w);
        _mm_store_ps(&toward.x,
                     static_cast<const Float4Data &>(*FUN_0134b990(&back, &held)).vector());
    }
    Matrix010c25d0 gazeMatrix;
    if (FUN_00f52470(&gazeMatrix, &above.floats(), 0.0f, 0.0f, 0.0f, toward.x, toward.y, toward.z,
                     1)) {
        Vector4Loop facing;
        gazeMatrix.getRotation(facing);
        _mm_store_ps(&gaze.unknown10.xyzw.x, facing.vector());
    } else {
        gaze.unknown10.xyzw = Float4A(VECTOR_W);
    }

    /* the gaze's frame stands a little before and under the first of the two */
    static const Float4A D_5ad35d0(0.5f, -0.25f, 0.0f, 1.0f);
    Float4A before0(D_5ad35d0);
    const Float4A &placed0 = *FUN_0134b990(&gaze.unknown10.xyzw, &before0);
    const Float4A &root = rig1a00.frames20[0].unknown0;
    gaze.unknown0 = Float4A(placed0.x + root.x, placed0.y + root.y, placed0.z + root.z, root.w);
    return gaze;
}

/* derived name: a frame carried on by another in its own space, in place (0x1123181 to 0x1123209, 0x1123286 to 0x1123312,
 * 0x1123324 to 0x11233af) */
static inline void carryOn(Frame016c1128 &placed, const Frame016c1128 &local)
{
    Float4A point;
    point = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &point);
    const float x = point.x + placed.unknown0.x;
    const float y = point.y + placed.unknown0.y;
    const float z = point.z + placed.unknown0.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
}

/* derived name: the step of the bird's gaze: nothing while its control is at rest; the keys of the
 * neck and of the track behind it from the model's pose, the four tracks after them the same way, then
 * the neck's elements and seven frames from the parameters at +0x460 */
// NONMATCHING: written whole (0x1114f30 to 0x11249ff) and not equal: 63,890 of 64,207 bytes, 10,621 of 10,687 instructions. Open: at
// 0x111ea9a four of the half axes' shuffles stand in the outer loop, ours are all ahead of it; at 0x1121868 the base copies four lanes, ours has no
// such copy; at 0x1122bed the twist's product by its frame's weight is the last, ours multiplies the choice by it first.
void Object016c1640::FUN_01114f30()
{
    Object016d5e30 &fade = member470;
    if (fade.control->state == 0)
        return;
    fade.slot1();
    Array01343a80<Frame016c1128> frames;
    frames.resize(7);
    trackf40.takePoses(0);
    trackf40.copyFrames(1, 0);
    track1370.takePoses(0);
    track1370.copyFrames(1, 0);
    FUN_0141ec90(reinterpret_cast<Object0141ec90 *>(&track1540));
    FUN_0141ec90(reinterpret_cast<Object0141ec90 *>(&track1670));
    FUN_0141ee00(reinterpret_cast<Object0141ee00 *>(&track17a0));
    FUN_0141ee00(reinterpret_cast<Object0141ee00 *>(&track18d0));
    restNeck();
    for (int i = 0; i < 7; ++i) {
        const Element011153d0 &from = unknown460->elementsa3f0[i];
        const float reach = from.reach;
        frames.at(i) = Frame016c1128(Float4A(reach, 0.0f, 0.0f, 1.0f),
                                     product(from.unknown10, from.unknown40));
    }
    _mm_store_ps(&track1370.frame60.unknown0.x, member470.unknown20.v);
    _mm_store_ps(&track1370.frame60.unknown10.xyzw.x, member470.unknown30.v);
    track1370.rig = &rig1a00;
    for (unsigned i = 0; i < track1370.count; ++i)
        track1370.values80.at(i) = length(track1370.sets28.at(i).frames.at(0).unknown0);
    track1370.FUN_01432050(track1370.frame60, 0);
    track1370.scale = track1370.values80.at(3) + track1370.values80.at(4) +
                      track1370.values80.at(5) + track1370.values80.at(6);
    track1370.unknowncc =
        track1370.unknowne8 < 1e-5f ? 1.0f : track1370.scale / track1370.unknowne8;
    track1370.links.at(track1370.current).first = track1370.frames40.at(6);
    track1370.links.at(track1370.current).second = track1370.frames40.at(2);
    /* its place lessened in a frame of its own, the rest of it copied in one piece (0x1115959 to 0x11159af) */
    const Frame016c1128 &linked = track1370.links.at(track1370.current).second; /* derived name */
    track1370.framef0 = underParent(offsetFrom(track1370.frames40.at(0), linked), linked);

    track1370.placeLink();
    track1370.placeWay();

    /* the two frames the four tracks behind the neck hang on: keys 6 and 0 of the track */
    rig1a00.frames20[0] = track1370.frames40.at(6);
    rig1a00.frames20[1] = track1370.frames40.at(0);
    track1540.poseUnder(rig1a00.frames20[0]);
    track1670.poseUnder(rig1a00.frames20[0]);
    track17a0.poseUnder(rig1a00.frames20[1]);
    track18d0.poseUnder(rig1a00.frames20[1]);
    rig1a00.set.frames.at(0) = track1540.frames40.at(4);
    rig1a00.set.frames.at(1) = track1670.frames40.at(4);
    rig1a00.set.frames.at(2) = track17a0.frames40.at(4);
    rig1a00.set.frames.at(3) = track18d0.frames40.at(4);

    /* the neck's keys under the first of the two, then what its frames 3 add up to from there */
    trackf40.FUN_013e7660(rig1a00.frames20[0]);
    trackf40.FUN_013e7a70(&rig1a00.frames20[0], 0);
    trackf40.frames240[3] = trackf40.frames40.at(6);
    trackf40.placeFrom(rig1a00.frames20[0]);

    /* that frame in the space of the frame the gaze's source hangs on */
    if (member470.restarted) {
        const Frame016c1128 &source = *trackf40.look1a0->source0->frame1c8; /* derived name */
        const Float4A turn(trackf40.frames240[0].unknown10.xyzw);           /* derived name */
        /* w and the rotation stored ahead of the three differences (0x1116d62 to 0x1116db9) */
        trackf40.frames240[2] = underParent(
            offsetFrom(
                Frame016c1128(static_cast<const Float4Data &>(trackf40.frames240[0].unknown0),
                              static_cast<const Float4Data &>(turn)),
                source),
            source);
    }

    trackf40.placeAlong(frames, rig1a00.frames20[0]);

    const Frame016c1128 gaze = aimGaze(track1370.frame140);
    unknownf20 = gaze.unknown0.vector();
    unknownf30 = gaze.unknown10.xyzw.vector();

    /* what is looked at, out of the space of the frame the gaze's source hangs on */
    if (member470.unknownc4) {
        const Frame016c1128 &above1c8 = *trackf40.look1a0->source0->frame1c8;
        Float4A goal;
        goal = static_cast<const Float4Data &>(trackf40.frames240[2].unknown0);
        FUN_0134b990(&above1c8.unknown10.xyzw, &goal);
        goal.x = above1c8.unknown0.x + goal.x;
        goal.y = above1c8.unknown0.y + goal.y;
        goal.z = above1c8.unknown0.z + goal.z;
        gaze650.look.unknown10.floats().set(goal.x, goal.y, goal.z, goal.w);
        FUN_0141f490(&gaze650);
    }

    /* how much of its share each of the neck's seven elements has: none while the source asks for that; else drawn
     * to what the look's first point and the three behind it ask for, each by the turn from the way before it, the
     * last element's first */
    if (gaze650.look.source0->unknowncc[0]) {
        for (int i = 0; i < 7; ++i)
            valuesf08.at(i).share = 0.0f;
    } else {
        Array01343a80<float> targets;
        targets.setSizeOwned(7);
        const Float4A from(gaze650.look.source0->frame1c8->unknown0);
        Float4A way0 = directionTo(from, gaze650.look.unknown20);
        float turns[3];
        for (int i = 0; i < 3; ++i) {
            const Float4A ahead0 = directionTo(from, gaze650.points7c0[i]);
            turns[i] = std::max(degreesOf(dotProductXYZ(way0, ahead0)) - 0.5f, 0.0f);
            way0 = ahead0;
        }
        targets.at(6) = 0.0f;
        for (int i = 0; i < 3; ++i) {
            targets.at(5 - 2 * i) = targets.at(6 - 2 * i) + turns[i] * 0.5f;
            targets.at(4 - 2 * i) = targets.at(5 - 2 * i) + turns[i] * 0.5f;
        }
        /* the degrees at which each element has all of its share (0x1117e03 to 0x1117f41) */
        static const float FULL_TURNS[7] = {0.5f, 2.5f, 3.5f, 4.0f, 4.5f, 5.0f, 20.0f};
        Array01343a80<float> shares;
        shares.setSizeOwned(7);
        for (int i = 0; i < 7; ++i) {
            targets.at(i) = clamp0113f6f0(targets.at(i), 0.0f, FULL_TURNS[i]) / FULL_TURNS[i];
            shares.at(i) = valuesf08.at(i).share;
        }
        FUN_0113f570(&shares, &targets, 4.0f, gaze650.look.source0->control->step);
        for (int i = 0; i < 7; ++i)
            valuesf08.at(i).share = shares.at(i);
    }
    gaze650.unknown790 = turnedBy(gaze650.unknown740.floats(), gaze650.unknown790.unaligned());

    /* the two frames and the four of the tracks as this step has them */
    rig1a60.frames20[0] = rig1a00.frames20[0];
    rig1a60.frames20[1] = rig1a00.frames20[1];
    rig1a60.set.frames = rig1a00.set.frames;

    track1370.turnHead();

    /* the two frames the posed neck hangs on, and what is looked at as the source's frame has it */
    rig1a60.frames20[0] = track1370.frames40.at(6);
    rig1a60.frames20[1] = track1370.frames40.at(0);
    Frame016c1128 asked;
    place(asked, *trackf40.look1a0->source0->frame1c8, trackf40.frames240[2]);

    /* the two shares: what the instance's state leaves of them */
    float headShare = member470.owner->unknown460->unknown4 == 34 ? 0.0f : 1.0f;
    float neckShare;
    if (member470.owner->unknown460->unknown2c) {
        neckShare = member470.owner->command1ac0.unknown13f0 < 0.6f ? 0.0f : 1.0f;
        const int flags = member470.owner->unknown1c0[0];
        if (flags & 0x40000)
            neckShare = 0.0f;
        if (!(flags & 0x20000)) {
            if (const Object016a8430 *const condor =
                    static_cast<const Object016a8430 *>(member470.owner->componentd8)) {
                static const Name D_5ad3b60(D_15ca420, false);
                if (condor->name728 == D_5ad3b60) {
                    member470.owner->unknown30c = clampTo(member470.owner->unknown30c, 0.0f, 1.0f);
                    const float least = member470.owner->unknown30c; /* derived name */
                    neckShare = neckShare > least ? neckShare : least;
                }
            }
        }
    } else {
        neckShare = 1.0f;
    }

    /* in some states the neck's is what is left of the turns on the ground from the head's way back to the neck's root
     * and from there to what is asked for */
    if (gazeKindOf(member470.owner->unknown460->unknown4) == 1 &&
        !member470.owner->unknown460->unknown2c && !(member470.owner->unknown1c0[0] & 0x8000)) {
        const Float4A behind160(axisX(track1370.frame160.unknown10.xyzw));
        const Float4A backWay = normalized(Float4A(-behind160.x, 0.0f, -behind160.z, behind160.w));
        const Float4A rootAxis(axisX(rig1a60.frames20[0].unknown10.xyzw));
        const Float4A rootWay = normalized(Float4A(rootAxis.x, 0.0f, rootAxis.z, rootAxis.w));
        const Float4A askedAxis(axisX(asked.unknown10.xyzw));
        const Float4A askedWay = normalized(Float4A(askedAxis.x, 0.0f, askedAxis.z, askedAxis.w));
        neckShare = 1.0f;
        if (!vanishes(askedWay) && !vanishes(rootWay) && !vanishes(backWay))
            neckShare =
                (clampBetween(askedWay.x * rootWay.x + askedWay.y * rootWay.y +
                                  askedWay.z * rootWay.z,
                              -0.5f, 0.5f) +
                 0.5f) *
                (clampBetween(rootWay.x * backWay.x + rootWay.y * backWay.y + rootWay.z * backWay.z,
                              -0.5f, 0.5f) +
                 0.5f);
    }

    /* what the parameters leave of them (the table at 0x155c4b4), the first of the two read once ahead of it (0x11192e1) */
    const Object0112cbb2 &ratios = *member470.owner->unknown460;
    const float ratio = ratios.unknown1d90; /* derived name */
    switch (member470.owner->unknown310[2]) {
    case 1:
        if (ratio < 1e-10f)
            headShare = 0.0f;
        break;
    case 2:
        if (ratio < 1e-10f) {
            neckShare = 0.0f;
            headShare = 0.0f;
        }
        break;
    case 3:
        headShare *= ratio;
        break;
    case 4:
        headShare *= ratio;
        neckShare *= ratios.unknown1dc8;
        break;
    }
    FUN_0113d640(&member470.unknown1d0, headShare, 6.5f, member470.control->step, 0.001f);
    FUN_0113d640(&member470.unknown1d4, neckShare, 6.5f, member470.control->step, 0.001f);

    /* the neck posed from the first of the two frames: by its own steps, or by the head's command; its slots are called
     * through the object (0x11193aa, 0x11194c8) */
    Object016d5cb0 &neck = trackf40;
    neck.FUN_013e7660(rig1a60.frames20[0]);
    if (!(baseParamOf(*this)->ctrlFlags & 1)) {
        neck.frame1c0 = neck.frame60;
        neck.placeRoot();
        if (neck.source198->unknownc4)
            neck.FUN_014270b0();
        neck.FUN_01428de0();
        neck.FUN_0142c5b0();
        const Float4A &colour = debugColor(4);
        neck.FUN_001af750(Float4A(colour.x, colour.y, colour.z, 1.0f),
                          member470.owner->unknown194 == 1 && (member470.owner->unknown1c0[5] & 2),
                          0.15f);
    } else {
        command1ac0.unknown8 = this;
        command1ac0.FUN_0112bcd0(member470.control->step);
        command1ac0.drawToAsked();

        /* the root's place as above, from the frame the neck was posed from (0x111cfc6 to 0x111d0d4) */
        neck.frame1c0 = neck.frame60;
        neck.placeRoot();
        if (neck.source198->unknownc4)
            neck.FUN_014270b0();
        neck.FUN_01428de0();
        neck.FUN_0142c5b0();
        command1ac0.poseToAsked();
    }

    /* from here on both ways are one (0x1119720, 0x111d6c2) */
    neck.stepReach();
    neck.stepDrawnBack();

    /* the neck put under the track's last frame, and its root's place taken again (0x1120ef9 to 0x1120fd3) */
    neck.FUN_013e7660(track1370.frames40.at(6));
    neck.placeRoot();
    neck.bendToHeld();
    neck.drawToPose5();
    neck.FUN_001af750(solid(debugColor(9)),
                      member470.owner->unknown194 == 1 && (member470.owner->unknown1c0[5] & 2),
                      0.15f);
    if (unknown1c0[0] & 0x20) {
        neck.measureBend();
        neck.frames240[3] = neck.frames40.at(6);
        neck.FUN_001af750(solid(debugColor(0)),
                          member470.owner->unknown194 == 1 && (member470.owner->unknown1c0[5] & 2),
                          0.15f);
    }

    /* while the gaze comes in or goes out: the neck and the track behind it drawn back toward the model's pose, and the
     * two frames the four limbs hang on made again from the source's own along the track's keys (0x1122eb3 to 0x11233fa).
     * The time is held against 1 twice, below it and not from it on (0x1122ec4, 0x1122f69) */
    if (member470.time < 1.0f)
        trackf40.drawBack(1, 0, member470.value);
    if (!(member470.time >= 1.0f)) {
        const float share = member470.control->state == 2
                                ? easeInOutSine(clamp0113f6f0(member470.time, 0.0f, 0.65f) / 0.65f)
                                : member470.time;
        track1370.drawBack(1, 0, share);
        Frame016c1128 head(member470.unknown20.floats(), member470.unknown30.floats());
        for (int i = 1; i < 7; ++i)
            carryOn(head, track1370.sets28.at(i).frames.at(1));
        rig1a60.frames20[0] = head;
        Frame016c1128 root(member470.unknown20.floats(), member470.unknown30.floats());
        carryOn(root, track1370.sets28.at(1).frames.at(1));
        carryOn(root, track1370.sets28.at(0).frames.at(1));
        rig1a60.frames20[1] = root;
    }

    /* the four limbs, two under each of the two frames, each to its own end */
    track1540.poseBetween(rig1a60.frames20[0], rig1a60.set.frames.at(0));
    track1540.reachEnd();
    track1670.poseBetween(rig1a60.frames20[0], rig1a60.set.frames.at(1));
    track1670.reachEnd();
    track17a0.poseBetween(rig1a60.frames20[1], rig1a60.set.frames.at(2));
    track17a0.reachEnd();
    track18d0.poseBetween(rig1a60.frames20[1], rig1a60.set.frames.at(3));
    track18d0.reachEnd();

    /* the model posed from the six tracks (0x112419a to 0x11248bf) */
    trackf40.givePoses(1);
    track1370.givePoses(1);
    track1540.givePoses(1);
    track1670.givePoses(1);
    track17a0.givePoses(1);
    track18d0.givePoses(1);

    /* what the gaze came to, left for the two others to read (0x11248c5 to 0x1124994) */
    if (member470.unknownc4 == 1) {
        unknown460->unknown2124 = member470.unknownc8 * member470.unknownc8;
        unknown460->unknown2110 = gaze650.look.unknown20;
        unknown460->unknown212c = gaze650.look.unknownfc.x < 1.0f ? gaze650.look.unknownfc.x : 1.0f;
        unknown460->unknown2130 = gaze650.reach.unknown88;
        holder->setGazeIsRoughComplete(trackf40.unknown398);
        holder->setGazeIsComplete(trackf40.unknown394);
        holder->setGazeNeckSide(gaze650.unknown888);
        holder->setSignal_isAvoiding(trackf40.unknown410[2] > 0.575f);
    }
}
