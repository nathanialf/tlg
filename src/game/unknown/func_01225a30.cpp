/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016c2098.h"
#include "tlg_game_object016d6a90.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_aim010c25d0.h"
#include "tlg_game_rig00ca30a0.h"
#include "tlg_game_constraint.h"
#include "tlg_game_object016d1b90.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_unit_x.h"

/* derived names: FUN_01225a30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c9538[11];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad7910(D_15cb5dd, false);
Name D_5ad7914(D_15cb5e6, false);
Name D_5ad7790(D_15c9538, false);

/* FUN_01478c90 */
template void Array05943280<FadeEntry01225a30>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d6a90::slot2()
{
    state = 1;
    FadeTarget013d2490 *target = owner->target;
    for (int i = 0; i < target->count; ++i) {
        FadeEntry013d2490 &entry = entries.at(i);
        entry.unknown50 = model->poses[target->unknown28[i]].transform.rotation.xyzw;
        makeWPositive(entry.unknown50);
        setLanes(entry.unknown60, VECTOR_W);
    }
}

/* derived name: this file's copy of FUN_013d2570 (func_00f509e0.cpp) */
void Object016d6a90::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_01478dc0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d6ad8 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_01479d90 */
class Object016d6ad8 : public FadeRig013d1440 /* derived name */
{
  public:
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d6ad8();

    int unknown48; /* +0x48: zero from the constructor, after the vptr (inlined into FUN_0121a680 here) */
};

/* FUN_01479f50 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_01479f40): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d6ad8::~Object016d6ad8()
{
    for (unsigned i = 0; i < elements.size(); ++i) {
        if (elements.at(i)) {
            delete elements.at(i);
            elements.at(i) = 0;
        }
    }
    elements.clear();
}

/* derived name: this file's copy of FUN_013d1440 (func_00f509e0.cpp) */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 360 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_01479d90(Object016d6ad8 *self) /* derived name */
{
    FadeTarget013d2490 *target = self->target;
    for (int i = 0; i < target->count; ++i) {
        FadeTargetEntry013d2490 &entry = target->entries[i];
        FadeModel013d4610 *model = self->model;
        const int index = target->unknown28[i];
        model->FUN_013ce2d0(&entry.unknown50.unknown0, index, model->poses);
        model->FUN_013ce660(&entry.unknown50.unknown10, index, model->poses);
        takePose(entry.unknown70, *self->model, target->unknown28[i]);
    }
}

/* derived name: the work slot 4 of each class derived from Object016ca810
 * begins with (leaf_01223180.cpp) */
void FUN_012231b0(Object016ca810 *self, int, u64); /* derived name */

/* derived names: three more of the eight classes over Object016ca810
 * (vtables 0x16c2258, 0x16c22f8 and 0x16c2348, made by FUN_0121a680), each
 * giving slot 4 and nothing else: after the shared work for its kind, the
 * fade entry of that kind takes the rotation of the element of that kind
 * (a copy of it first, `vmovaps [rbp-0x40], xmm0`, read back after the
 * entries are), the entry's flag 1 is set and the object's word at +0x6c.
 * They are in this file for its VECTOR_W (0x5ad7780), which the value made
 * when no element has the kind copies. */
class Object016c2258 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016c22f8 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016c2348 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_01224ff0 */
void Object016c2258::slot4()
{
    FUN_012231b0(this, 0, 5);
    Float4A rotation;
    rotation = valueOf(5).rotation;
    entries.at(5).unknown0.unknown10.xyzw = rotation;
    entries.at(5).unknown40 |= 1;
    unknown6c = 1;
}

/* FUN_01225470 */
void Object016c22f8::slot4()
{
    FUN_012231b0(this, 0, 17);
    Float4A rotation;
    rotation = valueOf(17).rotation;
    entries.at(17).unknown0.unknown10.xyzw = rotation;
    entries.at(17).unknown40 |= 1;
    unknown6c = 1;
}

/* FUN_012255c0 */
void Object016c2348::slot4()
{
    FUN_012231b0(this, 0, 18);
    Float4A rotation;
    rotation = valueOf(18).rotation;
    entries.at(18).unknown0.unknown10.xyzw = rotation;
    entries.at(18).unknown40 |= 1;
    unknown6c = 1;
}

