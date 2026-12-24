/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_box00ff2bf0.h"
#include "tlg_game_chain010efa90.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_element01063ac0.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016d5570.h"
#include "tlg_game_object016d5528.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_localframe.h"
#include "tlg_game_name.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_query013da830.h"
#include "tlg_game_object013f7390.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016c0f78.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_reach013df660.h"
#include "tlg_game_rotation.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_vector.h"

/* derived name: a vector less its part along a normal (leaf_01062bd0.cpp) */
void FUN_01062bd0(Float4 &out, const Float4 &v, float nx, float ny, float nz);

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
void FUN_013f74d0(Object013f7390 *self, const Object016b85e0 *entity) /* derived name */
{
    if (!entity)
        return;
    Slot013f7390 &slot = self->slots[0];
    slot.frame.unknown0 = entity->unknown120;
    slot.frame.unknown10.xyzw = entity->unknown140.xyzw;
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

/* derived name: tlg_game_placeframe.h's place, the placed frame handed back by value: made
 * from two whole vectors, both words of each loaded ahead of its stores (0x13f788e to
 * 0x13f78a4, 0x13f78a8 to 0x13f78e5) */
static inline Frame016c1128 placedUnder(const Frame016c1128 &under, const Frame016c1128 &local)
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
    return Frame016c1128(Float4A(static_cast<const Float4Data &>(placed.unknown0)),
                         Float4A(static_cast<const Float4Data &>(placed.unknown10.xyzw)));
}

/* derived names: the first slot's frame as a pose into out: the vectors at
 * +0x0 and +0x40, a position and a rotation, placed under it; with the slot's
 * int zero, the zero position and this file's VECTOR_W */
// File-local, the frame returned by value: its three calls are all in FUN_010532f0 (0x105709d, 0x10573b2, 0x10589e8).
static Frame016c1128 FUN_013f77a0(const Object013f7390 *self) /* derived name */
{
    const Slot013f7390 &slot = self->slots[0];
    if (slot.count == 0) {
        return Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), Float4A(VECTOR_W));
    }
    return placedUnder(slot.frame, Frame016c1128(self->unknown0, self->unknown40.xyzw));
}

/* derived names: the class whose vtable is at 0x16d55b8 (leaf_013f9340.cpp,
 * where its destructor emits the vtable), 0x350 bytes (`mov edi, 0x350`
 * before operator new at 0x13f791d): the collection at +0x10 (its count at
 * +0x10, its object at +0x20 made by 0x2148f0 with two zeros), three frames
 * from +0x2e0, then two ints (one qword store of 0x100000000 at +0x340; the
 * caller FUN_010532f0 tests the one at +0x344 on the list's last entry). */
class Object013f9340 /* derived name */
{
  public:
    /* the collection cleared, then reset() clears it again with the ints */
    Object013f9340()
    {
        results.clear();
        reset();
    }

    virtual ~Object013f9340();

    void reset() /* derived name */
    {
        results.clear();
        unknown340 = 0.0f;
        unknown344 = 1;
    }

    /* the data are FUN_010532f0's to read and write (0x10563fb, 0x1056407, 0x1056662) */
    Results013da830 results; /* +0x10: made from a hit by FUN_010532f0 (0x105578f) */
    float unknown340;        /* +0x340: 1.0f at 0x1056407, a time taken off it at 0x1056868 */
    int unknown344;          /* +0x344 */
};

/* derived name: a new entry made and added at the end of the list
 * (FUN_010532f0 at 0x1058a55, when the list is empty or its last entry's
 * int at +0x344 is clear), the entry returned */
// NONMATCHING: 321 bytes for 337, the list at +0x8 the base's: the base loads this file's VECTOR_W again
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

/* derived names: a rotation's logarithm, w zero, and the rotation of a sum of them, in place
 * (func_00f84b30.cpp, leaf_013d99a0.cpp) */
void FUN_013d9730(Float4A *out, const Float4A &rotation);
Float4A &FUN_013d99a0(Float4A &value);

/* derived names: a position and a rotation as plain floats: the rotation is copied unaligned
 * out of the frame it was made in and into its share (0x13f7ce1, 0x13f7d0d) */
struct Pose013f7a70 { /* derived name */
    Float4Data position;
    Float4Data rotation;
};

/* derived names: a rotation and its part of an average (32 bytes: 0x13f7d18, 0x13f7ddd), at
 * rest this file's VECTOR_W, read again for each of the eight (0x13f7aa7 to 0x13f7b4e), the part
 * left unset */
struct Share013f7a70 { /* derived name */

    Share013f7a70()
    {
        rotation = VECTOR_W.floats();
    }

    Float4A rotation;
    float weight; /* +0x10 */
};

/* derived name: the frame a query's results hold, made at rest (zero, this file's VECTOR_W copied
 * whole) and found: the same instructions at 0x13f7c39 to 0x13f7c7d and in the list's step at
 * 0x105677d to 0x10567bb. Returned by value (inferred): at both sites it lies apart from the frame
 * FUN_00f861d0 makes behind it (rbp-0x180 and -0x1a0; rsp+0x1570 and +0x3e0), though it is not
 * read behind that call: a value of the caller's expression, no local of the branch */
