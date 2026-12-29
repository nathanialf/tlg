/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frames00f3bf40.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_record00f51f20.h"
#include "tlg_game_object016ca768.h"
#include "tlg_game_object016d6b08.h"
#include "tlg_game_object016c23e0.h"
#include "tlg_game_name.h"
#include "tlg_game_reach013df660.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_record00fbd1d0.h"
#include "tlg_game_blend0147b1d0.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_unit_x.h"
#include "tlg_game_sight013dd120.h"

/* derived names: FUN_01249ca0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c99df[38];
extern const char D_15c9a05[17];
extern const char D_15c9a16[39];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c9793[20];

Name D_5ad7ae0(D_15cb5dd, false);
Name D_5ad7ae4(D_15cb5e6, false);
Name D_5ad79ac(D_15c99df, false);
Name D_5ad7ae8(D_15c9a05, false);
Name D_5ad79f0(D_15c9a16, false);

/* FUN_0147db50 */
template void Array05943280<FadeEntry01249ca0>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d6b08::slot2()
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
void Object016d6b08::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_0147bc50() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d6de0 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_0147cc20 */
class Object016d6de0 : public FadeRig013d1440 /* derived name */
{
  public:
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d6de0();

    int unknown48; /* +0x48: zero from the constructor, after the vptr (inlined into FUN_0122be10 here) */
};

/* FUN_0147cde0 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_0147cdd0): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d6de0::~Object016d6de0()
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
void FUN_0147cc20(Object016d6de0 *self) /* derived name */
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

/* derived names: the rotation followed by the blend's offset (FUN_013439c0),
 * turned toward the blend's target by its fraction (slerp, tlg_game_vector.h).
 * FUN_013df3c0 is func_00fba4b0.cpp's copy. */
void FUN_0147b1d0(Float4A *out, const Blend0147b1d0 *blend,
                  const Float4A *rotation) /* derived name */
{
    Float4A product;
    FUN_013439c0(&product, rotation, &blend->offset);
    *out = slerp(product, blend->target, blend->t);
}

/* derived names: this file's 32-byte tree node, as TreeNode013dfc20
 * (func_00fba4b0.cpp): the index of its joint in the fade's target and its
 * children, an array of nodes at +0x8 */
class TreeNode0147ba30 /* derived name */
{
  public:
    TreeNode0147ba30() : index(0) {}

    /* the index and the children copied, never the word at +0x4 (FUN_0147ef10:
     * `mov eax, [r14]; mov [r15], eax`, then the children's copy) */
    TreeNode0147ba30(const TreeNode0147ba30 &other) : index(other.index), children(other.children)
    {
    }

    ~TreeNode0147ba30();

    int index; /* +0x0: copied with the node */
    /* +0x4: not set by the constructor; a field, not padding: FUN_0123dbd0's
     * stack protector orders a node made in its frame below its segments
     * (0x123dc37 against 0x123dc04), as an object with no array of its own */
    int unknown4;
    Array01343a80<TreeNode0147ba30> children; /* +0x8 */
};

/* FUN_0147ba30: each child destroyed first to last, then the children's block
 * released */
TreeNode0147ba30::~TreeNode0147ba30() {}

/* derived name: rotated by the inverse of the rotation, in place
 * (leaf_0135b050.cpp) */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */

// NONMATCHING: the node's copy constructor (FUN_0147ef10 in the base, the
// children's copy inlined into it and a call to itself per child) is inlined
// here and calls the children's copy: in stage 1 the inliner takes the call
// sites of the SCC {node copy, array copy} in the order its DFS pops them (a
// reading of Inliner.cpp, not compiled), and the base's order needs the SCC
// entered through the array's copy (a caller of it in this unit, not written
// yet)
/* FUN_0147b970: a copy of a node appended to a node array, its index returned */
template unsigned Array05943280<TreeNode0147ba30>::add(const TreeNode0147ba30 &);

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set */
static inline FadeTargetEntry013d2490 &joint(Object016d6b08 *fade, const int &i) /* derived name */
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

/* derived name: the point less the origin, the point's w kept: the point
 * copied, then its x, y and z set to the differences */