/* derived name: a fourth of the eight (vtable 0x16c22a8): its slot 4 does
 * the shared work for kind 6, then gives the entries of kinds 8, 7 and 6
 * the rotations of their elements, in that order */
class Object016c22a8 : public Object016ca810 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_01225140 */
void Object016c22a8::slot4()
{
    FUN_012231b0(this, 0, 6);
    Float4A rotation8;
    rotation8 = valueOf(8).rotation;
    entries.at(8).unknown0.unknown10.xyzw = rotation8;
    entries.at(8).unknown40 |= 1;
    unknown6c = 1;
    Float4A rotation7;
    rotation7 = valueOf(7).rotation;
    entries.at(7).unknown0.unknown10.xyzw = rotation7;
    entries.at(7).unknown40 |= 1;
    unknown6c = 1;
    Float4A rotation6;
    rotation6 = valueOf(6).rotation;
    entries.at(6).unknown0.unknown10.xyzw = rotation6;
    entries.at(6).unknown40 |= 1;
    unknown6c = 1;
}

extern Type00503fb0 *D_5945c18; /* the type of Constraint (tlg_game_constraint.h) */

/* derived names: what FUN_01225d40 fills: a rotation at +0x30, two pairs
 * of floats each made a point (z 0, w 1) at +0x50 and +0x70, a float at
 * +0x84 */
struct Look01216580 { /* derived name */
    u8 unknown0[0x30];
    Float4A rotation; /* +0x30 */
    u8 unknown40[0x10];
    Float4A unknown50; /* +0x50 */
    u8 unknown60[0x10];
    Float4A unknown70; /* +0x70 */
    u8 unknown80[0x4];
    float unknown84; /* +0x84 */
};

/* FUN_01225d40: the rig node of the object named `name`, its Constraint
 * (D_5945c18's type) and that constraint's data, a ConstraintRagdoll: the
 * rotation looking from the origin to the twist axis with its up toward the
 * first plane axis (w 1 when they are too close), the two pairs of limits
 * and the cone's half angle copied out */
// NONMATCHING: 698 against 684 bytes in a probe with func_00503fb0.cpp (3 compiles): the node search, the
// component search and the look's reads are the base's. Left: the rotation. The base's then-arm keeps the
// picked lanes stored into the quaternion FUN_013cee80 wrote (at -0x90, the up's copy at -0xa0) and both arms
// meet with the four lanes in registers stored to +0x30 as dwords (the else-arm VECTOR_W's two qwords split, no
// stack store); here the rotation is one local copied whole (vmovaps). Lead: each arm assigns out->rotation
// itself (getRotation's quaternion passed to FUN_013cee80, the copy lane by lane). Also +0x78/+0x7c: the base
// stores 0 and 1.0f apart, here one qword. Round 1555C: the same bytes read through Constraint and
// ConstraintRagdoll's registered fields (planeAxis0, twistAxis0, the two limits, coneHalfAngle)
// Round 1776F: FUN_013cee80 takes the four-float vector (Vector4Loop); the call goes through getRotation, which
// holds one (the base's quaternion at -0x90, read whole after the call at 0x1225eb4) and hands its lanes to this
// function's Float4A one by one: 64/154, 675 bytes.
// Round 1778F: getRotation takes the class; the lanes cross here. Measured with the local and the member
// +0x30 on the class: the local becomes one vector (the else arm's four float lanes) and is stored whole,
// where the base keeps the four picks in the quaternion (0x1225f3b..0x1225f4d) and stores four dwords
// (0x1225f71..0x1225f83) joined with VECTOR_W's lanes as integers (0x1225f55..0x1225f6d): 51/154, not kept.
// The base's form needs the else arm to be the class's lane-wise copy of a constant typed on the class.
void FUN_01225d40(Look01216580 *out, Object016b9108 *object, const Name &name) /* derived name */
{
    Object016d2178 *rig = FUN_00ca30a0(object);
    Object016b85e0 *node = 0;
    for (unsigned i = 0; i < rig->rdNodes().size(); ++i) {
        if (rig->rdNodes().at(i).get()->name210.index == name.index) {
            node = rig->rdNodes().at(i).get();
            break;
        }
    }
    if (!node)
        return;
    Constraint *constraint = static_cast<Constraint *>(node->component(D_5945c18));
    if (!constraint)
        return;
    Object016d1b90 *ragdoll = static_cast<Object016d1b90 *>(constraint->data.get());
    if (!ragdoll)
        return;
    Float4A up;
    up = ragdoll->planeAxis0;
    const float x = ragdoll->twistAxis0.x;
    const float y = ragdoll->twistAxis0.y;
    const float z = ragdoll->twistAxis0.z;
    const Float4A second(ragdoll->planeAngleLimits[0], ragdoll->planeAngleLimits[1], 0.0f, 1.0f);
    const Float4A first(ragdoll->twistAngleLimits[0], ragdoll->twistAngleLimits[1], 0.0f, 1.0f);
    Matrix010c25d0 matrix;
    Float4A rotation;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, x, y, z, 2)) {
        Vector4Loop q;
        matrix.getRotation(q);
        rotation.set(q.v[0], q.v[1], q.v[2], q.v[3]);
    } else {
        rotation = VECTOR_W;
    }
    out->rotation = rotation;
    out->unknown50 = first;
    out->unknown70 = second;
    out->unknown84 = ragdoll->coneHalfAngle;
}