static inline Frame016c1128 frameOf(const Results013da830 &results)
{
    /* the rotation is copied whole, as it is behind the call: one address serves both (0x13f7c41,
     * kept over the call in r12: 0x13f7c64, 0x13f7c77) */
    Frame016c1128 frame(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
    results.FUN_013da610(frame);
    return frame;
}

/* derived name: a frame moved toward the one a query's results hold, by a weight; toward itself
 * where they hold none (0x13f7baf to 0x13f7cb2) */
static inline Pose013f7a70 movedToward(Results013da830 &results, const Frame016c1128 &from,
                                       float weight)
{
    Frame016c1128 to(from);
    if (results.holds() && results.FUN_013da3f0())
        to = frameOf(results);
    JointFrame013eb0a0 between;
    FUN_00f861d0(between, from, to, weight);
    const Pose013f7a70 pose = {between.position, between.rotation};
    return pose;
}

/* derived name: a rotation replaced in place with its logarithm and returned, as FUN_013d99a0
 * replaces one with its rotation (leaf_013d99a0.cpp: the same text about its own callee). In line
 * at both sites of the call: 0x13f7db5 to 0x13f7dd0 and 0xf86015 to 0xf86030 (FUN_00f859b0) */
static inline Float4A &toLogarithm(Float4A &value)
{
    Float4A result;
    FUN_013d9730(&result, value);
    value = result;
    return value;
}

/* derived name: the average of rotations by their weights: their logarithms summed, the sum's
 * rotation (0x13f7d53 to 0x13f7e05) */
static inline void averageOf(Float4A &average, const Share013f7a70 *shares, unsigned count)
{
    Float4A sum(0.0f, 0.0f, 0.0f, 0.0f);
    for (unsigned i = 0; i < count; ++i) {
        Float4A rotation(shares[i].rotation);
        toLogarithm(rotation);
        const float weight = shares[i].weight;
        sum.set(sum.x + rotation.x * weight, sum.y + rotation.y * weight,
                sum.z + rotation.z * weight, sum.w + rotation.w * weight);
    }
    average = FUN_013d99a0(sum);
}

/* derived names: the frame along the list from one: that frame moved toward each entry's by the
 * entry's value, the first eight entries averaged with equal parts, the position's w zero; the
 * frame itself for an empty list. Inline, as step() is (inferred): the result's address does not
 * come back in rax (0x13f7e82), so the link saw a function of its own; none of the three calls reads
 * one (0x1056431, 0x1056968, 0x1058794) */
inline Frame016c1128 Object016d5528::FUN_013f7a70(const Frame016c1128 &from) const
{
    if (!entries.size())
        return from;
    Share013f7a70 shares[8];
    const unsigned count = entries.size() < 8 ? entries.size() : 8;
    const float share = 1.0f / count;
    Float4A position(0.0f, 0.0f, 0.0f, 0.0f);
    for (unsigned i = 0; i < count; ++i) {
        Object013f9340 *entry = entries.at(i);
        const Pose013f7a70 pose = movedToward(entry->results, from, entry->unknown340);
        position.x += pose.position.x;
        position.y += pose.position.y;
        position.z += pose.position.z;
        shares[i].rotation.data() = pose.rotation;
        shares[i].weight = share;
    }
    JointFrame013eb0a0 average;
    average.rotation = VECTOR_W.floats();
    average.position = Float4A(position.x * share, position.y * share, position.z * share, 0.0f);
    averageOf(average.rotation, shares, count);
    return Frame016c1128(average.position, average.rotation);
}

/* derived names: the step of a list. The last entry that holds finds its frame again (its
 * results cleared first when they hold nothing: 0x105657f) and keeps the value it is given
 * (0x105681d); the frame FUN_00f861d0 makes between the two is not read behind the call
 * (0x10567f6 to 0x105682f). Then an entry let go loses the step's period and goes when
 * nothing of its value is left (0x1056850 to 0x1056940); one that holds is passed over, its
 * value not looked at (the branch of 0x105685e goes to the count) */
inline void Object016d5528::step(const Frame016c1128 &from, float value, float period)
{
    if (!entries.size())
        return;
    Object013f9340 *last = this->last();
    if (last && last->unknown344) {
        Results013da830 &results = last->results;
        if (!results.holds())
            results.clear();
        if (results.holds())
            results.FUN_013da3f0();
        Frame016c1128 to(from);
        if (results.holds() && results.FUN_013da3f0())
            to = frameOf(results);
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, from, to, value);
        last->unknown340 = value;
    }

    /* the index is unsigned (compared so at 0x1056890 and 0x1056940, extended again for at() at each
     * step, 0x1056850); the size is a value of its own, held through the steps (eax) and read again
     * behind a removal alone (0x1056926), whose way back is the outer one: that it is a named local
     * is inferred from that nest, no second site read */
    for (unsigned i = 0, count = entries.size(); i < count;) {
        if (!entries.at(i)->unknown344) {
            entries.at(i)->unknown340 -= period;
            if (entries.at(i)->unknown340 <= 0.0f) {
                if (Object013f9340 *entry = entries.at(i)) {
                    entry->Object013f9340::~Object013f9340();
                    operator delete(entry);
                }
                entries.at(i) = 0;
                entries.removeAt(i);
                count = entries.size();
                continue;
            }
        }
        ++i;
    }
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

/* the angles of aim() taken back: the direction made of their tangent, sine and cosine, brought to
 * length one and to the distance; the depth turned about as there (0x1057946) */
inline Float4A Object013f7070::place() const
{
    if (unknown50 == 0)
        return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    const float x = tanf(unknown48 * (3.14159265f / 180.0f));
    const float y = sinf(unknown44 * (3.14159265f / 180.0f));
    const float z = cosf(unknown44 * (3.14159265f / 180.0f));
    const float length = sqrtf(x * x + z * z + y * y);
    const float depth = z * unknown4c / length;
    return Float4A(x * unknown4c / length, y * unknown4c / length, unknown54 != 0 ? -depth : depth,
                   1.0f);
}

/* the depth is turned about for the member whose int at +0x54 is set: five sites, the tests at 0x1055bd7,
 * 0x1056556, 0x1057152 (its body begins at 0x10570bb, behind the frame placed), 0x1057c1b and 0x1058110 */
inline void Object013f7070::aim(const Frame016c1128 &root, const Float4A &point)
{
    /* the w is stored ahead of the three differences, which are made before the first of them is
     * stored (0x10564fe to 0x105652f); the x of the point handed back is copied as an int (0x105653d) */
    const Float4A offset(pointInto(root, point));
    const float y = offset.y;
    const float z = offset.z;
    const float depth = unknown54 != 0 ? -z : z;
    unknown44 = atan2f(y, depth) * (180.0f / 3.14159265f);
    const float x = offset.x; /* read behind the first angle (0x10585bd) */
    unknown48 = atan2f(x, sqrtf(depth * depth + y * y)) * (180.0f / 3.14159265f);
    unknown4c = sqrtf(x * x + z * z + y * y);
    unknown50 = 1;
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
    model->owned->homingHandSubRatio = 0.0f;
}

/* derived names: the triangle `j` of the fan a record's face is, unless the face
 * is not to be met. The base has the corners of the three functions below in one
 * slot of its frame (rsp+0x4a0 at 0x1053794, 0x1053e9c, 0x1054e03): the inliner joins
 * the arrays of one type of different inlined functions. The points are read
 * through the caller's face, its address formed once outside the loop over `j`
 * (0x1053731 to 0x105375e); the flag and the object through the record at each
 * (0x105380c). The face's points stand in the triangle in reverse (0x105382c to 0x1053862), its object read before
 * them (0x1053824). The plane is the one through the corners, its normal zero for
 * a triangle with no area (the square of its length against 1e-5f * 1e-5f,
 * 0x14dc7bc) */
static inline void appendFace(Array01343a80<Element01063ac0> &triangles, const Entry01347230 &face,
                              const Record01052d30 &record, int i, int j)
{
    const Vector01063ac0 corners[3] = {Vector01063ac0(face.points[j + 2]),
                                       Vector01063ac0(face.points[j + 1]),
                                       Vector01063ac0(face.points[0])};
    if (record.entries8.at(i).words.flags & 0x200000)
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
    /* the corners' own array: three whole moves (0x1054c9f to 0x1054cc0), each lane read from it at
     * its call (0x1054ce3, 0x1054d0c, 0x1054e11) */
    Vector01063ac0 corners[3];
    for (int i = 0; i < 3; ++i)
        corners[i] = triangle.corners[i];
    Vector01063ac0 first(0.0f, 0.0f, 0.0f, 0.0f);
    Vector01063ac0 second(0.0f, 0.0f, 0.0f, 0.0f);
    Vector01063ac0 third(0.0f, 0.0f, 0.0f, 0.0f);
    int crossed = 0;
    if (FUN_01063fa0(&first, corners[1], point.x, point.y, point.z, normal.x, normal.y, normal.z,
                     corners[0].x, corners[0].y, corners[0].z))
        crossed |= 1;
    if (FUN_01063fa0(&second, corners[2], point.x, point.y, point.z, normal.x, normal.y, normal.z,
                     corners[1].x, corners[1].y, corners[1].z))
        crossed |= 2;
    if (crossed != 3 && FUN_01063fa0(&third, corners[0], point.x, point.y, point.z, normal.x,
                                     normal.y, normal.z, corners[2].x, corners[2].y, corners[2].z))
        crossed |= 4;
    if (!crossed)
        return;
    Vector01063ac0 points[3] = {Vector01063ac0(0.0f, 0.0f, 0.0f, 0.0f),
                                Vector01063ac0(0.0f, 0.0f, 0.0f, 0.0f),
                                Vector01063ac0(0.0f, 0.0f, 0.0f, 0.0f)};
    unsigned count = 0;
    if (crossed & 1) {
        points[count] = first;
        ++count;
    }
    if (crossed & 2) {
        points[count] = second;
        ++count;
    }
    if (crossed & 4) {
        points[count] = third;
        ++count;
    }
    if (count != 2)
        return;
    cuts.pushOwned(Cut010532f0(points[0], points[1], triangles.at(index).plane, index));
}

/* derived names: a vector's x, y and z raised or lowered by another's, the three made before any is
 * stored and w neither read nor written: tlg_game_float4_operators.h's for the aligned vector (the
 * sums 0x10543dc to 0x1054415, the differences 0x1054524 to 0x1054548) */
static inline Float4A &operator+=(Float4A &sum, const Float4A &by)
{
    const float x = sum.x + by.x;
    const float y = sum.y + by.y;
    const float z = sum.z + by.z;
    sum.x = x;
    sum.y = y;
    sum.z = z;
    return sum;
}

static inline Float4A &operator-=(Float4A &left, const Float4A &by)
{
    const float x = left.x - by.x;
    const float y = left.y - by.y;
    const float z = left.z - by.z;
    left.x = x;
    left.y = y;
    left.z = z;
    return left;
}

/* derived name: how far the model sways off its place, nothing without a target
 * (0x105441e to 0x1054528) */
static inline Float4A swayOf(const Object013f9a30 &step, const FadeModel01052d30 &model)
{
    if (!step.target())
        return Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    const float weight = blendTo013d43c0(
        step.blends().applySlopeStandOffset.current, step.blends().applySlopeStandOffset.start,
        step.target()->applySlopeStandOffset, easedWeight013d43c0(step.time()));
    const FadeOwned01052d30 &owned = *model.owned;
    return Float4A((owned.unknown1ca0.x + owned.unknown1cb0.x) * weight,
                   (owned.unknown1ca0.y + owned.unknown1cb0.y) * weight,
                   (owned.unknown1ca0.z + owned.unknown1cb0.z) * weight, 1.0f);
}

/* derived name: normalized() (tlg_game_vector.h) with another vector where the length is under
 * the epsilon: the three limits stand in registers together, each tested for the divisor and
 * again for the choice, whose lanes are read through the address chosen (0x1059632 to
 * 0x1059729; the same form in func_0113d440.cpp) */
static inline Float4A normalizedOr(const Float4 &v, const Float4A &otherwise) /* derived name */
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    bool shorter[4]; /* derived name */
    for (int i = 0; i < 4; ++i)
        shorter[i] = length < lane(VECTOR_EPSILON.v, i);
    const Float4A divisor =
        select(Float4A(length, length, length, length), VECTOR_ONE.floats(), shorter);
    return select(Float4A(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w),
                  otherwise, shorter);
}

/* derived name: a share eased in over its first half and out over its second (two sites:
 * 0x10597f4 to 0x10598e0, 0x105ad05 to 0x105ae40) */
static inline float easeInOutSine(float x) /* derived name */
{
    using fade013e7030::easeInSine;
    using fade013e7030::easeOutSine;
    return x < 0.5f ? easeInSine(x * 2.0f) * 0.5f : easeOutSine((x - 0.5f) * 2.0f) * 0.5f + 0.5f;
}

/* derived name: a blended vector turned by a rotation, copied into the turned point a lane at a
 * time: each lane is stored before the next is read (0x1054399 to 0x10543c2; the same in
 * FUN_0105c000 at 0x105c21b) */
static inline Float4A turnedOffset(const Float4A &rotation, const Vector4Loop &offset)
{
    Float4A point(static_cast<const Float4Data &>(offset));
    const Float4A &moved = *FUN_0134b990(&rotation, &point);
    return Float4A(moved.x, moved.y, moved.z, moved.w);
}