static inline Float4A offset(const Float4A &point, const Float4A &origin) /* derived name */
{
    Float4A result(point[0], point[1], point[2], point[3]);
    const float x = point[0] - origin[0];
    const float y = point[1] - origin[1];
    const float z = point[2] - origin[2];
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

/* derived name: the point turned by the inverse of the rotation */
static inline Float4A inverseRotated(Float4A point, const Quaternion &rotation) /* derived name */
{
    FUN_0135b050(&rotation, &point);
    return point;
}

/* derived name: a joint's position from the root joint's, in the root's frame */
static inline Float4A fromRoot(Object016d6b08 *fade, const FadeTargetEntry013d2490 &root,
                               const int &i) /* derived name */
{
    return inverseRotated(offset(joint(fade, i).unknown50.unknown0, root.unknown50.unknown0),
                          root.unknown50.unknown10);
}

/* derived names: the bones of the tree under node as segments from their
 * parent's joint to their own, in the root joint's frame, appended in tree
 * order. The fade is this unit's fading state (model at +0x8, owner at
 * +0x10 whose +0x40 is the target), taken as Object016d6b08. The append is
 * out of line only while it has two callers (this one and FUN_00faab20, its
 * copy in func_00fba4b0.cpp: cost 250 at stage 1, 175 at the link). */
/* joint() names the skeleton before it reads the index (the index, defined later, is the heavier
 * range and keeps r13d; &skeleton is spilled), and takes the index by reference (the node's index
 * is read after the fade's target) */
void FUN_0123d660(Object016d6b08 *fade, Array01343a80<Record00fbd1d0> &segments,
                  const TreeNode0147ba30 &node, const TreeNode0147ba30 &parent) /* derived name */
{
    const FadeTargetEntry013d2490 &root = joint(fade, 0);
    const Float4A from = fromRoot(fade, root, parent.index);
    const Float4A to = fromRoot(fade, root, node.index);
    segments.push(Record00fbd1d0(from, to));
    for (unsigned i = 0; i < node.children.size(); ++i)
        FUN_0123d660(fade, segments, node.children.at(i), node);
}

/* derived names: a point moved onto a plane given by its normal and a point
 * of it, along the normal made unit length; nothing is done for a normal
 * whose three components are all under 1e-10 in size. Local to this file
 * (the base holds one copy per file that uses it), the normal and the
 * plane's point by reference: the link passes their lanes in xmm0 to xmm5.
 * Never inlined (D106): every call site a call (0x123dd44, 0x123dd70,
 * 0x123df64, 0x123df90). */
static NOINLINE void FUN_0124b740(Float4 *point, const Float4Data &normal,
                                  const Float4Data &origin) /* derived name */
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

/* derived names: the bones under node as segments (FUN_0123d660, from a
 * parent of index 0), each end scaled (w kept) and moved onto the plane
 * through the origin across the y axis (this unit's VECTOR_Y: 0x5ad79c0);
 * the results are not used. Called by FUN_0123ed80 */
void FUN_0123dbd0(Object016d6b08 *fade, const TreeNode0147ba30 &node,
                  float scale) /* derived name */
{
    const Float4Data origin = {0.0f, 0.0f, 0.0f, 0.0f};
    Array01343a80<Record00fbd1d0> segments;
    FUN_0123d660(fade, segments, node, TreeNode0147ba30());
    for (unsigned i = 0; i < segments.size(); ++i) {
        const Record00fbd1d0 &segment = segments.at(i);
        Float4 from(segment.from.x * scale, segment.from.y * scale, segment.from.z * scale,
                    segment.from.w);
        Float4 to(segment.to.x * scale, segment.to.y * scale, segment.to.z * scale, segment.to.w);
        FUN_0124b740(&from, VECTOR_Y.data(), origin);
        FUN_0124b740(&to, VECTOR_Y.data(), origin);
    }
}

/* derived names: as FUN_0123dbd0, across the z axis (this unit's VECTOR_Z:
 * 0x5ad79d0). Called by FUN_0123ed80 */
void FUN_0123ddf0(Object016d6b08 *fade, const TreeNode0147ba30 &node,
                  float scale) /* derived name */
{
    const Float4Data origin = {0.0f, 0.0f, 0.0f, 0.0f};
    Array01343a80<Record00fbd1d0> segments;
    FUN_0123d660(fade, segments, node, TreeNode0147ba30());
    for (unsigned i = 0; i < segments.size(); ++i) {
        const Record00fbd1d0 &segment = segments.at(i);
        Float4 from(segment.from.x * scale, segment.from.y * scale, segment.from.z * scale,
                    segment.from.w);
        Float4 to(segment.to.x * scale, segment.to.y * scale, segment.to.z * scale, segment.to.w);
        FUN_0124b740(&from, VECTOR_Z.data(), origin);
        FUN_0124b740(&to, VECTOR_Z.data(), origin);
    }
}

/* FUN_0147ddb0: this file's copy of FUN_013e30b0 (func_00fba4b0.cpp): the
 * base's fields, the three arrays, the vectors and the blend, the part at
 * +0x1d0 with the model, the array at +0x220 with room for four, then the
 * pool made and its bit 1 of +0x100 cleared */
Object016caa48::Object016caa48(Object016c23e0 *model, FadeOwner01249ca0 *owner, const Name &name,
                               void *unknown50)
    : Object016d6b08(model, owner, name, unknown50), unknownd0(_mm_setzero_ps()),
      unknowne0(VECTOR_W.v), unknown1b0(_mm_setzero_ps()), part1d0(model), array220(4),
      unknown240(_mm_setzero_ps()), unknown250(_mm_setzero_ps())
{
    pool.make(0, 0);
    pool.get()->flags &= ~2u;
}

/* FUN_0147e1f0: this file's copy of FUN_013e34f0 (func_00fba4b0.cpp): the
 * base's fields, the three arrays, the limits and the blend, the part at
 * +0x200 with the model, the array at +0x230 with room for three, then the
 * pool made and its bit 1 of +0x100 cleared */
Object016cab48::Object016cab48(Object016c23e0 *model, FadeOwner01249ca0 *owner, const Name &name,
                               void *unknown50)
    : Object016d6b08(model, owner, name, unknown50), part200(model), values230(3)
{
    pool.make(0, 0);
    pool.get()->flags &= ~2u;
}

/* FUN_01227740: the constructor (the form of Object016c1300's, FUN_0108d910
 * in func_0109d7d0.cpp): the members in the list, the part at +0x2d0 with
 * its own (tlg_game_object016c23e0.h), then the body's clears, the -1 pair,
 * the name from its string, the registry and the two pointers.
 * Object00c1b7f0's constructor (leaf_00c1b7f0.cpp) and the heap index
 * (leaf_0139e0d0.cpp) are inlined by the link. */
Object016c23e0::Object016c23e0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1d4(1.0f, 1.0f, 1.0f, 1.0f), unknown1e4(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1f4(1.0f, 1.0f, 1.0f, 1.0f), unknown204(1.0f, 1.0f, 1.0f, 1.0f),
      unknown220(0.0f, 0.0f, 0.0f, 0.0f), unknown230(-1.0f), unknown234(0)
{
    active248 = 0;
    unknown24c = 0;
    unknown23c = false;
    unknown240 = -1;
    unknown244 = -1;
    name238 = Name(D_15c9793, false);
    registry = 0;
    unknown268 = 0;
    unknown270 = 0;
}

/* the append, compiled once in leaf_00f51f20.cpp (the row FUN_00f51f20) */
extern template void Array05943280<Record00f51f20>::push(const Record00f51f20 &);

/* derived names: a vector less its part along the axis given by its three
 * lanes, its w kept (FUN_0124b6f0) */
void FUN_0124b6f0(Float4 *out, const Float4 *vector, float x, float y, float z);

/* derived names: a leg of what FUN_012444b0 is given: where its end is to be,
 * the turn and the offset the end is carried by, and the joints' names */
struct Leg012444b0 {   /* derived name */
    Float4 target;     /* +0x0 */
    Float4 rotation;   /* +0x10 */
    Name end;          /* +0x20 */
    Name middle;       /* +0x24 */
    Name carried;      /* +0x28 */
    float weight;      /* +0x2c */
    float length;      /* +0x30 */
    u8 unknown34[0xc]; /* +0x34 */
    Float4 offset;     /* +0x40 */
    u8 unknown50[8];
    int isCarried; /* +0x58 */
    u8 unknown5c[0xd0 - 0x5c];
};

/* derived names: what slot 3 is given: two tables of frames under names, the
 * two legs, the root's names and how far a leg reaches */
struct Source012444b0 { /* derived name */
    u8 unknown0[0x8];
    FrameTable012444b0 joints;  /* +0x8 */
    FrameTable012444b0 carried; /* +0x20 */
    u8 unknown38[0x28];
    Leg012444b0 legs[2]; /* +0x60 */
    u8 unknown200[0x3b0 - 0x200];
    Name root;   /* +0x3b0: the frame moved */
    Name facing; /* +0x3b4: the frame whose level the pull keeps to */
    float reach; /* +0x3b8 */
    u8 unknown3bc[0x3d0 - 0x3bc];
    Float4 axis; /* +0x3d0 */
    u8 unknown3e0[8];
    float weight; /* +0x3e8 */
    int isRigid;  /* +0x3ec: a leg shorter than its reach pulls too */
};

/* derived names: the settings at +0x280 of the joint of slot 3 below */
struct Settings012444b0 { /* derived name */
    u8 unknown0[0xbf0];
    float level; /* +0xbf0: how much of the pull's height is kept */
};

/* derived names: the class whose vtable is at 0x16c6490: slots 0 and 2 the
 * shared empty function 0x1af750, slot 1 the shared deleting destructor */
class Object016c6490 /* derived name */
{
  public:
    virtual ~Object016c6490();
    virtual void slot2(); /* derived name */
    virtual void slot3(Array05943280<Record00f51f20> *records,
                       const Source012444b0 *source); /* derived name */

  private:
    const Joint013eb0a0 *joint; /* +0x8 */
};

/* derived name: a value whose size is past a limit held softly between the
 * limit and an end by the ease's curve, its sign kept (tlg_game_ease01401530.h) */
static inline float softLimit(float value, float limit, float end) /* derived name */
{
    const float size = value > 0.0f ? value : -value;
    if (size >= limit && fabsf(size) > 1e-10f) {
        const float span = end - limit;
        value = copySign01401530(ease01401530((size - limit) / span) * span + limit, value);
    }
    return value;
}

/* derived name: a vector turned by a rotation (tlg_game_rotation.h's turned),
 * its four lanes read whole (`vmovupd`, 0x1244d8d) */
static inline Vec4 turnedLanes(const Float4A &rotation, const Float4 &vector) /* derived name */
{
    Float4A point(vector);
    return static_cast<const Float4Data &>(*FUN_0134b990(&rotation, &point)).vector();
}

/* derived name: a vector turned back by a rotation, copied whole from the
 * pointer the turn returns (`vmovups`, 0x1244d29) */
static inline void turnBack(Float4 &out, const Quaternion &rotation, const Float4A &vector)
{
    Float4A point(vector);
    out = FUN_0135b050(&rotation, &point)->unaligned();
}

/* derived name: tlg_game_vector.h's normalized with what a length under the
 * epsilon gives handed in: the caller's zero is made before the lengths and
 * each call has its own (rbp-0xb0 and rbp-0xe0), the lengths and the quotient
 * share theirs */
template <class V>
static inline Vec4 normalizedOr(const V &v, const Vec4 &otherwise) /* derived name */
{
    const float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    const Vector4 lengths(length, length, length, length);
    const Vec4 divisor = selectLess(lengths.v, VECTOR_EPSILON.v, VECTOR_ONE.v, lengths.v);
    const float x = v[0] / lane(divisor, 0);
    const float y = v[1] / lane(divisor, 1);
    const float z = v[2] / lane(divisor, 2);
    const float w = v[3] / lane(divisor, 3);
    Vec4 quotient;
    lane(quotient, 0) = x;
    lane(quotient, 1) = y;
    lane(quotient, 2) = z;
    lane(quotient, 3) = w;
    return selectLess(lengths.v, VECTOR_EPSILON.v, otherwise, quotient);
}

/* derived names: the root's position moved after the legs that do not reach
 * their targets. Each leg's target is taken from where its end is (carried by
 * its turn when it has one); past the reach the root is pulled along the
 * difference, level with the facing frame but for the part the settings keep,
 * by a length held to 0.3 and the weights. A function of its own: its facing
 * frame and the joint's in slot 3 share their place (rbp-0x90). The middle
 * joint's frame is looked up and not used (0x1244813). */
static inline Float4A pulledRoot(const Source012444b0 *source, float level) /* derived name */
{
    Float4A position = source->joints.frame(source->root.index).position;
    const JointFrame013eb0a0 &facingFrame = source->joints.frame(source->facing.index);
    const Frame016c1128 facing(facingFrame.position, facingFrame.rotation);
    const Leg012444b0 *legs = source->legs;
    Float4A pull(0.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; ++i) {
        const Float4A end = source->joints.frame(legs[i].end.index).position;
        const Float4A middle = source->joints.frame(legs[i].middle.index).position;
        const Float4A carried = source->carried.frame(legs[i].carried.index).position;
        Float4A target(legs[i].target);
        const Float4A rotation(legs[i].rotation);
        if (legs[i].isCarried) {
            const Float4A moved =
                turned(rotation, Float4(carried.x + pull.x + legs[i].offset.x,
                                        carried.y + pull.y + legs[i].offset.y,
                                        carried.z + pull.z + legs[i].offset.z, carried.w));
            target.x -= moved.x;
            target.y -= moved.y;
            target.z -= moved.z;
        }
        const float reach = source->reach - 0.0005f;
        const Float4A difference(target.x - (end.x + pull.x), target.y - (end.y + pull.y),
                                 target.z - (end.z + pull.z), target.w);
        const float length = sqrtf(difference.x * difference.x + difference.y * difference.y +
                                   difference.z * difference.z);
        const float slack = reach - length;
        const bool isPast = reach < length;
        const bool isOff = (slack > 0.0f ? slack : -slack) > 1e-05f;
        if (source->isRigid == 0 ? isPast : isOff) {
            const Vec4 unit = normalizedOr(difference, Vector4().v);
            Float4A direction(lane(unit, 0), lane(unit, 1), lane(unit, 2), difference.w);
            Float4 inFacing;
            turnBack(inFacing, facing.unknown10, direction);
            Float4 flat;
            FUN_0124b6f0(&flat, &inFacing, lane(VECTOR_Y.v, 0), lane(VECTOR_Y.v, 1),
                         lane(VECTOR_Y.v, 2));
            const Vec4 along = normalizedOr(turnedLanes(facing.unknown10.xyzw, flat), Vector4().v);
            direction.x = (direction.x - lane(along, 0)) * level + lane(along, 0);
            direction.y = (direction.y - lane(along, 1)) * level + lane(along, 1);
            direction.z = (direction.z - lane(along, 2)) * level + lane(along, 2);
            const float amount = softLimit(length - reach, 0.2f, 0.3f);
            const float weight = source->weight * legs[i].weight;
            pull.x = amount * direction.x * weight;
            pull.y = amount * direction.y * weight;
            pull.z = amount * direction.z * weight;
            position.x += pull.x;
            position.y += pull.y;
            position.z += pull.z;
        }
    }
    return position;
}

/* derived names: FUN_012444b0, slot 3: the root's position after the legs'
 * pull (pulledRoot), moved on along the source's axis, turned by the joint's
 * frame, by the legs' mean length, appended under the root's name */
// NONMATCHING: 3,757 bytes against 3,710, 737 instructions against 734 (round 2162F, three compiles in a
// mini with leaf_00f51f20.cpp and leaf_00ffe820.cpp); 549 of the 723 that are not nops in the base's order
// with the registers left out. Every block and call is there. Left: the legs' address (base: r14 = source +
// 0x60 kept beside the leg's offset in rbx, 0x12446c1 and 0x12446e4; here both fold into source + offset, the
// address written once or at each use alike), the source in r15 for rdx, the unit direction's lanes read as
// integers (0x1244d06; here floats), the level vector's copy by two 8-byte loads (0x1244d60; here one of 16:
// in the first compile, with `flat` a Float4A copied in the body, it was the base's), and both weights
// multiplied before the direction's load. Refuted: the search's compare with the name first (its operands
// turn round), the frame made before it is set.
void Object016c6490::slot3(Array05943280<Record00f51f20> *records, const Source012444b0 *source)
{
    Float4A position = pulledRoot(source, joint->settings->level);
    const float length = (source->legs[0].length + source->legs[1].length) * 0.5f;
    const JointFrame013eb0a0 frame = jointFrame(joint);
    const Float4A moved = turned(frame.rotation, source->axis);
    position.x += length * moved.x;
    position.y += length * moved.y;
    position.z += length * moved.z;
    Record00f51f20 record;
    record.unknown0 = source->root.index;
    record.unknown10 = position;
    records->push(record);
}

/* derived name: how far one point is from another */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived name: a vector's length by x, y and z */
static inline float lengthOf(const Float4A &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived names: the lengths of a limb of two bones and how far its root's joint is from the
 * point: x the upper bone's (the target's entry `middle`, its pose at +0x70), y the lower one's, z
 * the distance, held half a millimetre under the sum of the two. FUN_00f51a70 and FUN_01213150
 * are its copies in two other files, functions of their own; this one's one call is taken in line
 * at the link (0x124b2a0 to 0x124b514): the target is still in memory in the unit, handed over by
 * its address, for its copy into the record leaves the constructor's zeros behind it alone
 * (0x124b0a7, 0x124b0af; without the call the two are one 32-byte zero, as in FUN_00fa5620) */
inline Float4A limbLengths(Object016d6b08 *fade, const Float4A &point, int end, int root,
                           int middle) /* derived name */
{
    const FadeTarget013d2490 *target = fade->owner->target;
    const Float4A lowerBone(target->entries[end].unknown70.unknown0);
    const Float4A upperBone(target->entries[middle].unknown70.unknown0);
    const Float4A &origin = joint(fade, root).unknown50.unknown0;
    const float upperLength = lengthOf(upperBone);
    const float lowerLength = lengthOf(lowerBone);
    float reached = distance(point, origin);
    const float sum = lowerLength + upperLength;
    if (sum - reached < 0.0005f)
        reached = sum - 0.0005f;
    return Float4A(upperLength, lowerLength, reached, 0.0f);
}

/* derived names: bends the limb root, middle, end so that its end reaches its target entry's
 * point (+0x10), giving the fade's entries of the root and the middle the turns found and the
 * end its target entry's rotation (+0x20), each entry's flag 1 and the fade's word at +0x6c set
 * after it: this file's copy of FUN_00fbc9b0 (func_00fba4b0.cpp) over its own solver */
void FUN_0124afe0(Object016d6b08 *fade, int end, int root, int middle) /* derived name */
{
    const Vector4 target(fade->owner->target->entries[end].unknown10.unknown0);
    Reach013df660 reach;
    reach.target = target.floats();
    reach.root = joint(fade, root).unknown50;
    reach.end = joint(fade, end).unknown50;
    reach.lengths = limbLengths(fade, target.floats(), end, root, middle).data();
    Turns013df660 turns;
    turns.root = VECTOR_W.floats();
    turns.middle = VECTOR_W.floats();
    if (solveLimb<Object016d6b08>(&turns, &reach)) {
        fade->entries.at(root).unknown0.unknown10.xyzw = turns.root;
        fade->entries.at(root).unknown40 |= 1;
        fade->unknown6c = 1;
        fade->entries.at(middle).unknown0.unknown10.xyzw = turns.middle;
        fade->entries.at(middle).unknown40 |= 1;
        fade->unknown6c = 1;
    }
    Float4A rotation;
    rotation = fade->owner->target->entries[end].unknown10.unknown10.xyzw;
    fade->entries.at(end).unknown0.unknown10.xyzw = rotation;
    fade->entries.at(end).unknown40 |= 1;
    fade->unknown6c = 1;
}

/* derived name: the same text as FUN_00f54500 (func_00f509e0.cpp) over this
 * file's constants: a vector turned toward this file's VECTOR_X or away from
 * it by the curve of its angle from that axis. */
int FUN_0124b840(Float4A *vector, float (*curve)(float, float, float), float end,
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

// NONMATCHING: 831 of 831 bytes, 177 of 177 instructions, 156 in the listing's equal stretches (round 3000F, in
// a mini's link). Left: from 0x147ab2e to 0x147ab64 the base squares y (0x147ab46) ahead of z (0x147ab4a) and moves x
// (0x147ab57) behind their sum (0x147ab4e); here z is squared first, then x moved, then y squared.
/* derived names: a target seen from a frame: its place in the joint's frame, then its two angles in
 * degrees and its distance in the view's. The same body stands in FUN_013dd120 */
void FUN_0147a900(Sight013dd120 *sight, const Float4A &point, const Joint013eb0a0 *joint,
                  const Frame016c1128 &view)
{
    Frame016c1128 frame;
    placeAgainst(frame, joint);

    sight->place = Float4(pointInto(frame, point));
    const Float4A &seen = pointInto(view, point);
    const float y = seen.y;
    const float z = sight->mirrored ? -seen.z : seen.z;
    sight->pitch = atan2f(y, z) * 57.295776f;
    sight->yaw = atan2f(seen.x, sqrtf(z * z + y * y)) * 57.295776f;
    sight->distance = sqrtf(seen.x * seen.x + y * y + seen.z * seen.z);
    sight->measured = 1;
    sight->target = point;
}
