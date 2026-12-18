/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016ca768.h"
#include "tlg_game_object016d6b08.h"
#include "tlg_game_object016c23e0.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_record00fbd1d0.h"
#include "tlg_math.h"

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
        entry.unknown50 = model->skeleton.poses[target->unknown28[i]].rotation;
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
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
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
        FUN_013ce2d0(&model->skeleton, &entry.unknown50.unknown0, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown50.unknown10, index, model->skeleton.poses);
        takePose(entry.unknown70, self->model, target->unknown28[i]);
    }
}

/* derived names: the blend a fade's step reads at +0xf0 of its owner
 * (FUN_01247070) and at other offsets (FUN_01239790, FUN_01243810,
 * FUN_01245b60): a target rotation at +0x60 (read unaligned by the slerp,
 * which reads every operand so), an offset at +0x70 and the fraction at
 * +0x80; the rest not traced */
struct Blend0147b1d0 { /* derived name */
    u8 unknown0[0x60];
    Float4A target; /* +0x60 */
    Float4A offset; /* +0x70 */
    float t;        /* +0x80 */
};

/* derived names: the rotation followed by the blend's offset (FUN_013439c0),
 * turned toward the blend's target by its fraction (slerp, tlg_game_vector.h) */
// NONMATCHING: 143/147 (665 bytes, the base's) in a mini with leaf_013439c0 (round 1944C, the
// target read whole by slerp as its own type): left only the entry dot's lane extracts, the target's
// before the product's (base: the product's first, 0x147b21b). The unit's SLP makes them in the
// order its store-rooted tree meets them; the arc's `from` is a reload of the product there (its
// address passed to FUN_013439c0), so the target's lanes come first. The base's unit had the arc's
// four `from` lanes as the entry load's (round 1944C, scratch c1944/r1944).
// Byte twin: FUN_013df3c0 (665 bytes, the unit of VECTOR_W at 0x5acefc0).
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
const Float4 *FUN_0135b050(const Rotation *rotation, const Float4A *point); /* derived name */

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
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50.unknown0, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown50.unknown10, index, skeleton.poses);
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
static inline Float4A inverseRotated(Float4A point, const Rotation &rotation) /* derived name */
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

/* the point moved onto the plane through the given point along the given
 * normal (leaf_0124b740.cpp) */
void FUN_0124b740(Float4 *point, float nx, float ny, float nz, float px, float py,
                  float pz); /* derived name */

/* derived names: the bones under node as segments (FUN_0123d660, from a
 * parent of index 0), each end scaled (w kept) and moved onto the plane
 * through the origin across the y axis (this unit's VECTOR_Y: 0x5ad79c0);
 * the results are not used. Called by FUN_0123ed80 */
void FUN_0123dbd0(Object016d6b08 *fade, const TreeNode0147ba30 &node,
                  float scale) /* derived name */
{
    Array01343a80<Record00fbd1d0> segments;
    FUN_0123d660(fade, segments, node, TreeNode0147ba30());
    for (unsigned i = 0; i < segments.size(); ++i) {
        const Record00fbd1d0 &segment = segments.at(i);
        Float4 from(segment.from.x * scale, segment.from.y * scale, segment.from.z * scale,
                    segment.from.w);
        Float4 to(segment.to.x * scale, segment.to.y * scale, segment.to.z * scale, segment.to.w);
        FUN_0124b740(&from, VECTOR_Y.data().x, VECTOR_Y.data().y, VECTOR_Y.data().z, 0.0f, 0.0f,
                     0.0f);
        FUN_0124b740(&to, VECTOR_Y.data().x, VECTOR_Y.data().y, VECTOR_Y.data().z, 0.0f, 0.0f,
                     0.0f);
    }
}

/* derived names: as FUN_0123dbd0, across the z axis (this unit's VECTOR_Z:
 * 0x5ad79d0). Called by FUN_0123ed80 */
void FUN_0123ddf0(Object016d6b08 *fade, const TreeNode0147ba30 &node,
                  float scale) /* derived name */
{
    Array01343a80<Record00fbd1d0> segments;
    FUN_0123d660(fade, segments, node, TreeNode0147ba30());
    for (unsigned i = 0; i < segments.size(); ++i) {
        const Record00fbd1d0 &segment = segments.at(i);
        Float4 from(segment.from.x * scale, segment.from.y * scale, segment.from.z * scale,
                    segment.from.w);
        Float4 to(segment.to.x * scale, segment.to.y * scale, segment.to.z * scale, segment.to.w);
        FUN_0124b740(&from, VECTOR_Z.data().x, VECTOR_Z.data().y, VECTOR_Z.data().z, 0.0f, 0.0f,
                     0.0f);
        FUN_0124b740(&to, VECTOR_Z.data().x, VECTOR_Z.data().y, VECTOR_Z.data().z, 0.0f, 0.0f,
                     0.0f);
    }
}

/* FUN_0147ddb0: this file's copy of FUN_013e30b0 (func_00fba4b0.cpp): the
 * base's fields, the three arrays, the vectors and the blend, the part at
 * +0x1d0 with the model, the array at +0x220 with room for four, then the
 * pool made and its bit 1 of +0x100 cleared */
Object016caa48::Object016caa48(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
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
Object016cab48::Object016cab48(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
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