/* derived name: a frame moved by a vector turned by its own rotation: its place is read ahead of the
 * turn and kept over the call, the turned lanes added where they lie (two sites: 0x1059026 to
 * 0x1059068, 0x105a0ec to 0x105a12e, the lanes kept from 0x1058e69 and 0x1059f38; the same in
 * FUN_0105db20 at 0x105df96 to 0x105dfd3) */
static inline void moveTurned(Frame016c1128 &frame, const Vector4Loop &offset)
{
    const Float4A place = frame.unknown0;
    Float4A point(static_cast<const Float4Data &>(offset));
    const Float4A &moved = *FUN_0134b990(&frame.unknown10.xyzw, &point);
    const float x = place.x + moved.x;
    const float y = place.y + moved.y;
    const float z = place.z + moved.z;
    frame.unknown0.x = x;
    frame.unknown0.y = y;
    frame.unknown0.z = z;
}

/* derived name: a direction turned back by a rotation, in a local of its own (two sites:
 * 0x105a582 to 0x105a5c1, 0x105a604 to 0x105a643); it is a 16-aligned vector, read by two
 * 8-byte loads */
static inline Float4 turnedBack(const Quaternion &rotation, const Float4A &direction)
{
    Float4A point(direction.x, direction.y, direction.z, direction.w);
    const Float4A &back = *FUN_0135b050(&rotation, &point);
    return Float4(back.x, back.y, back.z, back.w);
}

extern Type00503fb0 *D_5814e08; /* the character's type, registered "CustomProxyExt" */

/* derived names: a vector for each of the two members and a word of zero behind them, which
 * nothing here reads. The class is inferred from its stores. The vectors clear themselves: what is
 * left of that is the second's and the word's, 20 bytes from +0x10 on (0x105b949 to 0x105b95e;
 * twice in FUN_00f40940, 0xf457fd and 0xf45808 to 0xf45818), the first's is gone under its value */
struct SideVectors010532f0 { /* derived name */

    SideVectors010532f0(const Float4A &first, const Float4A &second) : unknown20(0)
    {
        values[0].floats() = first;
        values[1].floats() = second;
    }

    Vector4 values[2]; /* +0x0 */
    int unknown20;     /* +0x20 */
};

/* derived names: a value for each of the two members and a word of zero behind them, which nothing
 * here reads, as SideVectors010532f0 has: the two reaches (rsp+0x410, the word at 0x105564b) and the
 * two pivot entries (rsp+0x520, the word at 0x1055666). The class is inferred from its stores: an
 * array of three would clear eight bytes behind the two addresses, the base clears four */
template <typename T> struct MemberPair010532f0 { /* derived name */

    MemberPair010532f0(T first, T second) : last(0)
    {
        values[0] = first;
        values[1] = second;
    }

    T values[2];
    int last;
};

/* derived names: what one of the two members is placed with: the target's entry it
 * follows, the lists of FUN_010532f0, and the entry's frame (0x70 bytes, two at
 * rsp+0x430 and rsp+0x4a0: 0x10555b9 to 0x10556e9) */
struct Reach010532f0 { /* derived name */

    Reach010532f0(int entry_, const Array01343a80<Box00ff2bf0> *boxes_,
                  const Array01343a80<Cut010532f0> *cuts_,
                  const Array01343a80<Element01063ac0> *triangles_, float unknown20_,
                  Array01343a80<Frame016c1128> *frames_)
        : entry(entry_), boxes(boxes_), cuts(cuts_), triangles(triangles_), unknown20(unknown20_),
          slide(0.0f, 0.0f, 0.0f, 0.0f), unknown60(0), frames(frames_)
    {
    }

    /* derived name: a frame turned by degrees about an axis (five sites: 0x1059b5c, 0x1059c17,
     * 0x1059cb3, 0x1059d5c, 0x1059dfd); the turn has a slot of its own beside the one it is
     * made in (rsp+0x3c0 to rsp+0x3e0), the frames are read behind it (0x1059bcc) */
    void turnFrame(int index, const Float4A &axis, float degrees)
    {
        Float4A turn;
        turn = Object00206a90(axis.x, axis.y, axis.z, degrees).rotation;
        rotateBy(frames->at(index).unknown10.xyzw, turn);
    }

    int entry;                                       /* +0x0: 11 or 20 */
    const Array01343a80<Box00ff2bf0> *boxes;         /* +0x8 */
    const Array01343a80<Cut010532f0> *cuts;          /* +0x10 */
    const Array01343a80<Element01063ac0> *triangles; /* +0x18 */
    float unknown20;                                 /* +0x20: the member's +0x80 */
    Float4A slide;       /* +0x30: what the root is moved by (0x105ba81, summed at 0x105bdae) */
    Frame016c1128 frame; /* +0x40: the entry's */
    int unknown60;       /* +0x60: set when the member has its place */
    Array01343a80<Frame016c1128> *frames; /* +0x68: turned (0x1059bcc to 0x1059bf7) */
};

extern Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */
extern Type00503fb0 *D_5945e10; /* derived name */
extern Type00503fb0 *D_5948180; /* derived name: RenderExt's type */

/* derived name: an object's node, none unless it is a component of one of three types; a null
 * object is asked for here too, behind the test of who hands it over (0x1057ff2 behind
 * 0x1057fe4, 0x1058168 behind 0x105815e: that the test is a function's own is inferred, and that
 * the object is handed over as its root class, as Result013685a0::setKind() has it) */
static inline Object016b85e0 *nodeOf(const Object016b9108 *found)
{
    if (found && (isKindOf(found->type, D_5946a58) || isKindOf(found->type, D_5945e10) ||
                  isKindOf(found->type, D_5948180)))
        return static_cast<const Object01343880 *>(found)->node;
    return 0;
}

/* derived name: the node of what a hit found, the second component where there is no
 * first; with neither the arm of the second ends at once (0x1057fe7, 0x1058161) (two
 * sites: 0x1056184 with 0x1057fcf to 0x1058064, and 0x1058136 to 0x10581d4) */
static inline Object016b85e0 *nodeOf(const QuerySource013da830 &hit)
{
    const Object016b9108 *found;
    if (hit.component)
        found = hit.component;
    else if (hit.component8)
        found = hit.component8;
    else
        return 0;
    return nodeOf(found);
}

void FUN_01063f20(float *value, float target, float step); /* derived name; leaf_01063f20.cpp */

/* derived name: not written (0x1056157, 0x1056368) */
void FUN_0021d210(const Element01063ac0 *triangle, QuerySource013da830 *hit, void *unknown48,
                  Object016b9108 *object, const Float4A &unknown5, int unknown50,
                  const Frame016c1128 *frame);

/* derived name: a limb of the state's bent to its target: the entries of its end, its root and
 * its middle (0x105be9c with 30, 28, 29; 0x105beb3 with 33, 31, 32) */
void FUN_01062fb0(FadeState016c1040 *fade, int end, int root, int middle);

/* derived name: the frame along a member's list from one, its last entry given a value
 * while it holds; the frame itself for an empty list (two sites: 0x10563c8 to 0x10565eb
 * with 1.0f, 0x1058711 to 0x1058794 and 0x1055839 with the member's +0x80) */
static inline Frame016c1128 frameAlong(const Object016d5528 &list, const Frame016c1128 &from,
                                       float value)
{
    if (Object013f9340 *last = list.last()) {
        if (last->unknown344)
            last->unknown340 = value;
        return list.FUN_013f7a70(from);
    }
    return from;
}

/* derived name: from one value to another by the eased share. Two calls, one in each arm of the
 * height's test: each reads its two values at their own offsets ahead of the sine (0x105ac97 and
 * 0x105ac9f, 0x105acdd and 0x105ace5), and the division, the last statement the arms could share,
 * stands behind their joint (0x105acf9): what follows it is the two calls' one text. That it is a
 * function is inferred from the two */
static inline float blendInOutSine(float from, float to, float along) /* derived name */
{
    const float eased = easeInOutSine(along);
    return from * (1.0f - eased) + to * eased;
}

/* derived names: a critically damped spring over a step, the speed first, solved at the
 * step's end: a position, then a rotation with its goal turned to the value's side. Three
 * sites in FUN_010532f0, the same instructions at each (0x1056e67 to 0x1057099, 0x105717b to
 * 0x10573ad, 0x10587ba to 0x10589e4) */
static inline void spring(Float4A &value, const Float4A &goal, Float4A &speed, float pull,
                          float step)
{
    const float ease = pull * step;
    const float pulled = ease * pull;
    const float damping = 1.0f / ((ease + 1.0f) * (ease + 1.0f));
    /* the value read ahead of the goal, as the rotation's is (0x1056e78, 0x1056e88, 0x1056e9c) */
    const Float4 from(static_cast<const Float4Data &>(value));
    const float speedX = ((goal.x - from.x) * pulled + speed.x) * damping;
    const float speedY = ((goal.y - from.y) * pulled + speed.y) * damping;
    const float speedZ = ((goal.z - from.z) * pulled + speed.z) * damping;
    speed.x = speedX;
    speed.y = speedY;
    speed.z = speedZ;
    value.x = speedX * step + from.x;
    value.y = speedY * step + from.y;
    value.z = speedZ * step + from.z;
}

