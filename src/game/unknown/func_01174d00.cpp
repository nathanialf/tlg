/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016c17c0.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_rotation.h"
#include "tlg_game_reach013ff4e0.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_object014068b0.h"

/* derived names: FUN_01174d00 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad4c60(D_15cb5dd, false);
Name D_5ad4c64(D_15cb5e6, false);

/* derived name: slot 0 of Object016d6178, its key function (Object016d56e8's
 * form, func_0108cf60.cpp): the base holds one body for it and 64 other
 * slots (FUN_013e7660, leaf_013e7660.cpp), so this definition is not a row;
 * it makes the unit emit the class's vtable, which the link stage merges
 * with the identical one of Track016d6178 (tlg_game_object016c17c0.h) */
void Object016d6178::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* derived name: a joint bent toward another's x axis: the third joint's x
 * axis seen from the inverse of its rotation (w not negative), added to this
 * file's VECTOR_X and made unit length (VECTOR_X when too short); its cross
 * product with VECTOR_Z scaled by the record's float is a turn about z of
 * VECTOR_W, which, made unit length, is the first joint's rotation
 * (FUN_0116ef40 runs the sixteen elements; FUN_00fe1740, func_00fe12e0.cpp,
 * is its copy) */
void FUN_01174f80(Element016c17c0 *self) /* derived name */
{
    Float4A rotation;
    Float4A axis;
    rotation = VECTOR_W.floats();
    rotation = self->owner->entryRotation(self->joints[2]);
    makeWPositive(rotation);
    rotation = Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w);
    axis = Float4(VECTOR_X);
    FUN_0134b990(&rotation, &axis);
    const Float4Data x = VECTOR_X.data();
    const float sumX = x.x + axis.x;
    const float sumY = x.y + axis.y;
    const float sumZ = x.z + axis.z;
    axis.x = sumX;
    axis.y = sumY;
    axis.z = sumZ;
    const float lengthSquared = sumX * sumX + sumY * sumY + sumZ * sumZ;
    if (fabsf(lengthSquared) > 1e-10f) {
        const float scale = lengthSquared >= 1e-30f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
        axis.x *= scale;
        axis.y *= scale;
        axis.z *= scale;
    } else {
        axis = x;
    }
    const Float4A across = crossProduct(axis, VECTOR_Z);
    const Float4A &bent =
        turnedAbout(VECTOR_W, 2, across.x * self->unknown20, across.y * self->unknown20);
    Entry00c14000 *entries = self->owner->poses;
    entries[self->joints[0]].transform.rotation.xyzw = normalizedRotation(bent);
}

/* FUN_01446a80: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6178::Object016d6178(unsigned count) : model(0), count(count)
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

/* FUN_01446550: the vtable of Object01446550 merges with Object016d6130's,
 * emitted here through its key function FUN_01448740, so the one address is
 * formed once. The four sets are written one by one: as a loop of four 3.7.1
 * keeps the loop (815 bytes), the base has four copies. Equal in a module
 * with leaf_0139e0d0.cpp (the thread's heap index), func_0108cf60.cpp and
 * leaf_013e71b0.cpp (the two resizes it calls). */
Object01446550::Object01446550()
{
    sets170.resize(4);
    unknown160[0] = -1;
    sets170.at(0).frames.resize(3);
    unknown160[1] = -1;
    sets170.at(1).frames.resize(3);
    unknown160[2] = -1;
    sets170.at(2).frames.resize(3);
    unknown160[3] = -1;
    sets170.at(3).frames.resize(3);
}

/* derived name: slot 3 of the vtable at 0x16d6130 (FUN_01404480's shape,
 * func_0108cf60.cpp), the class's key function: the model kept at +0x8 and
 * the int at +0x9c, every frame set made `count` frames long with this file's
 * VECTOR_W (the body of FUN_013e5560 in line here), then each of the five
 * vector sets made `count` vectors long, zero, and every vector set to one */
