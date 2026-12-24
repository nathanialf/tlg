/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_array.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_object011f7800.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016bfba8.h"
#include "tlg_game_object016d3d88.h"
#include "tlg_game_object016d3dd0.h"
#include "tlg_game_object016d3e10.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* derived names: FUN_00f84b30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c5687[10];
extern const char D_15c5691[17];
extern const char D_15c56a2[22];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5aceda0(D_15cb5dd, false);
Name D_5aceda4(D_15cb5e6, false);
Name D_5acecb4(D_15c5687, false);
Name D_5acecb0(D_15c5691, false);
Name D_5acec50(D_15c56a2, false);

/* FUN_013d92a0 */
template void Array05943280<FadeEntry00f84b30>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d3d88::slot2()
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
void Object016d3d88::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013d7580() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3e30 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013d8550 */
class Object016d3e30 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d3e30(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3e30();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013d6d50: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d3e30::Object016d3e30(FadeModel013d4610 *model, FadeTarget013d2490 *target)
    : FadeRig013d1440(model, target), unknown48(0)
{
    const int count = target->count;
    for (int i = 0; i < count; ++i) {
        const Float4A &position = this->model->pose(target->unknown28[i]).position;
        const float x = position.x;
        const float y = position.y;
        const float z = position.z;
        this->target->entries[i].length = sqrtf(x * x + y * y + z * z);
    }
    for (int i = 0; i < count; ++i) {
        const int parent = this->model->bone(target->unknown28[i])->parentIndex;
        if (parent == -1) {
            this->target->entries[i].parent = count;
        } else {
            int index = -1;
            for (unsigned j = 0; j < target->indexCount; ++j) {
                if (target->unknown28[j] == parent) {
                    index = j;
                    break;
                }
            }
            this->target->entries[i].parent = index;
        }
    }
    unknown1c = 0;
}

/* FUN_013d8710 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013d8700): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3e30::~Object016d3e30()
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
void FUN_013d8550(Object016d3e30 *self) /* derived name */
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

/* derived names: the two points FUN_00f7b920 orders (its one caller,
 * FUN_00f7baf0, passes the record from its stack) */
struct Segment00f7b920 { /* derived name */
    u8 unknown0[0x10];
    Float4A start; /* +0x10 */
    Float4A end;   /* +0x20 */
};

/* derived names: FUN_00f7baf0's object: a skeleton at +0x40 (its poses at
 * +0x140) and the index of the bone whose pose is read at +0x2a0 */
struct Object00f7baf0 : Object00c1b7f0, Object013cd320 { /* derived name */
    u8 unknown194[0x2a0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
    const int *boneIndex;         /* +0x2a0 */
};

/* derived name: the segment's direction normalized and crossed with the y
 * axis; the bone's pose taken (from the origin and no rotation) and its x
 * axis; where the cross product points along that axis, the two points
 * swapped */
// NONMATCHING: 2 compiles, 454-460 bytes for 463: the y axis's lanes are read in the base as integers
// (`mov rax, [VECTOR_Y]; mov edx, [VECTOR_Y+8]; shr rcx, 0x20; vmovd`), here as float loads (a Vec4
// copy gives a vector load and shuffles); the swap goes through a stack temporary shared with the axis
// (`vmovaps [rbp-0x40]`), here through integer registers; the dot product's three loads come first in
// the base
void FUN_00f7b920(Object00f7baf0 *self, Segment00f7b920 *segment) /* derived name */
{
    const float dx = segment->end.x - segment->start.x;
    const float dy = segment->end.y - segment->start.y;
    const float dz = segment->end.z - segment->start.z;
    const float dw = segment->end.w;
    const float lengthSquared = dx * dx + dy * dy + dz * dz + dw * dw;
    float inverse = 0.0f;
    if (lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f)
        inverse = 1.0f / sqrtf(lengthSquared);
    const float nx = dx * inverse;
    const float ny = dy * inverse;
    const float nz = dz * inverse;
    const Vec4 &up = VECTOR_Y.v;
    const float cx = ny * lane(up, 2) - nz * lane(up, 1);
    const float cy = nz * lane(up, 0) - nx * lane(up, 2);
    const float cz = nx * lane(up, 1) - ny * lane(up, 0);
    Float4A axis;
    Quaternion rotation(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                        lane(VECTOR_W.v, 3));
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    const int index = *self->boneIndex;
    self->FUN_013ce2d0(&position, index, self->poses);
    self->FUN_013ce660(&rotation, index, self->poses);
    FUN_01353470(&axis, rotation.xyzw);
    if (cx * axis.x + cy * axis.y + cz * axis.z > 0.0f) {
        const Float4A first = segment->end;
        segment->end = segment->start;
        segment->start = first;
    }
}

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of target (leaf_00f8c790.cpp) */
extern const char *D_16c2ae0[4];

/* derived names: the target of a kind of edge, made the first time it is
 * asked for: an object of the type at 0x58222f8 named "HangEdgeTarget" and
 * the kind's name, its +0xa0 the world and four of its fields set, put in the
 * edge's reference; that reference copied (read again behind both ways,
 * 0xf7ca23). FUN_00f3bc70's form (func_00f509e0.cpp). */
static Ref00503fb0<HomingHandTarget> FUN_00f7c7a0(FadeModel00f844f0 *model,
                                                  int kind) /* derived name */
{
    AtomicRef0045c470<HomingHandTarget> &slot = model->edges[kind].target;
    if (!slot.get()) {
        Ref00503fb0<HomingHandTarget> made(static_cast<HomingHandTarget *>(D_5945a38->object(
            Name(String01331840("HangEdgeTarget%s", (unsigned)kind < 4 ? D_16c2ae0[kind] : 0)),
            D_58222f8)));
        made.get()->unknowna0 = D_5938c40->world.get();
        made.get()->allowPAOverwrite = 1;
        made.get()->isWristPos = 1;
        made.get()->absoluteRatio = 1.0f;
        made.get()->wristModifyAxis = 0;
        slot.set(made.get());
    }
    return slot;
}

/* derived names: the target entry of a joint, its position (+0x50) and
 * rotation (+0x60) computed from the model's pose on first use, the entry's
 * int at +0x90 set (joint() of func_00fba4b0.cpp, for this unit's fade) */
static inline FadeTargetEntry013d2490 &joint(Object016d3d88 *fade, int i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        Object013cd320 &skeleton = *fade->model;
        const int index = target->unknown28[i];
        skeleton.FUN_013ce2d0(&entry.unknown50.unknown0, index, skeleton.poses);
        skeleton.FUN_013ce660(&entry.unknown50.unknown10, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived name: the rotation turned toward the side's edge from the root
 * joint's frame (its rotation at +0x10 is read at 0xf7ce92); its body is not
 * written */
void FUN_00f7ca60(FadeModel00f844f0 *model, Float4A *rotation, const Frame016c1128 *root,
                  int side); /* derived name */

/* derived names: the frame of the side's edge for a joint: the joint's
 * rotation turned by FUN_00f7ca60 from the root joint's position, and the
 * edge's position moved a little along its y axis */
static JointFrame013eb0a0 FUN_00f844f0(Object016d3d88 *fade, int index, int side) /* derived name */
{
    const FadeTargetEntry013d2490 &entry = joint(fade, index);
    const FadeTargetEntry013d2490 &root = joint(fade, 0);
    Float4A rotation;
    rotation = entry.unknown50.unknown10.xyzw;
    FUN_00f7ca60(fade->model, &rotation, &root.unknown50, side);
    const FadeModel00f844f0 *model = fade->model;
    Float4A position(model->edges[side].position);
    const AxisValue01353470 axis = axisY(rotation);
    position.x += 0.02f * axis.x;
    position.y += 0.02f * axis.y;
    position.z += 0.02f * axis.z;
    return JointFrame013eb0a0(position, rotation);
}

/* derived name: a share eased in over its first half and out over its second
 * (func_01061fe0.cpp's; here 0xf84720 to 0xf84790) */
static inline float easeInOutSine(float x) /* derived name */
{
    using fade013e7030::easeInSine;
    using fade013e7030::easeOutSine;
    return x < 0.5f ? easeInSine(x * 2.0f) * 0.5f : easeOutSine((x - 0.5f) * 2.0f) * 0.5f + 0.5f;
}

/* derived names: the class whose vtable is at 0x16bfd48, derived from
 * Object016d3d88: slot 4 its own, the rest the base's */
class Object016bfd48 : public Object016d3d88 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_00f846e0: each hand that has a share of the edge gets its homing
 * target: the wrist's frame against its edge (joints 10 and 16), moved along
 * its x axis by the length of the bone behind it (entries 11 and 17). The
 * share of the two edges' heights is eased first; the retail build reads the
 * result nowhere (the sine's call stands at 0xf84790, its value dropped). */
void Object016bfd48::slot4()
{
    const float eased =
        easeInOutSine((1.0f - model->edges[1].position.y / model->edges[0].position.y) * 10.0f);
    if (model->variable->influenceRt > 0.0f) {
        const JointFrame013eb0a0 frame = FUN_00f844f0(this, 10, 0);
        HomingHandTarget *target = FUN_00f7c7a0(model, 0).get();
        target->rotation = frame.rotation;
        const AxisValue01353470 axis = axisX(frame.rotation);
        const Float4A &offset = owner->target->entries[11].unknown70.unknown0;
        const float length = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
        Float4A position(frame.position);
        position.x += length * axis.x;
        position.y += length * axis.y;
        position.z += length * axis.z;
        target->position = position;
        target->influence = model->variable->influenceRt;
        model->edges[0].targetPlaced = 1;
    }
    if (model->variable->influenceLf > 0.0f) {
        const JointFrame013eb0a0 frame = FUN_00f844f0(this, 16, 1);
        HomingHandTarget *target = FUN_00f7c7a0(model, 1).get();
        target->rotation = frame.rotation;
        const AxisValue01353470 axis = axisX(frame.rotation);
        const Float4A &offset = owner->target->entries[17].unknown70.unknown0;
        const float length = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
        Float4A position(frame.position);
        position.x += length * axis.x;
        position.y += length * axis.y;
        position.z += length * axis.z;
        target->position = position;
        target->influence = model->variable->influenceLf;
        model->edges[1].targetPlaced = 1;
    }
}

/* derived name: the frame between two at a fraction: the position along the
 * line between them; the rotation between the two turned to w not negative,
 * the nearer way round: by the angle between them when their dot is under
 * 0.95, else along the line between them and made a unit again (no turn
 * when it has no length) */
// NONMATCHING: 143 of 223 aligned, 1029 bytes for 1004 (round 2162F, two compiles). The position's two steps, both
// sign choices, the dot product from the picks' integers, the arc and the straight line are the base's. One cause
// left: the further rotation is one vector there, built from its four lanes before the dot product (0xf86358 to
// 0xf86364) and negated whole (0xf863a7); slerp's target is four floats here, so the build is sunk into both arms.
// The registers from 0xf8620c on follow from it. Next: the slerp over whole vectors (func_00f6d1a0.cpp's, its target
// a Vec4) on the same two lane copies.
void FUN_00f861d0(JointFrame013eb0a0 &frame, const Frame016c1128 &from, const Frame016c1128 &to,
                  float fraction) /* derived name */
{
    const Float4Data &start = from.unknown0;
    const Float4Data &end = to.unknown0;
    frame.position = Float4A((end.x - start.x) * fraction, (end.y - start.y) * fraction,
                             (end.z - start.z) * fraction, (end.w - start.w) * fraction);
    frame.position = Float4A(frame.position.x + start.x, frame.position.y + start.y,
                             frame.position.z + start.z, frame.position.w + start.w);
    frame.rotation = to.unknown10.xyzw;
    makeWPositive(frame.rotation);
    Float4A rotation(static_cast<const Float4Data &>(from.unknown10.xyzw));
    makeWPositive(rotation);
    const Quaternion nearer(rotation);
    const Quaternion further(frame.rotation);
    frame.rotation = slerp(nearer.xyzw, further.xyzw, fraction);
}

/* the name Object016bfba8's constructor sets */
extern const char D_15c55fb[14];

/* FUN_00f70e20: the constructor of the registered boyA_hangEdge_Instance
 * (0x6b0 bytes; its factory FUN_00f70cc0): the form of Object016bfea0's
 * (FUN_00f96270, func_00fba4b0.cpp) with this class's members: the record
 * at +0x2f0 reset, the part at +0x3c0 with its slot's bits, the part at
 * +0x460, the two parts at +0x4b0, then the body's clears, the name from
 * its string, the registry and the two pointers. */
Object016bfba8::Object016bfba8(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(0), unknown1dc(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1ec(1.0f), unknown1f0(1.0f), unknown1f4(0), unknown1f8(20), unknown1fc(0),
      unknown200(0), unknown204(0), unknown208(45.0f), unknown20c(1.0f), unknown210(0.02f),
      unknown214(0), unknown218(0), unknown21c(0), unknown220(1), unknown490(0.0f), unknown494(0),
      unknown498(-1), unknown49c(1), unknown670(2), unknown688(0)
{
    active234 = 0;
    unknown238 = 0;
    unknown228 = false;
    unknown22c = -1;
    unknown230 = -1;
    name224 = Name(D_15c55fb, false);
    registry = 0;
    unknown258 = 0;
    unknown260 = 0;
}

/* derived names: the class whose vtable is at 0x16d3df0
 * (config/vtables.derived.base.txt), 0x50 bytes (its creator FUN_013d93b0
 * allocates them): an Object016d3e10 member at +0x10, which its destructor
 * empties before the member's own destructor runs (0x13d8e40, called with
 * this + 0x10). The other fields are not traced: the creator clears +0x28
 * and stores this unit's VECTOR_W at +0x30 (`vmovaps xmm1, [VECTOR_W]`). */
class Object016d3df0 /* derived name */
{
  public:
    /* the member made empty and emptied (`lock cmpxchg` of the zero just
     * stored, 0x13d940b), the fields cleared, the point copied */
    Object016d3df0() : unknown20(0), unknown28(0), unknown30(VECTOR_W.v)
    {
        letGo();
    }

    virtual ~Object016d3df0();

    /* what the member holds dropped: the constructor, restart() and the
     * destructor each begin or end with it */
    void letGo() /* derived name */
    {
        holder10.reset();
    }

    /* the member emptied again, +0x40 cleared and +0x44 set (one 8-byte
     * store after the second exchange loop, 0x13d9540) */
    void restart() /* derived name */
    {
        letGo();
        unknown40 = 0;
        unknown44 = 1;
    }

  private:
    u8 unknown8[0x8];
    Object016d3e10 holder10; /* +0x10 */
    u64 unknown20;           /* +0x20 */
    u64 unknown28;           /* +0x28 */
    Vec4 unknown30;          /* +0x30 */
    int unknown40;           /* +0x40 */
    int unknown44;           /* +0x44 */
    u8 unknown48[0x8];
};

/* derived names: FUN_013d8d70 and the deleting one, FUN_013d8fa0: the member
 * emptied, then its own destructor (0x13d8e40), a tail call in the first */
Object016d3df0::~Object016d3df0()
{
    letGo();
}

/* derived names: every entry of the list deleted and its slot cleared, then
 * the list emptied and its block given back: Object016d5528's FUN_013f7290
 * (func_01061fe0.cpp) over this unit's entries. The qualified destructor call
 * is direct, the complete destructor in line (0x13d8c24 to 0x13d8cd4), then
 * operator delete, not slot 1 */
void Object016d3dd0::FUN_013d8be0()
{
    for (unsigned i = 0; i < entries.size(); ++i) {
        if (Object016d3df0 *entry = entries.at(i)) {
            entry->Object016d3df0::~Object016d3df0();
            operator delete(entry);
        }
        entries.at(i) = 0;
    }
    entries.clear();
}

/* derived name: a new Object016d3df0, restarted and appended to the list */
Object016d3df0 *Object016d3dd0::FUN_013d93b0()
{
    Object016d3df0 *entry = new Object016d3df0;
    entry->restart();
    entries.push(entry);
    return entry;
}

/* derived name: a rotation on the half where w is not negative, by value:
 * makeWPositive (tlg_game_rotation.h) over a rotation that is only read, each
 * lane from the negation or from the rotation itself (`mov rax, rsi` at
 * 0x13d9791; the same picks at 0x1087f4a in FUN_01087df0) */
static inline Float4A positiveHalf(const Float4A &q) /* derived name */
{
    const Float4Data &value = q;
    const Float4Data v = {value.x, value.y, value.z, value.w};
    const float w = v.w;
    bool below[4];
    for (int k = 0; k < 4; ++k)
        below[k] = w < lane(VECTOR_ZERO.v, k);
    const Float4A neg(-v.x, -v.y, -v.z, -v.w);
    return select(q, neg, below);
}

/* derived name: a divisor kept away from zero: lane by lane, VECTOR_ONE's
 * lane where the vector's own is not above the limit, else the vector's,
 * read through the one picked; lane 0 is a pick of two integer values
 * (0x13d9815), the others are loads through the address picked. FUN_013d99f0
 * makes the same choice by four answers it keeps (select()). */
static inline Float4A nonZeroDivisor(const Float4A &v, float limit) /* derived name */
{
    const Float4A &one = VECTOR_ONE.floats();
    Float4A divisor;
    for (int k = 0; k < 4; ++k)
        divisor[k] = (v[k] <= limit ? one : v)[k];
    return divisor;
}

/* derived name: a rotation's logarithm, w zero: its axis part on the half
 * where w is not negative, each lane by the arc of the axis part's length
 * and w over that length; the axis part itself where the squared length is
 * not above 1.5e-15. FUN_013d99a0 turns a weighted sum of them back into a
 * rotation. Its fourteen calls each read the result from the first argument
 * (0x1087f8e, 0x13f7dc8), none from rax. The squares are clamped as one
 * vector and rooted lane by lane, as FUN_013e9220 does. */
void FUN_013d9730(Float4A *out, const Float4A &rotation) /* derived name */
{
    const Float4A positive = positiveHalf(rotation);
    const float lengthSquared =
        rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z;
    const Float4A lengths(lengthSquared, lengthSquared, lengthSquared, lengthSquared);
    const Float4A divisor = nonZeroDivisor(lengths, 1.5e-15f);
    const Vec4 squares =
        _mm_max_ps(_mm_setr_ps(divisor.x, divisor.y, divisor.z, divisor.w), _mm_setzero_ps());
    const float scaleX = 1.0f / sqrtf(component<0>(squares));
    const float scaleY = 1.0f / sqrtf(component<1>(squares));
    const float scaleZ = 1.0f / sqrtf(component<2>(squares));
    const float scaleW = 1.0f / sqrtf(component<3>(squares));
    const Float4A length(scaleX * divisor.x, scaleY * divisor.y, scaleZ * divisor.z,
                         scaleW * divisor.w);
    const float angleX = atan2f(length.x, positive.w);
    const float angleY = atan2f(length.y, positive.w);
    const float angleZ = atan2f(length.z, positive.w);
    const float angleW = atan2f(length.w, positive.w);
    const Float4A logarithm(angleX * scaleX * positive.x, angleY * scaleY * positive.y,
                            angleZ * scaleZ * positive.z, angleW * scaleW * positive.w);
    const Float4A &value = lengthSquared <= 1.5e-15f ? positive : logarithm;
    out->set(value.x, value.y, value.z, 0.0f);
}

/* derived name: the inverse of FUN_013d9730: the rotation of a logarithm
 * whose w is zero, for FUN_013d99a0 (nothing is left in rax: an out
 * parameter). The axis part by the sine of its length over that length, w the
 * cosine; the axis part itself, w the root of one less its square, where the
 * squared length is not above 2.601e-15. The sine is the cosine a quarter
 * turn back, taken for each of the three lanes (0x13d9b9c, 0x13d9bb8,
 * 0x13d9bd4). */
// NONMATCHING: 849 bytes for 849, 195 instructions of 195, 10 with another register (round 2260S). Left: in
// small's picks the base holds length's address in rbx and lane 1's copy in rax (0x13d9c1b to 0x13d9ce6), here
// the reverse: length's address evicts the mask's low half (weight 3.4432e-3) from rax, not the last pick's
// address (3.4449e-3) from rbx; one instruction more in that address's range turns it.
void FUN_013d99f0(Float4A *out, const Float4A &value) /* derived name */
{
    const float lengthSquared = value.x * value.x + value.y * value.y + value.z * value.z;
    const Float4A lengths(lengthSquared, lengthSquared, lengthSquared, lengthSquared);
    const Float4A &one = VECTOR_ONE.floats();
    const Float4A complements(one.x - lengths.x, one.y - lengths.y, one.z - lengths.z,
                              one.w - lengths.w);
    Float4A squares = select(lengths, complements, VECTOR_MASK_W);
    bool tiny[4];
    for (int k = 0; k < 4; ++k)
        tiny[k] = squares[k] <= 2.601e-15f;
    squares = select(squares, one, tiny);
    const float scaleX = 1.0f / sqrtf(std::max(0.0f, squares.x));
    const float scaleY = 1.0f / sqrtf(std::max(0.0f, squares.y));
    const float scaleZ = 1.0f / sqrtf(std::max(0.0f, squares.z));
    const float scaleW = 1.0f / sqrtf(std::max(0.0f, squares.w));
    const Float4A length(scaleX * squares.x, scaleY * squares.y, scaleZ * squares.z,
                         scaleW * squares.w);
    const float angle = length.x;
    const Float4A waves(cos(angle - 1.57079637f), cos(angle - 1.57079637f),
                        cos(angle - 1.57079637f), cos(angle));
    Float4A rotation(waves.x * scaleX * value.x, waves.y * scaleY * value.y,
                     waves.z * scaleZ * value.z, waves.w * scaleW * value.w);
    rotation = select(rotation, waves, VECTOR_MASK_W);
    const Float4A small = select(value, length, VECTOR_MASK_W);
    const Float4A &picked = tiny[0] ? small : rotation;
    out->set(picked.x, picked.y, picked.z, picked.w);
}