/* derived name: the rotation's, over the object that holds it: its fields are read and written at
 * their own offsets where they are used: the goal behind the arm that assigns it (0x1056f75,
 * 0x1057281), the speed behind the goal's test, read and stored (0x1056ffb and 0x105700f,
 * 0x105730f), where the address of a reference given to the function would be made ahead of the
 * test. That it is a function is inferred from its three sites */
static inline void springRotation(Object013f7390 &object, float step)
{
    const float pull = object.rotationPull;
    const float ease = pull * step;
    const float divisor = ease + 1.0f; /* ahead of the test: 0x1056f66, 0x1057272, 0x10588b3 */
    const Float4 from(static_cast<const Float4Data &>(object.unknown40.xyzw));
    const Float4Data &to = object.goalRotation.xyzw;
    if (from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w < 0.0f)
        object.goalRotation.xyzw = Float4A(-to.x, -to.y, -to.z, -to.w);
    const float pulled = ease * pull;
    const float damping = 1.0f / (divisor * divisor);
    const Float4A next(((to.x - from.x) * pulled + object.rotationSpeed.x) * damping,
                       ((to.y - from.y) * pulled + object.rotationSpeed.y) * damping,
                       ((to.z - from.z) * pulled + object.rotationSpeed.z) * damping,
                       ((to.w - from.w) * pulled + object.rotationSpeed.w) * damping);
    object.rotationSpeed = next;
    const Float4 turned(next.x * step + from.x, next.y * step + from.y, next.z * step + from.z,
                        next.w * step + from.w);
    const float size =
        turned.x * turned.x + turned.y * turned.y + turned.z * turned.z + turned.w * turned.w;
    const float scale = size - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(size) : 0.0f;
    object.unknown40.xyzw =
        Float4A(turned.x * scale, turned.y * scale, turned.z * scale, turned.w * scale);
}

/* derived name: a frame at no offset, unturned (six sites, 0x1055456 to 0x10555a4,
 * the array's block read once at each) */
static inline void resetFrame(Frame016c1128 &frame)
{
    frame.unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    frame.resetSecond();
}

/* derived name: a place and a rotation made from a frame taken into another's space: less that
 * one's place, turned back by its rotation. The hold's object, or its goal, is placed under its
 * slot so at five sites, one sequence at each, the two stores with it (0x10569b3 to 0x1056ad1,
 * 0x1056b51 to 0x1056c9e, 0x1056cf3 to 0x1056e40, 0x1057a7f to 0x1057b7a, 0x10582f7 to 0x1058404).
 * That they stand in a function of their own is inferred from the one slot of the first four
 * (rsp+0x560) */
static inline void placeUnder(Float4A &place, Quaternion &rotation, const Frame016c1128 &frame,
                              const Frame016c1128 &parent)
{
    const Frame016c1128 wanted =
        underRotation(offsetFrom(frame, parent.unknown0), parent.unknown10);
    place = wanted.unknown0;
    rotation = wanted.unknown10;
}

/* derived name: how hard the object is drawn to its place and to its turn. Both are read ahead of the
 * first one's store at 0x1056b26, 0x1056b2c, 0x1056b32 and at 0x105828c, 0x1058298, 0x105829f */
static inline void setPulls(Object013f7390 &hand, float position, float rotation)
{
    hand.positionPull = position;
    hand.rotationPull = rotation;
}

/* derived name: the member in state 0: a place looked for, and what it is found on taken hold of
 * (0x1055fac to 0x1056187, 0x1057667 to 0x1057691) */
inline bool Object01052d30::findHold(const FadeState016c1040 *state, Object013f7070 &member,
                                     Reach010532f0 &reach, int index)
{
    Frame016c1128 found;
    int cut;
    if (FUN_0105f430(&found, &cut, state, member, reach, 0, index)) {
        reach.unknown60 = 1;
        reach.frame = found;
        const Element01063ac0 &triangle = reach.triangles->at(reach.cuts->at(cut).triangle);
        QuerySource013da830 hit;
        FUN_0021d210(&triangle, &hit, triangle.unknown48, triangle.object,
                     Float4A(0.0f, 0.0f, 0.0f, 0.0f), triangle.unknown50, &found);
        FUN_013f74d0(&member.unknown100, nodeOf(hit));
        return true;
    }
    FUN_013f74d0(&member.unknown100, model->unknown230);
    return false;
}

inline int Object01052d30::takeHold(const FadeState016c1040 *state, Object013f7070 &member,
                                    Reach010532f0 &reach, int index)
{
    Frame016c1128 found;
    int cut;
    if (FUN_0105f430(&found, &cut, state, member, reach, 1, index)) {
        reach.unknown60 = 1;
        reach.frame = found;
        const Element01063ac0 &triangle = reach.triangles->at(reach.cuts->at(cut).triangle);
        QuerySource013da830 hit;
        FUN_0021d210(&triangle, &hit, triangle.unknown48, triangle.object,
                     Float4A(0.0f, 0.0f, 0.0f, 0.0f), triangle.unknown50, &found);
        FUN_013f74d0(&member.unknown100, nodeOf(hit));
        if (reach.unknown20 <= 0.98f)
            return 2;
        const FadePull01052d30 *pull = model->unknown220->unknown28;
        if (!pull)
            return 3;
        const float step = model->owner28->rateOf(model->name30)->values.period;
        Object013f7390 &hand = member.unknown100;
        setPulls(hand, pull->position, pull->rotation);
        if (hand.slots[0].count != 0) {
            placeUnder(hand.goal, hand.goalRotation, reach.frame, hand.slots[0].frame);
        }

        spring(hand.unknown0, hand.goal, hand.speed, hand.positionPull, step);
        springRotation(hand, step);

        reach.frame = FUN_013f77a0(&hand);

        /* the list's last entry while it holds, else a new one; what it
                         * found is looked for again where it holds nothing (0x1058a1f to
                         * 0x1058a7c, 0x105572c to 0x105578f) */
        Object013f9340 *entry = member.member58.last();
        if (!entry || !entry->unknown344)
            entry = member.member58.FUN_013f7910();
        Results013da830 &results = entry->results;
        if (!results.holds() || !results.FUN_013da3f0()) {
            results.clear();
            /* the frame as it stands, copied half by half: both halves are read back from the
             * addresses its other copies use (0x1055773, 0x1055780; made once at 0x1055e30 and
             * 0x1055e34). That the copy is a named one is inferred */
            const Frame016c1128 placed = reach.frame;
            results.run(hit, Vector4(placed.unknown0), Vector4(placed.unknown10.xyzw));
        }
        return 0;
    }
    FUN_013f74d0(&member.unknown100, model->unknown230);
    return 3;
}

/* derived name: the record of HomingHandTarget's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of target (leaf_00f8c790.cpp) */
extern const char *D_16c2ae0[4];

/* an object of the type at 0x58222f8 named "TouchWallTarget" and the kind's name, its +0xa0 the world
 * and its +0x30 set, put in the member's reference. FUN_00f3bc70's form (func_00f509e0.cpp) */
inline Ref00503fb0<HomingHandTarget> Object01052d30::touchTarget(int kind)
{
    AtomicRef0045c470<HomingHandTarget> &slot = members10[kind].target;
    if (!slot.get()) {
        Ref00503fb0<HomingHandTarget> made(static_cast<HomingHandTarget *>(D_5945a38->object(
            Name(String01331840("TouchWallTarget%s", (unsigned)kind < 4 ? D_16c2ae0[kind] : 0)),
            D_58222f8)));
        made.get()->unknowna0 = D_5938c40->world.get();
        made.get()->allowPAOverwrite = 1;
        slot.set(made.get());
    }
    return Ref00503fb0<HomingHandTarget>(slot.get());
}

/* derived name: the member in state 2: turned to the surface it holds, and what becomes of the
 * hold: 0 let go, 1 begun again, 2 kept (0x1055804 to 0x1055b09) */
inline int Object01052d30::keepHold(const FadeState016c1040 *state, Object013f7070 &member,
                                    Reach010532f0 &reach, int index)
{
    const Frame016c1128 held = frameAlong(member.member58, reach.frame, 1.0f);
    const int answer = FUN_0105c000(Vector4(held.unknown0), 1, index, 0);
    if (Object013f9340 *last = member.member58.last()) {
        Vector013685a0 up;
        up = last->results.set.records130[1].unknown40;
        const FadeTargetEntry013d2490 &place = state->owner->target->entries[reach.entry];
        state->placeEntry(reach.entry);
        const Frame016c1128 now = frameAlong(member.member58, reach.frame, reach.unknown20);
        reach.frame.unknown10 = FUN_0105db20(place.unknown50, Vector4(now.unknown0), up, index);
        /* the parent of the node the set follows: two loads, 0x10558ca and 0x10558d6 */
        FUN_013f74d0(&member.unknown100, last->results.set.node38.get()->parent);
    } else {
        FUN_013f74d0(&member.unknown100, model->unknown230);
    }

    if (reach.unknown20 < 0.02f) {
        if (Object013f9340 *last = member.member58.last())
            last->unknown344 = 0;
        unknown418 = 0.0f;
        reach.unknown60 = 1;
        return 1;
    }
    if (unknown418 > 0.0f) {
        unknown418 -= model->owner28->rateOf(model->name30)->values.period;
        if (unknown418 > 0.0f) {
            reach.unknown60 = 1;
            return 2;
        }
        if (Object013f9340 *last = member.member58.last())
            last->unknown344 = 0;
        return 0;
    }
    if (answer == 1) {
        unknown418 = 0.15f;
        reach.unknown60 = 1;
        return 2;
    }
    if (answer == 0) {
        reach.unknown60 = 1;
        return 2;
    }
    if (Object013f9340 *last = member.member58.last())
        last->unknown344 = 0;
    unknown418 = 0.0f;
    return 0;
}

