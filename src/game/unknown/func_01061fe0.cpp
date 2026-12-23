/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_box00ff2bf0.h"
#include "tlg_game_chain010efa90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_element01063ac0.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d5570.h"
#include "tlg_game_object016d5528.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_localframe.h"
#include "tlg_game_name.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_object013f7390.h"
#include "tlg_game_object016c0f78.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_reach013df660.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_01061fe0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 8 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c6a4c[18];
extern const char D_15c6a5e[21];
extern const char D_15c6a73[27];
extern const char D_15c6a8e[20];
extern const char D_15c6aa2[27];
extern const char D_15c6abd[23];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad0760(D_15cb5dd, false);
Name D_5ad0764(D_15cb5e6, false);
Name D_5ad0640(D_15c6a4c, false);
Name D_5ad0644(D_15c6a5e, false);
Name D_5ad0648(D_15c6a73, false);
Name D_5ad0670(D_15c6a8e, false);
Name D_5ad0768(D_15c6aa2, false);
Name D_5ad061c(D_15c6abd, false);

/* FUN_013f9800 */
template void Array05943280<FadeEntry01061fe0>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d5570::slot2()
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
void Object016d5570::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013f7ff0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d55d8 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013f8fc0 */
class Object016d55d8 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d55d8(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d55d8();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013f6df0: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d55d8::Object016d55d8(FadeModel013d4610 *model, FadeTarget013d2490 *target)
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

/* FUN_013f9180 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013f9170): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d55d8::~Object016d55d8()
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
void FUN_013f8fc0(Object016d55d8 *self) /* derived name */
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

/* derived names: the names the object's four Names are made under (55, 55,
 * 54 and 54 characters) and the one it is made under (14) */
extern const char D_15c686e[56];
extern const char D_15c68a6[56];
extern const char D_15c68de[55];
extern const char D_15c6915[55];
extern const char D_15c694c[15];

/* derived name: the complete constructor (called by the creator
 * FUN_01047c50): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part with four Names made from strings, then
 * the name set and the pointers after it cleared (FUN_00f6f220's form) */
Object016c0f78::Object016c0f78(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(1.0f), unknown1c8(1.0f),
      unknown1d0(0.5f), unknown1d4(0.35f), unknown1d8(0.5f), unknown1dc(1.0f),
      name1e0(D_15c686e, false), name1e4(D_15c68a6, false), name1e8(D_15c68de, false),
      name1ec(D_15c6915, false), unknown1f0(0), unknown1f4(0), unknown1f8(0), unknown2b0(2)
{
    unknown200 = false;
    unknown204 = -1;
    unknown208 = -1;
    active20c = 0;
    unknown210 = 0;
    name1fc = Name(D_15c694c, false);
    registry = 0;
    unknown230 = 0;
    unknown238 = 0;
}

/* derived name: both slots reset, then the vector at +0x0 zero and the one
 * at +0x40 this file's VECTOR_W, lane by lane */
void FUN_013f7390(Object013f7390 *self) /* derived name */
{
    self->slots[0].reset();
    self->slots[1].reset();
    self->unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    self->unknown40.xyzw = VECTOR_W;
}

/* derived name: the first slot set to an entity's place, its name held. When
 * the second slot is set and is another entity's, the vectors at +0x0 and
 * +0x40, a position and a rotation given under that entity, are given under
 * the new one instead: placed by the second slot's frame, then taken into
 * the first's */
void FUN_013f74d0(Object013f7390 *self, const Node013eb0a0 *entity) /* derived name */
{
    if (!entity)
        return;
    Slot013f7390 &slot = self->slots[0];
    slot.frame.unknown0 = entity->position;
    slot.frame.unknown10.xyzw = entity->rotation.xyzw;
    slot.name = entity->name;
    slot.count = 1;
    if (self->slots[1].count != 0 && !(slot.name == self->slots[1].name)) {
        Frame016c1128 world;
        place(world, self->slots[1].frame, Frame016c1128(self->unknown0, self->unknown40.xyzw));
        const Frame016c1128 local =
            underRotation(offsetFrom(world, slot.frame.unknown0), slot.frame.unknown10);
        self->unknown0 = local.unknown0;
        self->unknown40 = local.unknown10;
    }
}

/* derived name: tlg_game_placeframe.h's place with the placed frame written
 * to the caller's one member after the other (the rotation read at 0x13f78a8
 * after the position is stored, where place reads both first) */
static inline void placeInto(Frame016c1128 *out, const Frame016c1128 &under,
                             const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    const Frame016c1128 parent(static_cast<const Float4Data &>(under.unknown0),
                               static_cast<const Float4Data &>(under.unknown10.xyzw));
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
    out->unknown0 = Float4A(static_cast<const Float4Data &>(placed.unknown0));
    out->unknown10.xyzw = Float4A(static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

/* derived names: the first slot's frame as a pose into out: the vectors at
 * +0x0 and +0x40, a position and a rotation, placed under it; with the slot's
 * int zero, the zero position and this file's VECTOR_W */
// NONMATCHING: 354 bytes for 361, 82 of 83 lines aligned. Solved (round 2156D): the base's function is a file-local
// one that returns the frame by value. The link's ArgumentPromotion (3.7.1, :209 to :261) turns `sret` into `noalias`
// for a function of local linkage whose uses are all direct calls, so nothing goes back in rax and the scheduler may
// move the loads of the placed frame over the stores into the result. This text's own final IR with `noalias` on the
// first parameter gives every one of the base's 85 instructions. Its three callers are all in FUN_010532f0 (0x105709e,
// 0x10573b3, 0x10589e9), not written: until that is in this file the static function would be discarded, so the
// result stays an out pointer here.
void FUN_013f77a0(Frame016c1128 *out, const Object013f7390 *self) /* derived name */
{
    const Slot013f7390 &slot = self->slots[0];
    if (slot.count == 0) {
        const Float4A unit(VECTOR_W);
        out->unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        out->unknown10.xyzw.set(unit.x, unit.y, unit.z, unit.w);
        return;
    }
    const Frame016c1128 local(self->unknown0, self->unknown40.xyzw);
    placeInto(out, slot.frame, local);
}

/* derived names: the class whose vtable is at 0x16d55b8 (leaf_013f9340.cpp,
 * where its destructor emits the vtable), 0x350 bytes (`mov edi, 0x350`
 * before operator new at 0x13f791d): the collection at +0x10 (its count at
 * +0x10, its object at +0x20 made by 0x2148f0 with two zeros), three frames
 * from +0x2e0, then two ints (one qword store of 0x100000000 at +0x340; the
 * caller FUN_010532f0 tests the one at +0x344 on the list's last entry). */
struct Collection013f9340 { /* derived name */

    Collection013f9340() : unknown10(0, 0) {}

    void clear()
    {
        count0 = 0;
        FUN_00214e10(&unknown10);
    }

    int count0; /* +0x0 */
    u8 unknown4[0xc];
    Object00214e10 unknown10; /* +0x10 */
};

class Object013f9340 /* derived name */
{
  public:
    /* the collection cleared, then reset() clears it again with the ints */
    Object013f9340()
    {
        unknown10.clear();
        reset();
    }

    virtual ~Object013f9340();

    void reset() /* derived name */
    {
        unknown10.clear();
        unknown340 = 0;
        unknown344 = 1;
    }

  private:
    Collection013f9340 unknown10; /* +0x10 */
    Frame016c1128 frames[3];      /* +0x2e0 */
    int unknown340;               /* +0x340 */
    int unknown344;               /* +0x344 */
};

/* derived name: a new entry made and added at the end of the list
 * (FUN_010532f0 at 0x1058a55, when the list is empty or its last entry's
 * int at +0x344 is clear), the entry returned */
// NONMATCHING: 321 bytes for 337, the list at +0x8 the base's: only the base loads this file's VECTOR_W again
// before each frame's second vector (three `vmovaps xmm1, [rip+..]`), where the operator new's result
// (noalias in the unit's IR) lets GVN keep one load; what hides the object from alias analysis in the
// base is not found.
Object013f9340 *Object016d5528::FUN_013f7910()
{
    Object013f9340 *entry = new Object013f9340;
    *entries.append() = entry;
    return entry;
}

/* derived names: every entry of the list deleted and its slot cleared, then
 * the list emptied and its block given back. Each entry is destroyed and
 * its memory given back apart: the qualified destructor call is direct, the
 * complete destructor in line (0x13f72d5 to 0x13f72fe, FUN_013f9340's
 * bytes), then operator delete, not slot 1 */
void Object016d5528::FUN_013f7290()
{
    for (unsigned i = 0; i < entries.size(); ++i) {
        if (Object013f9340 *entry = entries.at(i)) {
            entry->Object013f9340::~Object013f9340();
            operator delete(entry);
        }
        entries.at(i) = 0;
    }
    entries.clear();
}

/* derived name: a skeleton's root frame: its data's position moved by its
 * own (the w its own), the product of its rotation and the data's
 * (FUN_013439c0) turned to w not negative: placeAgainst over a skeleton
 * (tlg_game_joint013eb0a0.h) */
static inline void placeAtRoot(Frame016c1128 &frame,
                               const Object013cd320 &skeleton) /* derived name */
{
    const float x = skeleton.model->unknown120.x + skeleton.rootFrame.unknown0.x;
    const float y = skeleton.model->unknown120.y + skeleton.rootFrame.unknown0.y;
    const float z = skeleton.model->unknown120.z + skeleton.rootFrame.unknown0.z;
    const float w = skeleton.rootFrame.unknown0.w;
    frame.unknown0.x = x;
    frame.unknown0.y = y;
    frame.unknown0.z = z;
    frame.unknown0.w = w;
    frame.unknown10.xyzw =
        product(skeleton.rootFrame.unknown10.xyzw, skeleton.model->unknown140.xyzw);
    makeWPositive(frame.unknown10.xyzw);
}

inline void Object013f7070::reset(FadeModel01052d30 *model, int part, int value)
{
    member58.FUN_013f7290();
    unknown54 = value;
    unknown50 = 0;
    unknown40 = 0;
    unknown80 = 0;
    Object013cd320 &skeleton = *model;
    const int bone = model->bones[part];
    skeleton.FUN_013ce2d0(&unknown20.unknown0, bone, skeleton.poses);
    skeleton.FUN_013ce660(&unknown20.unknown10, bone, skeleton.poses);
    unknown84 = Float4(0.0f, 0.0f, 0.0f, 0.0f);
    unknownc0 = unknown0.unknown0;
    FUN_013f7390(&unknown100);
    unknown1e0 = 1;
}

/* the bones of the two members are the model's 11 and 20 (+0x2c at
 * 0x10531bc and +0x50 at 0x1053260), their ints at +0x54 1 and 0 (0x1053184
 * and 0x105321c) */
void Object01052d30::FUN_01053020()
{
    unknown40c = 0;
    unknown418 = 0.0f;
    unknown4c8 = 0.0f;
    unknown4cc = 0.0f;
    placeAtRoot(frame4d0, *model);
    members10[0].reset(model, 11, 1);
    members10[1].reset(model, 20, 0);
    model->owned->unknown1604 = 0.0f;
}

/* derived names: the triangle `j` of the fan a record's face is, unless the face
 * is not to be met. The base has the corners of the three functions below in one
 * slot of its frame (rsp+0x4a0 at 0x1053794, 0x1053e9c, 0x1054e03): the inliner joins
 * the arrays of one type of different inlined functions. The face's points stand
 * in the triangle in reverse (0x105382c to 0x1053862), its object read before
 * them (0x1053824). The plane is the one through the corners, its normal zero for
 * a triangle with no area (the square of its length against 1e-5f * 1e-5f,
 * 0x14dc7bc) */
static inline void appendFace(Array01343a80<Element01063ac0> &triangles,
                              const Record01052d30 &record, int i, int j)
{
    const Entry01347230 &face = record.entries8.at(i);
    const Vector01063ac0 corners[3] = {Vector01063ac0(face.points[j + 2]),
                                       Vector01063ac0(face.points[j + 1]),
                                       Vector01063ac0(face.points[0])};
    if (record.entries8.at(i).flags & 0x200000)
        return;
    Object016b9108 *const object = record.entries8.at(i).unknown58.get();
    Element01063ac0 triangle;
    for (int k = 0; k < 3; ++k)
        triangle.corners[k] = corners[2 - k];
    const float abx = triangle.corners[1].x - triangle.corners[0].x;
    const float aby = triangle.corners[1].y - triangle.corners[0].y;
    const float abz = triangle.corners[1].z - triangle.corners[0].z;
    const float acx = triangle.corners[2].x - triangle.corners[0].x;
    const float acy = triangle.corners[2].y - triangle.corners[0].y;
    const float acz = triangle.corners[2].z - triangle.corners[0].z;
    Vector01063ac0 &plane = triangle.plane;
    plane.x = aby * acz - abz * acy;
    plane.y = abz * acx - abx * acz;
    plane.z = abx * acy - aby * acx;
    plane.w = 0.0f;
    const float lengthSquared = plane.x * plane.x + plane.y * plane.y + plane.z * plane.z;
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    plane.x *= scale;
    plane.y *= scale;
    plane.z *= scale;
    plane.w = -(plane.x * triangle.corners[0].x + plane.y * triangle.corners[0].y +
                plane.z * triangle.corners[0].z);
    triangle.object = object;
    triangle.unknown48 = 0;
    triangle.unknown50 = 0;
    FUN_01063ac0(&triangles, triangle);
}

/* derived name: the box about a triangle, a little larger than it */
static inline Box00ff2bf0 boxAbout(const Element01063ac0 &triangle)
{
    Vector01063ac0 corners[3];
    for (int i = 0; i < 3; ++i)
        corners[i] = triangle.corners[i];
    Box00ff2bf0 box(Float4A(corners[0].x, corners[0].y, corners[0].z, corners[0].w));
    for (int i = 1; i < 3; ++i)
        box.add(corners[i].x, corners[i].y, corners[i].z);
    box.grow(1e-5f, 1e-5f, 1e-5f);
    return box;
}

/* derived name: where the plane through `point` across `normal` cuts the triangle
 * at `index`: its three sides tried, the third only when the first two are not
 * both crossed (0x1054d85) */
static inline void appendCut(Array01343a80<Cut010532f0> &cuts, const Float4A &point,
                             const Float4A &normal, const Array01343a80<Element01063ac0> &triangles,
                             int index)
{
    const Element01063ac0 &triangle = triangles.at(index);
    const Vector01063ac0 a = triangle.corners[0];
    const Vector01063ac0 b = triangle.corners[1];
    const Vector01063ac0 c = triangle.corners[2];
    Vector01063ac0 first(0.0f, 0.0f, 0.0f, 0.0f);
    Vector01063ac0 second(0.0f, 0.0f, 0.0f, 0.0f);
    Vector01063ac0 third(0.0f, 0.0f, 0.0f, 0.0f);
    int crossed = 0;
    if (FUN_01063fa0(&first, b, point.x, point.y, point.z, normal.x, normal.y, normal.z, a.x, a.y,
                     a.z))
        crossed |= 1;
    if (FUN_01063fa0(&second, c, point.x, point.y, point.z, normal.x, normal.y, normal.z, b.x, b.y,
                     b.z))
        crossed |= 2;
    if (crossed != 3 && FUN_01063fa0(&third, a, point.x, point.y, point.z, normal.x, normal.y,
                                     normal.z, c.x, c.y, c.z))
        crossed |= 4;
    if (!crossed)
        return;
    Vector01063ac0 points[3] = {Vector01063ac0(0.0f, 0.0f, 0.0f, 0.0f),
                                Vector01063ac0(0.0f, 0.0f, 0.0f, 0.0f),
                                Vector01063ac0(0.0f, 0.0f, 0.0f, 0.0f)};
    unsigned count = 0;
    if (crossed & 1)
        points[count++] = first;
    if (crossed & 2)
        points[count++] = second;
    if (crossed & 4)
        points[count++] = third;
    if (count != 2)
        return;
    cuts.pushOwned(Cut010532f0(points[0], points[1], triangles.at(index).plane, index));
}

/* derived name: how far the model sways off its place, nothing without a target
 * (0x105441e to 0x1054528) */
static inline Float4A swayOf(const Object013f9a30 &step, const FadeModel01052d30 &model)
{
    if (!step.target())
        return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    const float weight = blendTo013d43c0(step.blends().sway.current, step.blends().sway.start,
                                         step.target()->sway, easedWeight013d43c0(step.time()));
    const FadeOwned01052d30 &owned = *model.owned;
    return Float4A((owned.unknown1cb0.x + owned.unknown1ca0.x) * weight,
                   (owned.unknown1cb0.y + owned.unknown1ca0.y) * weight,
                   (owned.unknown1cb0.z + owned.unknown1ca0.z) * weight, 1.0f);
}

/* derived names: what one of the two members is placed with: the target's entry it
 * follows, the lists of FUN_010532f0, and the entry's frame (0x70 bytes, two at
 * rsp+0x430 and rsp+0x4a0: 0x10555b9 to 0x10556e9) */
struct Reach010532f0 { /* derived name */

    Reach010532f0(int entry_, const Array01343a80<Box00ff2bf0> *boxes_,
                  const Array01343a80<Cut010532f0> *cuts_,
                  const Array01343a80<Element01063ac0> *triangles_, int unknown20_,
                  const Array01343a80<Frame016c1128> *frames_)
        : entry(entry_), boxes(boxes_), cuts(cuts_), triangles(triangles_), unknown20(unknown20_),
          unknown30(0.0f, 0.0f, 0.0f, 0.0f), unknown60(0), frames(frames_)
    {
    }

    int entry;                                       /* +0x0: 11 or 20 */
    const Array01343a80<Box00ff2bf0> *boxes;         /* +0x8 */
    const Array01343a80<Cut010532f0> *cuts;          /* +0x10 */
    const Array01343a80<Element01063ac0> *triangles; /* +0x18 */
    int unknown20;                                   /* +0x20: the member's +0x80 */
    Float4A unknown30;                               /* +0x30 */
    Frame016c1128 frame;                             /* +0x40: the entry's */
    int unknown60;                                   /* +0x60 */
    const Array01343a80<Frame016c1128> *frames;      /* +0x68 */
};

/* derived name: a frame at no offset, unturned (six sites, 0x1055456 to 0x10555a4,
 * the array's block read once at each) */
static inline void resetFrame(Frame016c1128 &frame)
{
    frame.unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    frame.resetSecond();
}

/* derived names: the step of the model's fade: its rate's period, its root
 * frame, the target's entries 2 and 6 placed; with +0x40c clear only the
 * reset (FUN_01053020) */
// NONMATCHING: written to 0x1055e5b of its 36,107 bytes (round 2372D): the head, the triangles, a box about each, where
// four planes cut them, and what the two members are placed with, the entry's frame in it. Not written: the switch on a
// member's state and all behind it, the three calls of FUN_013f77a0 among it (0x105709d, 0x10573b2, 0x10589e8), and what
// only that reads: `period` (this compile drops its loop and its store, 0x105332a to 0x1053392) with the five values made
// of it (0x1055685 to 0x105571e), the ints 15 and 24 (0x105567b). The slots and the registers wait on the rest.
void Object01052d30::FUN_010532f0(const FadeState016c1040 *state)
{
    const float period = model->owner28->rateOf(model->name30)->values.period;
    Frame016c1128 root;
    placeAtRoot(root, *model);
    if (!model->unknown220->unknown28)
        return;
    state->placeEntry(2);
    state->placeEntry(6);
    if (!unknown40c) {
        FUN_01053020();
        return;
    }

    /* the triangles about the model: the record's faces first */
    Array01343a80<Element01063ac0> triangles(128);
    const Record01052d30 *record = record400;
    const unsigned faces = record->entries8.size();
    for (int i = 0; i < faces; ++i) {
        const Entry01347230 &face = record->entries8.at(i);
        for (int j = 0; j < (face.unknown40 != 0 ? 2 : 1); ++j) {
            appendFace(triangles, *record, i, j);
        }
    }

    /* then what a query over the object at +0x410 finds */
    {
        Array01343a80<Record01368c90> records;
        Object0021e350 query;
        query.FUN_0021e410(unknown410.get(), &records, 0);
        const Record00220c10 *last = query.found().end();
        for (const Record00220c10 *found = query.found().begin(); found != last; ++found)
            FUN_01063ac0(&triangles, Element01063ac0(*found));
    }

    /* a box about each triangle, a little larger than it */
    Array01343a80<Box00ff2bf0> boxes(triangles.size());
    const Element01063ac0 *end = triangles.end();
    for (const Element01063ac0 *triangle = triangles.begin(); triangle != end; ++triangle) {
        boxes.pushOwned(boxAbout(*triangle));
    }

    /* where four planes, one above the other and each turned about the frame's x
     * axis, cut them */
    Array01343a80<Cut010532f0> cuts;
    if (member470.target()) {
        Frame016c1128 frame;
        placeAtRoot(frame, *model);
        const Vector4Loop &offset =
            blendTo013d43c0(member470.blends().offset.current, member470.blends().offset.start,
                            member470.target()->offset, easedWeight013d43c0(member470.time()));
        const Float4A moved = turned(frame.unknown10.xyzw,
                                     Float4(offset.v[0], offset.v[1], offset.v[2], offset.v[3]));
        frame.unknown0.x += moved.x;
        frame.unknown0.y += moved.y;
        frame.unknown0.z += moved.z;
        const Float4A sway = swayOf(member470, *model);
        frame.unknown0.x -= sway.x;
        frame.unknown0.y -= sway.y;
        frame.unknown0.z -= sway.z;
        const float height =
            blendTo013d43c0(member470.blends().height.current, member470.blends().height.start,
                            member470.target()->height, easedWeight013d43c0(member470.time()));
        const Float4A middle(frame.unknown0.x + lane(VECTOR_Y.v, 0) * height,
                             frame.unknown0.y + lane(VECTOR_Y.v, 1) * height,
                             frame.unknown0.z + lane(VECTOR_Y.v, 2) * height, 1.0f);
        const Float4A thickness(lane(VECTOR_Y.v, 0) * 0.2f, lane(VECTOR_Y.v, 1) * 0.2f,
                                lane(VECTOR_Y.v, 2) * 0.2f, 0.0f);
        Float4A across;
        FUN_01343bb0(&across, Float4A(1.0f, 1e-5f, 0.0f, 1.0f), frame.unknown10.xyzw);
        Float4A along;
        FUN_01343bb0(&along, Float4A(0.0f, 1e-5f, 1.0f, 1.0f), frame.unknown10.xyzw);
        const Vector4Loop heights =
            blendTo013d43c0(member470.blends().heights.current, member470.blends().heights.start,
                            member470.target()->heights, easedWeight013d43c0(member470.time()));
        const Vector4Loop angles =
            blendTo013d43c0(member470.blends().angles.current, member470.blends().angles.start,
                            member470.target()->angles, easedWeight013d43c0(member470.time()));
        for (int i = 0; i < 4; ++i) {
            const Float4A point(middle.x + lane(VECTOR_Y.v, 0) * heights.v[i],
                                middle.y + lane(VECTOR_Y.v, 1) * heights.v[i],
                                middle.z + lane(VECTOR_Y.v, 2) * heights.v[i], 1.0f);
            const Float4A axis = axisY(frame.unknown10.xyzw);
            const Float4A side = axisX(frame.unknown10.xyzw);
            const Object00206a90 turn(side.x, side.y, side.z, -angles.v[i]);
            Float4A normal;
            FUN_01343bb0(&normal, axis, turn.rotation);
            Box00ff2bf0 box;
            box.add(point.x, point.y, point.z);
            box.grow(fabsf(across.x), fabsf(across.y), fabsf(across.z));
            box.grow(fabsf(along.x), fabsf(along.y), fabsf(along.z));
            box.grow(fabsf(thickness.x), fabsf(thickness.y), fabsf(thickness.z));
            for (int j = 0; j < triangles.size(); ++j) {
                if (box.meets(boxes.at(j)))
                    appendCut(cuts, point, normal, triangles, j);
            }
        }
    }

    /* the two members' ints from the model, both read first (0x1055307, 0x105530d) */
    const int firstValue = model->owned->unknownee0;
    const int secondValue = model->owned->unknownf18;
    members10[0].unknown80 = firstValue;
    members10[1].unknown80 = secondValue;

    /* a frame for each of 34 parts, six of them set again */
    Array01343a80<Frame016c1128> frames;
    frames.resize(34);
    resetFrame(frames.at(27));
    resetFrame(frames.at(2));
    resetFrame(frames.at(3));
    resetFrame(frames.at(4));
    resetFrame(frames.at(5));
    resetFrame(frames.at(6));

    /* what each member is placed with, then each by its entry's frame */
    Reach010532f0 first(11, &boxes, &cuts, &triangles, members10[0].unknown80, &frames);
    Reach010532f0 second(20, &boxes, &cuts, &triangles, members10[1].unknown80, &frames);
    Reach010532f0 *const reaches[2] = {&first, &second};
    for (int i = 0; i < 2; ++i) {
        Reach010532f0 &reach = *reaches[i];
        const FadeTargetEntry013d2490 &entry = state->owner->target->entries[reach.entry];
        state->placeEntry(reach.entry);
        reach.frame = entry.unknown50;
    }
}