/* the name Object016c2098's constructor sets */
extern const char D_15c940f[14];

/* FUN_01215b10: the constructor of the registered soldierA_gaze_Instance
 * (0x7a0 bytes; its factory FUN_012159b0): the form of Object016bfba8's
 * (FUN_00f70e20, func_00f84b30.cpp) with this class's members: the part at
 * +0x340 with its own (tlg_game_object016c2098.h), the part at +0x540
 * (FUN_013d31a0), the five words at +0x780, then the body's clears, the
 * name from its string, the registry and the two pointers. */
Object016c2098::Object016c2098(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(0), unknown1dc(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1ec(1.0f), unknown1f0(1.0f), unknown1f4(1.0f, 1.0f, 1.0f, 1.0f), unknown204(1.0f),
      unknown210(), unknown330(_mm_setzero_ps()), unknown780(0.0f), unknown784(0), unknown788(-1),
      unknown78c(1), unknown790(0.0f)
{
    active274 = 0;
    unknown278 = 0;
    unknown268 = false;
    unknown26c = -1;
    unknown270 = -1;
    name264 = Name(D_15c940f, false);
    registry = 0;
    unknown298 = 0;
    unknown2a0 = 0;
}

/* derived name: the same text as FUN_00f54500 (func_00f509e0.cpp) over this
 * file's constants: a vector turned toward this file's VECTOR_X or away from
 * it by the curve of its angle from that axis. */
int FUN_01226f90(Float4A *vector, float (*curve)(float, float, float), float end,
                 float start) /* derived name */
{
    const Float4 forward(unitX());
    const float length =
        sqrtf(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    if (fabsf(length) <= 1e-10f)
        return -1;
    const float lengths =
        sqrtf(forward.x * forward.x + forward.y * forward.y + forward.z * forward.z) * length;
    float degrees = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine =
            (vector->x * forward.x + vector->y * forward.y + vector->z * forward.z) / lengths;
        degrees = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    }
    degrees = curve(degrees, end, start);
    if (degrees == 0.0f)
        return 0;
    Float4 axis(forward.y * vector->z - forward.z * vector->y,
                forward.z * vector->x - forward.x * vector->z,
                forward.x * vector->y - forward.y * vector->x, 0.0f);
    const float square = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (square < 1e-6f) {
        axis = Float4(VECTOR_Z);
    } else {
        const float scale = 1.0f / sqrtf(square);
        axis = Float4(axis.x * scale, axis.y * scale, axis.z * scale, 0.0f);
    }
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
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
    vector->set(length * turned.x, length * turned.y, length * turned.z, turned.w);
    return 1;
}