/* derived name: how far the member is to the side of the root's frame, and how far the body leans
 * and the root slides after it (0x1059e90 to 0x105ba97): one entry, one end, a target's test and a
 * frame of its own. That it is a function is inferred from the side: an int at its two uses
 * (0x105b13a and 0x105b13d to 0x105b149, 0x105b965) beside the loop's whole counter (0x1058c12) */
inline void Object01052d30::leanAfter(const Object013f7070 &member, Reach010532f0 &reach, int index)
{
    if (!member470.target())
        return;

    Frame016c1128 frame;
    placeAtRoot(frame, *model);
    const Vector4Loop &offset = blendTo013d43c0(
        member470.blends().basePosOffset.current, member470.blends().basePosOffset.start,
        member470.target()->basePosOffset, easedWeight013d43c0(member470.time()));
    moveTurned(frame, offset);
    const float &rollStartAngle = blendTo013d43c0(
        member470.blends().rollStartAngle.current, member470.blends().rollStartAngle.start,
        member470.target()->rollStartAngle, easedWeight013d43c0(member470.time()));
    const float &rollMidAngle = blendTo013d43c0(
        member470.blends().rollMidAngle.current, member470.blends().rollMidAngle.start,
        member470.target()->rollMidAngle, easedWeight013d43c0(member470.time()));
    const float &rollEndAngle = blendTo013d43c0(
        member470.blends().rollEndAngle.current, member470.blends().rollEndAngle.start,
        member470.target()->rollEndAngle, easedWeight013d43c0(member470.time()));
    const float &rollStartDistance = blendTo013d43c0(
        member470.blends().rollStartDistance.current, member470.blends().rollStartDistance.start,
        member470.target()->rollStartDistance, easedWeight013d43c0(member470.time()));
    const float &rollMidDistance = blendTo013d43c0(
        member470.blends().rollMidDistance.current, member470.blends().rollMidDistance.start,
        member470.target()->rollMidDistance, easedWeight013d43c0(member470.time()));
    const float &rollEndDistance = blendTo013d43c0(
        member470.blends().rollEndDistance.current, member470.blends().rollEndDistance.start,
        member470.target()->rollEndDistance, easedWeight013d43c0(member470.time()));
    const Float4A &place = member.unknown20.unknown0;
    const float height = pointInto(frame, place).y;
    const Float4 toMember(place.x - frame.unknown0.x, place.y - frame.unknown0.y,
                          place.z - frame.unknown0.z, place.w);
    const Float4A front = axisZ(frame.unknown10.xyzw);
    Float4A beside;
    FUN_01062bd0(beside.unaligned(), toMember, front.x, front.y, front.z);
    const float side = turnedBack(frame.unknown10, beside).x;
    const Float4A up = axisY(frame.unknown10.xyzw);
    Float4A level;
    FUN_01062bd0(level.unaligned(), toMember, up.x, up.y, up.z);
    const float ahead = turnedBack(frame.unknown10, level).z; /* read at 0x105b8b4 */
    const float &rollStartHeight = blendTo013d43c0(
        member470.blends().rollStartHeight.current, member470.blends().rollStartHeight.start,
        member470.target()->rollStartHeight, easedWeight013d43c0(member470.time()));
    const float &rollMidHeight = blendTo013d43c0(
        member470.blends().rollMidHeight.current, member470.blends().rollMidHeight.start,
        member470.target()->rollMidHeight, easedWeight013d43c0(member470.time()));
    const float &rollEndHeight = blendTo013d43c0(
        member470.blends().rollEndHeight.current, member470.blends().rollEndHeight.start,
        member470.target()->rollEndHeight, easedWeight013d43c0(member470.time()));
    const float &rollHeightRatioStart = blendTo013d43c0(
        member470.blends().rollHeightRatioStart.current,
        member470.blends().rollHeightRatioStart.start, member470.target()->rollHeightRatioStart,
        easedWeight013d43c0(member470.time()));
    const float &rollHeightRatioMid = blendTo013d43c0(
        member470.blends().rollHeightRatioMid.current, member470.blends().rollHeightRatioMid.start,
        member470.target()->rollHeightRatioMid, easedWeight013d43c0(member470.time()));
    const float &rollHeightRatioEnd = blendTo013d43c0(
        member470.blends().rollHeightRatioEnd.current, member470.blends().rollHeightRatioEnd.start,
        member470.target()->rollHeightRatioEnd, easedWeight013d43c0(member470.time()));
    const float &rollWeightPelvis = blendTo013d43c0(
        member470.blends().rollWeightPelvis.current, member470.blends().rollWeightPelvis.start,
        member470.target()->rollWeightPelvis, easedWeight013d43c0(member470.time()));
    const float &rollWeightRoot = blendTo013d43c0(
        member470.blends().rollWeightRoot.current, member470.blends().rollWeightRoot.start,
        member470.target()->rollWeightRoot, easedWeight013d43c0(member470.time()));
    const float &rollWeightSpine = blendTo013d43c0(
        member470.blends().rollWeightSpine.current, member470.blends().rollWeightSpine.start,
        member470.target()->rollWeightSpine, easedWeight013d43c0(member470.time()));
    const float &rollWeightSpine1 = blendTo013d43c0(
        member470.blends().rollWeightSpine1.current, member470.blends().rollWeightSpine1.start,
        member470.target()->rollWeightSpine1, easedWeight013d43c0(member470.time()));
    const float &rollWeightSpine2 = blendTo013d43c0(
        member470.blends().rollWeightSpine2.current, member470.blends().rollWeightSpine2.start,
        member470.target()->rollWeightSpine2, easedWeight013d43c0(member470.time()));
    const float &rollWeightSpine3 = blendTo013d43c0(
        member470.blends().rollWeightSpine3.current, member470.blends().rollWeightSpine3.start,
        member470.target()->rollWeightSpine3, easedWeight013d43c0(member470.time()));
    /* the share of the distance the member's height leaves (0x105ac61 to 0x105ae54) */
    float ratio;
    if (height < rollMidHeight) {
        ratio = blendInOutSine(
            rollHeightRatioStart, rollHeightRatioMid,
            ((rollStartHeight > height ? rollStartHeight : height) - rollStartHeight) /
                (rollMidHeight - rollStartHeight));
    } else {
        ratio = blendInOutSine(rollHeightRatioMid, rollHeightRatioEnd,
                               ((height < rollEndHeight ? height : rollEndHeight) - rollMidHeight) /
                                   (rollEndHeight - rollMidHeight));
    }
    const float distance = ratio * fabsf(side);
    /* in to the middle distance, out from it (0x105ae76 to 0x105af90) */
    float lean;
    if (distance < rollMidDistance) {
        lean = fade013e7030::easeInSine(
            ((rollStartDistance > distance ? rollStartDistance : distance) - rollStartDistance) /
            (rollMidDistance - rollStartDistance));
    } else {
        lean = fade013e7030::easeOutSine(
            ((distance < rollEndDistance ? distance : rollEndDistance) - rollMidDistance) /
            (rollEndDistance - rollMidDistance));
    }
    /* the pelvis, the root and the spine leaned (0x105af90 to 0x105b26d) */
    static const int D_1523f60[6] = {27, 2, 3, 4, 5, 6};
    const Float4A axes[6] = {VECTOR_Y.floats(), VECTOR_X.floats(), VECTOR_X.floats(),
                             VECTOR_Y.floats(), VECTOR_Y.floats(), VECTOR_Y.floats()};
    const float weights[6] = {rollWeightPelvis, rollWeightRoot,   rollWeightSpine,
                              rollWeightSpine1, rollWeightSpine2, rollWeightSpine3};
    /* three words set in the frame at each member, the zero ahead of the two signs (0x105b113,
     * then 0x105b125 to 0x105b12f; FUN_00f40940 the same: 0xf44c11, then 0xf44c5d), where an
     * array with an initialiser of constants is a table of the file's */
    float signs[3];
    signs[2] = 0.0f;
    signs[0] = 1.0f;
    signs[1] = -1.0f;
    const float leaned = reach.unknown20 * 0.3f;
    for (int k = 0; k < 6; ++k) {
        const float angle = distance < rollMidDistance
                                ? rollStartAngle * (1.0f - lean) + rollMidAngle * lean
                                : rollMidAngle * (1.0f - lean) + rollEndAngle * lean;
        const Object00206a90 turn(axes[k].x, axes[k].y, axes[k].z,
                                  angle * leaned * weights[k] * signs[index]);
        rotateBy(reach.frames->at(D_1523f60[k]).unknown10.xyzw, turn.rotation);
    }
    /* the root slides out to the member's side and down, by its distance as it leans, less
     * where the member is well ahead or behind (0x105b26d to 0x105ba97) */
    const float &rootSlideStartDistance = blendTo013d43c0(
        member470.blends().rootSlideStartDistance.current,
        member470.blends().rootSlideStartDistance.start, member470.target()->rootSlideStartDistance,
        easedWeight013d43c0(member470.time()));
    const float &rootSlideMidDistance = blendTo013d43c0(
        member470.blends().rootSlideMidDistance.current,
        member470.blends().rootSlideMidDistance.start, member470.target()->rootSlideMidDistance,
        easedWeight013d43c0(member470.time()));
    const float &rootSlideEndDistance = blendTo013d43c0(
        member470.blends().rootSlideEndDistance.current,
        member470.blends().rootSlideEndDistance.start, member470.target()->rootSlideEndDistance,
        easedWeight013d43c0(member470.time()));
    const float &rootSlideHorizontalStartOffset = blendTo013d43c0(
        member470.blends().rootSlideHorizontalStartOffset.current,
        member470.blends().rootSlideHorizontalStartOffset.start,
        member470.target()->rootSlideHorizontalStartOffset, easedWeight013d43c0(member470.time()));
    const float &rootSlideVerticalStartOffset = blendTo013d43c0(
        member470.blends().rootSlideVerticalStartOffset.current,
        member470.blends().rootSlideVerticalStartOffset.start,
        member470.target()->rootSlideVerticalStartOffset, easedWeight013d43c0(member470.time()));
    const float &rootSlideHorizontalMidOffset = blendTo013d43c0(
        member470.blends().rootSlideHorizontalMidOffset.current,
        member470.blends().rootSlideHorizontalMidOffset.start,
        member470.target()->rootSlideHorizontalMidOffset, easedWeight013d43c0(member470.time()));
    const float &rootSlideVerticalMidOffset = blendTo013d43c0(
        member470.blends().rootSlideVerticalMidOffset.current,
        member470.blends().rootSlideVerticalMidOffset.start,
        member470.target()->rootSlideVerticalMidOffset, easedWeight013d43c0(member470.time()));
    const float &rootSlideHorizontalEndOffset = blendTo013d43c0(
        member470.blends().rootSlideHorizontalEndOffset.current,
        member470.blends().rootSlideHorizontalEndOffset.start,
        member470.target()->rootSlideHorizontalEndOffset, easedWeight013d43c0(member470.time()));
    const float &rootSlideVerticalEndOffset = blendTo013d43c0(
        member470.blends().rootSlideVerticalEndOffset.current,
        member470.blends().rootSlideVerticalEndOffset.start,
        member470.target()->rootSlideVerticalEndOffset, easedWeight013d43c0(member470.time()));
    /* the downward offset is made ahead of the outward one: inferred from the pair's lanes, outward
     * low and down high at both arms (0x105b78c to 0x105b7b2, 0x105b842 to 0x105b86f), the low one
     * read at 0x105b955 and the high one at 0x105ba22 */
    float down;
    float outward;
    if (distance < rootSlideMidDistance) {
        const float share = fade013e7030::easeOutSine(
            ((rootSlideStartDistance > distance ? rootSlideStartDistance : distance) -
             rootSlideStartDistance) /
            (rootSlideMidDistance - rootSlideStartDistance));
        down = rootSlideVerticalStartOffset * (1.0f - share) + rootSlideVerticalMidOffset * share;
        outward =
            rootSlideHorizontalStartOffset * (1.0f - share) + rootSlideHorizontalMidOffset * share;
    } else {
        const float share = fade013e7030::easeInSine(
            ((distance < rootSlideEndDistance ? distance : rootSlideEndDistance) -
             rootSlideMidDistance) /
            (rootSlideEndDistance - rootSlideMidDistance));
        down = rootSlideVerticalMidOffset * (1.0f - share) + rootSlideVerticalEndOffset * share;
        outward =
            rootSlideHorizontalMidOffset * (1.0f - share) + rootSlideHorizontalEndOffset * share;
    }
    const float away = fabsf(ahead);
    const float near = away < 0.0f ? 0.0f : (away < 0.5f ? away : 0.5f);
    const float slid = ratio * reach.unknown20 * (1.0f - fade013e7030::easeOutSine(near / 0.5f));
    const Float4A across = axisX(frame.unknown10.xyzw);
    /* the first member's side is against the axis (0x105b986 to 0x105b9dd) */
    const SideVectors010532f0 sides(Float4A(-across.x, -across.y, -across.z, across.w), across);
    const Float4A &way = sides.values[index].floats();
    const float amount = outward * slid;
    const Float4 aside(way.x * amount, way.y * amount, way.z * amount, 0.0f);
    const Float4A above = axisY(frame.unknown10.xyzw);
    const float drop = down * slid;
    reach.slide =
        Float4A(aside.x - above.x * drop, aside.y - above.y * drop, aside.z - above.z * drop, 0.0f);
}