void Object016d6130::FUN_01448740(FadeModel013d4610 *model, int value, unsigned count)
{
    this->model = model;
    unknown9c = value;
    for (unsigned i = 0; i < this->count; ++i)
        sets28.at(i).frames.resize(count);
    for (int i = 0; i < 5; ++i) {
        vectorSets.at(i).vectors.resize(count);
        for (unsigned k = 0; k < count; ++k)
            vectorSets.at(i).vectors.at(k) = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

/* derived name: slot 4 of the vtable at 0x16d6130 (FUN_01404660's shape,
 * func_0108cf60.cpp): for each of the five poses, the frame of the frame set
 * and the vector of the vector set at `frame` take the model's pose: its
 * position and its rotation turned to w not negative, then its vector at
 * +0x20 */
void Object016d6130::FUN_01447300(int frame)
{
    for (int i = 0; i < 5; ++i) {
        takePose(sets28.at(i).frames.at(frame), *model, values10.at(i));
        vectorSets.at(i).vectors.at(frame).floats() = model->pose(values10.at(i)).scale;
    }
}

/* slot 6: the frame `frame` of each of the five poses' frame sets made the
 * one between its frames `from` and `to` at the fraction, and the vector
 * `frame` of its vector set the same mix of the two */
// NONMATCHING: 104/167 at 805 bytes for 801 (round 1693E, 1 compile; 95/167 before): the five unrolled
// calls, the frame copies, the weights' splats (the fraction's first) and each mix's add (the fraction's
// product first) are the base's, and the entry's vector half since the remainder is taken before the
// splats (the base loads 1.0 before it splats the fraction, 0x1448ac6). Left: FUN_014047f0's residual
// (func_0108cf60.cpp's note: the frame's model, then `from` and `to` in rbx and r15).
// Round 2162F: the frame between is a position and a rotation left unset (JointFrame013eb0a0) and the target bound
// before the call: 141 of 167 aligned at 810 bytes for 801, two compiles. One cause left: the base has `from` in rbx
// and `to` in r15 over the first call, this build `from` in r15 and `to` in a slot with rbx idle until the second
// frame block (its three slots move with it). Not the order the three indices are widened in: with the weights made
// in the loop `frame` is widened before the first splat as the base's (0x1448ad4) and the slot stays.
void Object016d6130::FUN_01448aa0(int frame, int from, int to, float fraction)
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

/* derived names: the second frame of a joint of the second set laid at its
 * first frame's position, turned by half the turn that takes the second
 * frame of the first set's pose back to its first (the rotation halfway
 * between the two by the second's conjugate), and handed back. The unit's
 * own function: rax is not set at the `ret` (0x1449151), the link having
 * dropped the hidden pointer's sret from a local function (cookbook
 * 1713E-4); its four callers are in FUN_01447490. */
// NONMATCHING: 182/190 at the base's 921 bytes (round 2160F, six compiles with its caller's three): every
// instruction in its place, three registers apart in the slerp's first dot product (0x1448e21 to 0x1448e85): the
// second rotation's z and w in xmm4 and xmm5 and x + y's sum in xmm3 in the base, xmm5, xmm3 and xmm4 here.
static Frame016c1128 FUN_01448dd0(Object01446550 *self, int pose, int joint) /* derived name */
{
    const Float4A rest(self->poseFrame(pose, 1).unknown10.xyzw);
    const Quaternion from(self->poseFrame(pose, 0).unknown10);
    const Quaternion to(self->poseFrame(pose, 1).unknown10);
    Float4A own;
    own = self->jointFrame(joint, 0).unknown10.xyzw;
    Quaternion turn(slerp(from.xyzw, to.xyzw, 0.5f));
    turn.xyzw = product(Float4A(-rest.x, -rest.y, -rest.z, rest.w), turn.xyzw);
    const Float4A rotation = product(turn.xyzw, own);
    self->jointFrame(joint, 1).unknown0 = self->jointFrame(joint, 0).unknown0;
    self->jointFrame(joint, 1).unknown10.xyzw = rotation;
    return self->jointFrame(joint, 1);
}

/* derived name: the vector with its part along the unit normal taken away
 * (leaf_011752b0.cpp) */
void FUN_011752b0(Float4A &out, const Float4A &v, float nx, float ny, float nz);

/* derived name: a value held between two others */
static inline float clamp(float value, float low, float high) /* derived name */
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: the arc cosine in degrees, its argument held in -1 to 1 */
static inline float arcCosine(float cosine) /* derived name */
{
    return acosf(clamp(cosine, -1.0f, 1.0f)) * 57.295776f;
}

/* derived name: a direction laid into the plane of a normal and made a unit
 * vector; the direction itself when nothing of it is left */
static inline Float4A inPlane(const Float4A &direction, const Float4A &normal) /* derived name */
{
    Float4A r;
    FUN_011752b0(r, direction, normal.x, normal.y, normal.z);
    const float length = sqrtf(r.x * r.x + r.y * r.y + r.z * r.z);
    if (length < 1e-10f) {
        r = direction;
    } else {
        const float scale = 1.0f / length;
        const float x = scale * r.x, y = scale * r.y, z = scale * r.z;
        r.x = x;
        r.y = y;
        r.z = z;
    }
    return r;
}

/* derived name: the turn from one direction to another (leaf_01401f60.cpp) */
static inline void turnBetween(Float4A &turn, const Float4A &from,
                               const Float4A &to) /* derived name */
{
    FUN_01401f60(&turn, &from, to.unaligned());
}

/* derived name: the angle from one unit vector to another in degrees,
 * negative when their turn is against the axis; zero when they lie along
 * one line */
static inline float signedAngle(const Float4A &from, const Float4A &to, const Float4A &axis)
{
    const float angle = arcCosine(from.x * to.x + from.y * to.y + from.z * to.z);
    const float x = to.z * from.y - from.z * to.y;
    const float y = from.z * to.x - to.z * from.x;
    const float z = to.y * from.x - from.y * to.x;
    if (lengthSquared(x, y, z) < 1e-10f)
        return 0.0f;
    return x * axis.x + y * axis.y + z * axis.z < 0.0f ? -angle : angle;
}

/* derived names: FUN_01447490: the four joints of the second set laid from
 * the first set's poses, the first and the third held back where they bend
 * past the plane of their own y axis: each turned part of the way into it,
 * by the model's weight, no further than the model's limit in degrees; the
 * third's weight falls away as its bend from the x axis straightens. The
 * two halves are the same steps under the same names, each in a block of its
 * own: the base gives the frame, both rotations and the direction one slot
 * for the two (-0x60 to -0x90), and each half's by-value results their own
 * (-0xb0 to -0x100, -0x110 to -0x160). */
void Object01446550::FUN_01447490()
{
    {
        Frame016c1128 frame = FUN_01448dd0(this, 1, 0);
        Quaternion start, end;
        FUN_013439c0(&start.xyzw, &sets28.at(1).frames.at(0).unknown10.xyzw,
                     &sets170.at(0).frames.at(0).unknown10.xyzw);
        FUN_013439c0(&end.xyzw, &sets28.at(1).frames.at(1).unknown10.xyzw, &frame.unknown10.xyzw);
        const AxisValue01353470 normal = axisY(start.xyzw);
        const AxisValue01353470 front = axisZ(start.xyzw);
        const Float4A along(axisX(end.xyzw));
        const Float4A flat = inPlane(along, normal);
        const float angle = signedAngle(along, flat, front);
        if (angle > 0.0f) {
            float weight = model->unknown1c0;
            if (weight * angle > model->unknown1c4)
                weight = model->unknown1c4 / angle;
            Float4A turn;
            turnBetween(turn, along, flat);
            turn = scaledTurn(turn, weight);
            end.xyzw = product(turn, end.xyzw);
            const Float4A &rest = sets28.at(1).frames.at(1).unknown10.xyzw;
            frame.unknown10.xyzw = product(Float4A(-rest.x, -rest.y, -rest.z, rest.w), end.xyzw);
        }
        Frame016c1128 &laid = sets170.at(0).frames.at(2);
        laid.unknown0 = frame.unknown0;
        laid.unknown10.xyzw = frame.unknown10.xyzw;
        sets170.at(1).frames.at(2) = FUN_01448dd0(this, 2, 1);
    }
    {
        Frame016c1128 frame = FUN_01448dd0(this, 3, 2);
        Quaternion start, end;
        FUN_013439c0(&start.xyzw, &sets28.at(3).frames.at(0).unknown10.xyzw,
                     &sets170.at(2).frames.at(0).unknown10.xyzw);
        FUN_013439c0(&end.xyzw, &sets28.at(3).frames.at(1).unknown10.xyzw, &frame.unknown10.xyzw);
        const AxisValue01353470 normal = axisY(start.xyzw);
        const AxisValue01353470 front = axisZ(start.xyzw);
        const Float4A along(axisX(end.xyzw));
        const Float4A flat = inPlane(along, normal);
        const float angle = signedAngle(along, flat, front);
        if (angle > 0.0f) {
            float weight = model->unknown1c8;
            const float before = axisX(sets28.at(3).frames.at(0).unknown10.xyzw).x;
            const float now = axisX(sets28.at(3).frames.at(1).unknown10.xyzw).x;
            const float whole = arcCosine(-before);
            const float bend = arcCosine(-now) / whole;
            weight *= (clamp(bend, 0.4f, 0.75f) - 0.4f) / 0.35f;
            if (weight * angle > model->unknown1cc)
                weight = model->unknown1cc / angle;
            Float4A turn;
            turnBetween(turn, along, flat);
            turn = scaledTurn(turn, weight);
            end.xyzw = product(turn, end.xyzw);
            const Float4A &rest = sets28.at(3).frames.at(1).unknown10.xyzw;
            frame.unknown10.xyzw = product(Float4A(-rest.x, -rest.y, -rest.z, rest.w), end.xyzw);
        }
        Frame016c1128 &laid = sets170.at(2).frames.at(2);
        laid.unknown0 = frame.unknown0;
        laid.unknown10.xyzw = frame.unknown10.xyzw;
        sets170.at(3).frames.at(2) = FUN_01448dd0(this, 4, 3);
    }
}

/* derived name: the name the object is made under */
extern const char D_15c8089[20];

/* derived name: the complete constructor (called by the creator
 * FUN_01166a20): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the members, then the name set and the
 * pointers after it cleared (Object016c0ce0's form, func_0101dcc0.cpp) */
Object016c17c0::Object016c17c0(const Name &name)
    : Object00c1b7f0(name), unknown194(), _WingMid_ArmUp_FixRatio(0.75f),
      _WingMid_ArmUp_AngleLimit(25.0f), _WingMid_Hand_FixRatio(0.5f),
      _WingMid_Hand_AngleLimit(20.0f), DisableFlag(0), Disp2D(0), Disp3D(0)
{
    for (int i = 0; i < 4; ++i)
        slotsb80[i].reset();
    unknown1e0 = false;
    unknown1e4 = -1;
    unknown1e8 = -1;
    active1ec = 0;
    unknown1f0 = 0;
    name1dc = Name(D_15c8089, false);
    registry = 0;
    unknown210 = 0;
    unknown218 = 0;
}