/* derived names: the step of the model's fade: its rate's period, its root
 * frame, the target's entries 2 and 6 placed; with +0x40c clear only the
 * reset (FUN_01053020) */
// NONMATCHING: the whole body is written (round 2398D); what differs is named by part in the rounds' notes.
void Object01052d30::FUN_010532f0(FadeState016c1040 *state)
{
    const float period = model->owner28->rateOf(model->name30)->values.period;
    Frame016c1128 root;
    placeAtRoot(root, *model);
    /* kept for the loop's body (rsp+0x1b0, made at 0x10534d6, read at 0x1056b1e and 0x1056cc0) */
    const FadePull01052d30 *const pulls = model->unknown220->unknown28;
    if (!pulls)
        return;
    /* the entry 2's reference is kept over the whole step (rsp+0xa8, made at 0x1053513 and
     * 0x1053595, read at 0x105bd6e) */
    const FadeTargetEntry013d2490 &rootEntry = state->owner->target->entries[2];
    state->placeEntry(2);
    /* the frame the members are seen from: its address is taken ahead of the call that places it
     * (0x1053580), kept over the loop (rsp+0x1b8) and read at seven sites (0x1055b86, 0x1056505,
     * 0x1057100, 0x105758f, 0x1057a06, 0x1057bc1, 0x10580bc) */
    const FadeTargetEntry013d2490 &seat = state->owner->target->entries[6];
    state->placeEntry(6);
    if (!unknown40c) {
        FUN_01053020();
        return;
    }

    /* the triangles about the model: the record's faces first */
    Array01343a80<Element01063ac0> triangles(128);
    const Record01052d30 *record = record400;
    const unsigned faces = record->entries8.size();
    for (unsigned i = 0; i < faces; ++i) {
        const Entry01347230 &face = record->entries8.at(i);
        for (int j = 0; j < (face.unknown40 != 0 ? 2 : 1); ++j) {
            appendFace(triangles, face, *record, i, j);
        }
    }

    /* then what a query over the object at +0x410 finds */
    {
        Array01343a80<Record01368c90> records;
        Object0021e350 query;
        query.FUN_0021e410(unknown410.get(), &records, 0);
        const Record00220c10 *last = query.found().end();
        for (const Record00220c10 *found = query.found().begin(); found != last; ++found) {
            const Element01063ac0 triangle(found->corners[0], found->corners[1], found->corners[2],
                                           found->plane, 0, found->unknown40, found->mark.index);
            FUN_01063ac0(&triangles, triangle);
        }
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
        const Vector4Loop &offset = blendTo013d43c0(
            member470.blends().basePosOffset.current, member470.blends().basePosOffset.start,
            member470.target()->basePosOffset, easedWeight013d43c0(member470.time()));
        frame.unknown0 += turnedOffset(frame.unknown10.xyzw, offset);
        frame.unknown0 -= swayOf(member470, *model);
        const float height = blendTo013d43c0(
            member470.blends().diskHeight.current, member470.blends().diskHeight.start,
            member470.target()->diskHeight, easedWeight013d43c0(member470.time()));
        const Float4A middle(frame.unknown0.x + lane(VECTOR_Y.v, 0) * height,
                             frame.unknown0.y + lane(VECTOR_Y.v, 1) * height,
                             frame.unknown0.z + lane(VECTOR_Y.v, 2) * height, 1.0f);
        const Float4A thickness(lane(VECTOR_Y.v, 0) * 0.2f, lane(VECTOR_Y.v, 1) * 0.2f,
                                lane(VECTOR_Y.v, 2) * 0.2f, 0.0f);
        /* the two axes are objects of this block: each is stored ahead of its own call (0x1054674,
         * 0x10546b8) in a slot that other objects take behind it (rsp+0x410 at 0x1055656, rsp+0x3d0
         * at 0x105589e and 0x1056342), where a temporary of the call keeps a slot of its own */
        const Float4A acrossAxis(1.0f, 1e-5f, 0.0f, 1.0f); /* derived name */
        Float4A turnedAcross;
        FUN_01343bb0(&turnedAcross, acrossAxis, frame.unknown10.xyzw);
        const Float4 across(turnedAcross); /* read at the call: 0x1054682 to 0x10546d3 */
        const Float4A alongAxis(0.0f, 1e-5f, 1.0f, 1.0f); /* derived name */
        Float4A turnedAlong;
        FUN_01343bb0(&turnedAlong, alongAxis, frame.unknown10.xyzw);
        const Float4 along(turnedAlong); /* 0x10546e1 to 0x105473a */
        const Vector4Loop heights = blendTo013d43c0(
            member470.blends().diskOffsetsVec.current, member470.blends().diskOffsetsVec.start,
            member470.target()->diskOffsetsVec, easedWeight013d43c0(member470.time()));
        const Vector4Loop angles = blendTo013d43c0(member470.blends().diskSlopeAnglesVec.current,
                                                   member470.blends().diskSlopeAnglesVec.start,
                                                   member470.target()->diskSlopeAnglesVec,
                                                   easedWeight013d43c0(member470.time()));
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
            for (unsigned j = 0; j < triangles.size(); ++j) {
                if (box.meets(boxes.at(j)))
                    appendCut(cuts, point, normal, triangles, j);
            }
        }
    }

    /* the two members' values from the model, both read first (0x1055307, 0x105530d) */
    const float firstValue = model->owned->unknownee0;
    const float secondValue = model->owned->unknownf18;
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
    const MemberPair010532f0<Reach010532f0 *> reaches(&first, &second);
    /* the entries whose place in the members' own is their targets' pivot (0x105567b, 0x1058c12) */
    const MemberPair010532f0<int> pivotEntries(15, 24);
    const float share = 1.0f < period * 10.0f ? 1.0f : period * 10.0f;
    const float kept = 1.0f - share;
    const float follow = period * 0.6f; /* rsp+0xb0, made at 0x1055685 */
    for (int i = 0; i < 2; ++i) {
        Reach010532f0 &reach = *reaches.values[i];
        Object013f7070 &member = members10[i]; /* its place made first, 0x1055d3c */
        const FadeTargetEntry013d2490 &entry = state->owner->target->entries[reach.entry];
        state->placeEntry(reach.entry);
        reach.frame = entry.unknown50;

        /* 0 but where a case gives 1: 0x1058532 and 0x105866e clear it for case 0, read at 0x1055e83 */
        float goal = 0.0f;
        switch (member.unknown40) {
        case 0:
            if (findHold(state, member, reach, i)) {
                member.unknown40 = 1;
                member.aim(seat.unknown50, member.unknown20.unknown0);
                member.unknown1e0 = 1;
            }
            break;
        case 1: {
            const int next = takeHold(state, member, reach, i);
            if (next == 0)
                member.unknown40 = 2;
            else if (next == 3)
                member.unknown40 = 3;
            goal = 1.0f;
            break;
        }
        case 2: {
            const int next = keepHold(state, member, reach, i);
            /* 1 stands first: 0's test is ahead of 1's and 1's arm behind both (0x1055b11 to
             * 0x1055b5f), a switch of two values whose last case is the arm that follows */
            if (next == 1) {
                member.unknown40 = 0;
                member.aim(seat.unknown50, member.unknown20.unknown0);
            } else if (next == 0) {
                member.unknown40 = 3;
            }
            goal = 1.0f;
            break;
        }
        case 3:
            if (Object013f9340 *last = member.member58.last())
                last->unknown344 = 0;
            FUN_013f74d0(&member.unknown100, model->unknown230);
            if (reach.unknown20 < 0.01f) {
                member.unknown40 = 0;
                member.aim(seat.unknown50, member.unknown20.unknown0);
            }
            break;
        }
        /* kept for the target below (rsp+0x1e0, made at 0x1055eca, read at 0x1058d41) */
        const float weight = member.unknown84.w * kept + goal * share;
        member.unknown84.w = weight;

        /* the member's list, then the frame along it (0x1055ed3 to 0x1056950) */
        member.member58.step(reach.frame, reach.unknown20, period * 2.0f);
        /* the place alone is taken from the frame along the list: one store behind the call, the
         * rotation read again as it stood (0x1056968 to 0x1056989, 0x10569ce) */
        reach.frame.unknown0 = member.member58.FUN_013f7a70(reach.frame).unknown0;

        /* just taken hold of, the member's object starts at the frame (0x105698d to 0x1056adb) */
        if (member.unknown1e0 != 0 && member.unknown100.slots[0].count != 0) {
            placeUnder(member.unknown100.unknown0, member.unknown100.unknown40, reach.frame,
                       member.unknown100.slots[0].frame);
        }

        /* the object drawn to the frame, harder while it holds; the member is where the object is */
        /* both are made ahead of the test, behind the site above, which stores through the member
         * (0x1056ac2): the member's frame at 0x1056ae3, kept at rsp+0x240 and read at 0x10570ab,
         * 0x1057b8b and 0x1057da9; its object at 0x1056af5 */
        Frame016c1128 &placed = member.unknown20;
        Object013f7390 &hand = member.unknown100;
        if (member.unknown40 == 2) {
            setPulls(hand, pulls->heldPosition, pulls->heldRotation);
            if (hand.slots[0].count != 0) {
                placeUnder(hand.goal, hand.goalRotation, reach.frame, hand.slots[0].frame);
            }
            spring(hand.unknown0, hand.goal, hand.speed, hand.positionPull, period);
            springRotation(hand, period);
            placed = FUN_013f77a0(&hand);
            member.aim(seat.unknown50, placed.unknown0);
        } else {
            setPulls(hand, pulls->position, pulls->rotation);
            if (hand.slots[0].count != 0) {
                placeUnder(hand.goal, hand.goalRotation, reach.frame, hand.slots[0].frame);
            }
            spring(hand.unknown0, hand.goal, hand.speed, hand.positionPull, period);
            springRotation(hand, period);
            placed = FUN_013f77a0(&hand);
            if (reach.unknown60 == 0) {
                /* no place found: the member is drawn to where its entry is seen from the seat
                 * (the entry kept at rsp+0x230 and rsp+0x260, its frame at rsp+0x210),
                 * its object with it (0x105753c to 0x1057b7e) */
                Float4A offset(pointInto(seat.unknown50, entry.unknown50.unknown0));
                if (member.unknown50 != 0) {
                    const float y = offset.y;
                    const float z = offset.z;
                    const float depth = member.unknown54 != 0 ? -z : z;
                    const float across = atan2f(y, depth) * (180.0f / 3.14159265f);
                    const float x = offset.x;
                    const float up =
                        atan2f(x, sqrtf(depth * depth + y * y)) * (180.0f / 3.14159265f);
                    const float distance = sqrtf(x * x + z * z + y * y);
                    FUN_01063f20(&member.unknown44, across, follow);
                    FUN_01063f20(&member.unknown48, up, follow);
                    FUN_01063f20(&member.unknown4c, distance, follow);
                    offset = member.place();
                }
                /* taken out of the seat's frame as it was taken in: the turned point is the
                 * helper's own local, in the slot pointInto()'s had (0x10579bf to 0x1057a54) */
                placed.unknown0 = static_cast<const Float4Data &>(
                    pointOutOf(seat.unknown50.unknown0, seat.unknown50.unknown10, offset));
                if (hand.slots[0].count != 0) {
                    placeUnder(hand.unknown0, hand.unknown40, placed, hand.slots[0].frame);
                }
            }
            member.aim(seat.unknown50, placed.unknown0);
        }
        member.unknown1e0 = 0;

        /* let go when the place it has come to is refused (0x1057d7c to 0x1057dcd) */
        if (member.unknown40 == 1 || member.unknown40 == 2) {
            if (FUN_0105c000(Vector4(placed.unknown0), 1, i, 1))
                member.unknown40 = 3;
        }

        /* the hand's target put where the member is (0x1057de0 to 0x1058dd3) */
        if (reach.unknown20 > 0.0f) {
            HomingHandTarget *const target = touchTarget(i).get();
            target->wristModifyAxis = 0;
            target->position = placed.unknown0;
            target->rotation = placed.unknown10.xyzw;
            target->enableLimit = pulls->enableLimit;
            const FadeTargetEntry013d2490 &pivot =
                state->owner->target->entries[pivotEntries.values[i]];
            state->placeEntry(pivotEntries.values[i]);
            target->pivot = static_cast<const Float4Data &>(
                pointInto(entry.unknown50, pivot.unknown50.unknown0));
            target->absoluteRatio = weight;
            model->targetsPlaced[i] = 1;
            FadeOwned01052d30 *const owned = model->owned;
            owned->homingHandSubRatio =
                1.0f -
                (owned->influenceRt > owned->influenceLf ? owned->influenceRt : owned->influenceLf);
            target->influence = owned->homingHandSubRatio * reach.unknown20;
        }

        /* where the member is about the upright axis of the model's root, that moved by the
         * blended offset, and how far the body twists after it (0x1058dd7 to 0x1059e90) */
        if (member470.target()) {
            Frame016c1128 frame;
            placeAtRoot(frame, *model);
            const Vector4Loop &offset = blendTo013d43c0(
                member470.blends().basePosOffset.current, member470.blends().basePosOffset.start,
                member470.target()->basePosOffset, easedWeight013d43c0(member470.time()));
            moveTurned(frame, offset);
            /* each is kept by its address and read again behind the calls (0x10597b1, 0x10597b9) */
            const float &maxTwistAngle = blendTo013d43c0(
                member470.blends().maxTwistAngle.current, member470.blends().maxTwistAngle.start,
                member470.target()->maxTwistAngle, easedWeight013d43c0(member470.time()));
            const float &twistStartAngle = blendTo013d43c0(
                member470.blends().twistStartAngle.current,
                member470.blends().twistStartAngle.start, member470.target()->twistStartAngle,
                easedWeight013d43c0(member470.time()));
            const float &twistEndAngle = blendTo013d43c0(
                member470.blends().twistEndAngle.current, member470.blends().twistEndAngle.start,
                member470.target()->twistEndAngle, easedWeight013d43c0(member470.time()));
            const float &twistWeightRoot = blendTo013d43c0(
                member470.blends().twistWeightRoot.current,
                member470.blends().twistWeightRoot.start, member470.target()->twistWeightRoot,
                easedWeight013d43c0(member470.time()));
            const float &twistWeightSpine = blendTo013d43c0(
                member470.blends().twistWeightSpine.current,
                member470.blends().twistWeightSpine.start, member470.target()->twistWeightSpine,
                easedWeight013d43c0(member470.time()));
            const float &twistWeightSpine1 = blendTo013d43c0(
                member470.blends().twistWeightSpine1.current,
                member470.blends().twistWeightSpine1.start, member470.target()->twistWeightSpine1,
                easedWeight013d43c0(member470.time()));
            const float &twistWeightSpine2 = blendTo013d43c0(
                member470.blends().twistWeightSpine2.current,
                member470.blends().twistWeightSpine2.start, member470.target()->twistWeightSpine2,
                easedWeight013d43c0(member470.time()));
            const float &twistWeightSpine3 = blendTo013d43c0(
                member470.blends().twistWeightSpine3.current,
                member470.blends().twistWeightSpine3.start, member470.target()->twistWeightSpine3,
                easedWeight013d43c0(member470.time()));
            const float &twistForceCloseToWall = blendTo013d43c0(
                member470.blends().twistForceCloseToWall.current,
                member470.blends().twistForceCloseToWall.start,
                member470.target()->twistForceCloseToWall, easedWeight013d43c0(member470.time()));
            const Float4A &place = placed.unknown0;
            const Float4 toMember(place.x - frame.unknown0.x, place.y - frame.unknown0.y,
                                  place.z - frame.unknown0.z, place.w);
            const Float4A up = axisY(frame.unknown10.xyzw);
            Float4 level;
            FUN_01062bd0(level, toMember, up.x, up.y, up.z);
            /* the angle in degrees between the way to the member and the frame's z axis, as a
             * share of the way from the second angle to the third (0x105959e to 0x10597f0) */
            /* an object of this block, the one axisZ() returns: its second half is read behind the
             * first two stores (0x10595da), and its slot is taken by other objects too (rsp+0x3d0 at
             * 0x10546b8, 0x105589e, 0x1056342 and 0x105a528) */
            const AxisValue01353470 forward = axisZ(frame.unknown10.xyzw); /* derived name */
            const Float4A way = normalizedOr(level, forward);
            const Float4A front = axisZ(frame.unknown10.xyzw);
            const float cosine = way.x * front.x + way.y * front.y + way.z * front.z;
            const float angle =
                acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
            const float held = angle < twistStartAngle
                                   ? twistStartAngle
                                   : (angle < twistEndAngle ? angle : twistEndAngle);
            const float eased =
                easeInOutSine((held - twistStartAngle) / (twistEndAngle - twistStartAngle));
            Object016b85e0 *const node = model->unknown230;
            if (node) {
                const Object016ac7c8 *const character =
                    static_cast<const Object016ac7c8 *>(node->component(D_5814e08));
                if (character) {
                    float amount = eased * reach.unknown20;
                    /* a wall on the member's side, nearer than half a metre, turns the body too
                     * (0x1059977 to 0x10599fa): the first member's is the right */
                    const WallSensor &wall = character->sensors.wall;
                    if ((i == 0 ? wall.isDetectRight : wall.isDetectLeft) != 0) {
                        const float distance = i == 0 ? wall.distanceToRight : wall.distanceToLeft;
                        const float near =
                            distance < 0.2f ? 0.2f : (distance < 0.5f ? distance : 0.5f);
                        const float forced =
                            (1.0f - (near - 0.2f) / (0.5f - 0.2f)) * twistForceCloseToWall;
                        amount = amount > forced ? amount : forced;
                    }
                    const float step = model->owner28->rateOf(model->name30)->values.period * 20.0f;
                    const float drawn = 1.0f < step ? 1.0f : step;
                    member.unknown84.x = member.unknown84.x * (1.0f - drawn) + amount * drawn;

                    /* the root and the first of the spine about the upright axis, the three
                     * above them about their own x: both axes and the five weights are read
                     * ahead of the first turn (0x1059ac2 to 0x1059b1a), the most degrees again
                     * at each (0x1059b90, 0x1059c42, 0x1059cd6, 0x1059d7f, 0x1059e20) */
                    const Float4A upright(VECTOR_Y.floats());
                    const Float4A across(VECTOR_X.floats());
                    const float rootWeight = twistWeightRoot;
                    const float spineWeight = twistWeightSpine;
                    const float spine1Weight = twistWeightSpine1;
                    const float spine2Weight = twistWeightSpine2;
                    const float spine3Weight = twistWeightSpine3;
                    const float twist = amount * (i == 0 ? -1.0f : 1.0f);
                    if (rootWeight >= 1e-5f)
                        reach.turnFrame(2, upright, rootWeight * twist * maxTwistAngle);
                    if (spineWeight >= 1e-5f)
                        reach.turnFrame(3, upright, spineWeight * twist * maxTwistAngle);
                    if (spine1Weight >= 1e-5f)
                        reach.turnFrame(4, across, spine1Weight * twist * maxTwistAngle);
                    if (spine2Weight >= 1e-5f)
                        reach.turnFrame(5, across, spine2Weight * twist * maxTwistAngle);
                    if (spine3Weight >= 1e-5f)
                        reach.turnFrame(6, across, spine3Weight * twist * maxTwistAngle);
                }
            }
        }

        leanAfter(member, reach, i);

        /* the hand's place kept beside the one it has now (0x105ba97 to 0x105bb39) */
        member.unknown100.slots[1] = member.unknown100.slots[0];
    }

    /* the pelvis, the root and the spine as the two members turned them. One site over a list: the
     * addresses of the product and of the copied turn are made once (0x105bb61, 0x105bb69) and handed
     * over at each of the six (0x105bb79 to 0x105bd1b); that it is a loop is inferred from that. Both
     * are values of this function's own statement: their slots, rsp+0x280 and rsp+0x290, hold nothing
     * else in it */
    static const int turnedParts[6] = {27, 2, 3, 4, 5, 6};
    for (int i = 0; i < 6; ++i)
        state->setTurn(turnedParts[i], product(frames.at(turnedParts[i]).unknown10,
                                               state->targetRotation(turnedParts[i])));
    /* the root moved by both slides (0x105bd98 to 0x105be11): its place is copied, w with it
     * (0x105bda8, ahead of the sums), and the entry it goes to is read behind the first of them
     * (0x105bdd5) */
    Float4A rootPlace = rootEntry.unknown50.unknown0;
    rootPlace += reaches.values[0]->slide;
    rootPlace += reaches.values[1]->slide;
    state->entries.at(2).unknown0.unknown0 = rootPlace;
    state->entries.at(2).unknown40 |= 2;
    state->unknown6c = 1;

    /* where the members have their places (0x105be18 to 0x105be75) */
    model->owned->firstPlaced = reaches.values[0]->unknown60;
    model->owned->secondPlaced = reaches.values[1]->unknown60;
    if (reaches.values[0]->unknown60)
        model->owned->firstPlace = members10[0].unknown20.unknown0;
    if (reaches.values[1]->unknown60)
        model->owned->secondPlace = members10[1].unknown20.unknown0;

    state->owner->slot1(state);
    FUN_01062fb0(state, 30, 28, 29);
    FUN_01062fb0(state, 33, 31, 32);
    frame4d0 = root;
}

/* derived name: the fade's target entry of a joint, its position (+0x50) and rotation (+0x60)
 * computed from the model's pose on first use: joint() of func_00fba4b0.cpp over this file's
 * fading state (0x10630b3 to 0x106315c, 0x1063199 to 0x106323e, 0x10632f1 to 0x106334a) */
static inline FadeTargetEntry013d2490 &joint(FadeState016c1040 *fade, const int &i)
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

/* derived name: a vector's length by x, y and z */
static inline float lengthOf(const Float4A &v)
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived name: how far one point is from another */
static inline float distance(const Float4A &a, const Float4A &b)
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived names: the lengths of a limb of two bones and how far its root's joint is from the
 * point: x the upper bone's (the target's entry `middle`, its pose at +0x70), y the lower one's, z
 * the distance, held half a millimetre under the sum of the two: limbLengths() of
 * func_00fba4b0.cpp over this file's fading state, in line at its one call (0x106326b to
 * 0x10634e3) */
inline Float4A limbLengths(FadeState016c1040 *fade, const Float4A &point, int end, int root,
                           int middle)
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
 * after it: FUN_00fbc9b0 (func_00fba4b0.cpp) over this file's constants, its solver in line
 * (0x1063505 to 0x1063999: the file calls it once) */
void FUN_01062fb0(FadeState016c1040 *fade, int end, int root, int middle)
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
    if (solveLimb<FadeState016c1040>(&turns, &reach)) {
        fade->setRotation(root, turns.root);
        fade->setRotation(middle, turns.middle);
    }
    fade->setRotation(end, fade->owner->target->entries[end].unknown10.unknown10.xyzw);
}
