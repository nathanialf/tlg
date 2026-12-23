/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array.h"
#include "tlg_game_component00469b70.h"
#include "tlg_game_frames00f3bf40.h"
#include "tlg_game_record00f51f20.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d3908.h"
#include "tlg_game_name.h"
#include "tlg_game_object016beeb0.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_object016bf260.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_clamp.h"
#include "tlg_game_reach013df660.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_unit_x.h"

/* derived names: FUN_00f509e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 19 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c510e[15];
extern const char D_15c511d[20];
extern const char D_15c5131[20];
extern const char D_15c5145[20];
extern const char D_15c5159[26];
extern const char D_15c5173[24];
extern const char D_15c91d2[10];
extern const char D_15c91dc[10];
extern const char D_15c91e6[20];
extern const char D_15c91fa[19];
extern const char D_15c920d[18];
extern const char D_15c921f[20];
extern const char D_15c9233[19];
extern const char D_15c9246[18];
extern const char D_15c9258[24];
extern const char D_15c9270[23];
extern const char D_15c9287[25];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ace890(D_15cb5dd, false);
Name D_5ace894(D_15cb5e6, false);
Name D_5ace740(D_15c91d2, false);
Name D_5ace744(D_15c91dc, false);
Name D_5ace7a0(D_15c510e, false);
Name D_5ace79c(D_15c511d, false);
Name D_5ace898(D_15c5131, false);
Name D_5ace794(D_15c5145, false);
Name D_5ace798(D_15c5159, false);
Name D_5ace790(D_15c5173, false);
Name D_5ace89c(D_15c91e6, false);
Name D_5ace8a0(D_15c91fa, false);
Name D_5ace8a4(D_15c920d, false);
Name D_5ace8a8(D_15c921f, false);
Name D_5ace8ac(D_15c9233, false);
Name D_5ace8b0(D_15c9246, false);
Name D_5ace7c0(D_15c9258, false);
Name D_5ace7c4(D_15c9270, false);
Name D_5ace7c8(D_15c9287, false);

/* FUN_013d28a0 */
template void Array05943280<FadeEntry00f509e0>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d3908::slot2()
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

/* derived name: while the fade runs, its int at +0x6c is set and its update
 * has run, each of its target's entries takes the model's pose for it */
void Object016d3908::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013d0470() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3978 (config/vtables.derived.base.txt),
 * whose slot 1 (FUN_013d0450) calls FUN_013d1440 */
class Object016d3978 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d3978(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3978();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_013ce050: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d3978::Object016d3978(FadeModel013d4610 *model, FadeTarget013d2490 *target)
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

/* FUN_013d1600 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013d15f0): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3978::~Object016d3978()
{
    for (unsigned i = 0; i < elements.size(); ++i) {
        if (elements.at(i)) {
            delete elements.at(i);
            elements.at(i) = 0;
        }
    }
    elements.clear();
}

/* derived name: each of the target's entries gets its pose's position and
 * rotation computed from the skeleton, then takes the pose itself */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 360 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_013d1440(Object016d3978 *self) /* derived name */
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

/* derived names: the class of the vtable at 0x16befa8; its destructors
 * (0xf47fa0, 0xf48130) and slots 7 and 8 (0xf48270, 0xf48730) are not written. Slot 2
 * resets it: the int at +0x10, then the 12 and 13 words at +0x160 and +0xa0
 * cleared, the pairs at +0x1a0 emptied with their block given back, and four
 * more ints cleared. What the cleared fields hold is not traced. */
class Object016befa8 /* derived name */
{
  public:
    virtual ~Object016befa8();
    virtual void reset(); /* slot 2, FUN_00f48150 */
    virtual void slot3(); /* derived name; 0x1af750 */
    virtual void slot4(); /* derived name; 0x1af750 */
    /* slot 5, FUN_013d2700: the pairs emptied and their block given back */
    virtual void clearPairs(); /* derived name */

  private:
    u8 unknown8[0x8];
    int unknown10; /* +0x10 */
    u8 unknown14[0x8c];
    u32 unknowna0[13]; /* +0xa0 */
    u8 unknownd4[0x8c];
    u32 unknown160[12];                       /* +0x160 */
    u8 unknown190[0x10];                      /* +0x190 */
    Array05943280<Object01367090> unknown1a0; /* +0x1a0 */
    u8 unknown1b8[0x8];
    int unknown1c0; /* +0x1c0 */
    u8 unknown1c4[0x10];
    int unknown1d4; /* +0x1d4 */
    u8 unknown1d8[0x48];
    int unknown220; /* +0x220 */
    u8 unknown224[0x4c];
    int unknown270; /* +0x270 */
};

void Object016befa8::reset()
{
    unknown10 = 0;
    memset(unknown160, 0, sizeof(unknown160));
    memset(unknowna0, 0, sizeof(unknowna0));
    unknown1a0.clear();
    unknown1c0 = 0;
    unknown1d4 = 0;
    unknown220 = 0;
    unknown270 = 0;
}

void Object016befa8::clearPairs()
{
    unknown1a0.clear();
}

/* derived name: the bone's bits or'ed into its mark, then 7 into every
 * bone below it, child by child (127 calls) */
void FUN_013d0160(BoneMarks013d0160 *self, int index, u8 bits) /* derived name */
{
    *self->poses[index].state |= bits;
    Model0148a5e0 *model = self->model;
    for (s16 child = model->joints.at(index)->firstChildIndex; child != -1;
         child = model->joints.at(child)->nextSiblingIndex)
        FUN_013d0160(self, child, 7);
}

/* derived name: the name the object is made under (11 characters) */
extern const char D_15c50f0[12];

/* derived name: the complete constructor (called by the creator
 * FUN_00f2b750): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016beeb0::Object016beeb0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1ac(0), rate1b0(0), rate1b4(0), unknown1c0(0),
      unknown1c4(0), unknown1c8(0), unknown1cc(1.0f), unknown1d0(1.0f), unknown1d4(1),
      unknown1d8(1), unknown1dc(0.3f), unknown1e0(0.4f), unknown1e4(0.6f), unknown1e8(0.8f),
      unknown1ec(1.0f), unknown1f0(40.0f), unknown1f4(0), unknown1f8(0), unknown1fc(0),
      unknown200(0), unknown204(0), unknown208(0), unknown20c(0), count288(4)
{
    done214 = false;
    unknown218 = -1;
    unknown21c = -1;
    active220 = 0;
    bound224 = 0;
    name210 = Name(D_15c50f0, false);
    registry = 0;
    unknown240 = 0;
    unknown248 = 0;
}

/* derived name: the record of Object016cd3f8's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of target (leaf_00f8c790.cpp) */
extern const char *D_16c2ae0[4];

/* derived names: the owner's target of a kind, made the first time it is
 * asked for:
 * an object of the type at 0x58222f8 named "ChoiceTarget", the name of the
 * object at +0x240 and the kind's name, its +0xa0 the world and its +0x30
 * set, put in the kind's reference; then its +0x74 cleared and a reference
 * to it handed back. The table of objects is read before the name is
 * formatted. */
void FUN_00f3bc70(Ref00503fb0<Object016cd3f8> *target, Object016beeb0 *owner,
                  int kind) /* derived name */
{
    AtomicRef0045c470<Object016cd3f8> &slot = owner->refs268[kind];
    if (!slot.get()) {
        Ref00503fb0<Object016cd3f8> made(static_cast<Object016cd3f8 *>(D_5945a38->object(
            Name(String01331840("ChoiceTarget%s%s", owner->unknown240->name.string(),
                                (unsigned)kind < 4 ? D_16c2ae0[kind] : 0)),
            D_58222f8)));
        made.get()->unknowna0 = D_5938c40->world.get();
        made.get()->allowPAOverwrite = 1;
        slot.set(made.get());
    }
    slot.get()->unknown74 = 0;
    new (target) Ref00503fb0<Object016cd3f8>(slot.get());
}

/* derived names: the object at +0x10 of Object016bf188: its node at +0x240 */
struct Owner00f3bf40 { /* derived name */
    u8 unknown0[0x240];
    Object016b85e0 *node; /* +0x240 */
};

/* derived names: the class whose vtable is at 0x16bf188
 * (config/vtables.derived.base.txt, stored by FUN_00f2c5d0): slots 0 and 2
 * are the shared empty function 0x1af750, slot 1 the shared deleting
 * destructor 0x21a00 */
class Object016bf188 /* derived name */
{
  public:
    virtual ~Object016bf188();
    virtual void slot2(); /* derived name */
    virtual void slot3(Array05943280<Record00f51f20> *records,
                       const Source00f3bf40 *source); /* derived name */

  private:
    Target00f3bf40 *target8; /* +0x8 */
    Owner00f3bf40 *owner10;  /* +0x10 */
};

/* derived name: a record filled with the source's int and its point placed by
 * its second frame. The record is the caller's, alive before the point is
 * turned: the two have slots of their own (-0x50 and -0x60) */
static inline void fillPlaced(Record00f51f20 &record, const Source00f3bf40 *source)
{
    const JointFrame013eb0a0 &second = source->frame(source->name5c);
    const JointFrame013eb0a0 frame(second.position, second.rotation);
    const Float4 point = placed(frame.position, frame.rotation, source->point70);
    record.unknown0 = source->unknown60;
    record.unknown10 = point;
}

/* derived names: FUN_00f3bf40, slot 3: the target's position set from the
 * source's first frame; then, when the owner's node has a component of the
 * type D_57d4a68 points to, the game's flag is set and the component's
 * current slot is not 4 or 5, the source's point placed by its second frame
 * (turned by the rotation, moved by the position) is appended with its int */
void Object016bf188::slot3(Array05943280<Record00f51f20> *records, const Source00f3bf40 *source)
{
    const JointFrame013eb0a0 &first = source->frame(source->name58);
    target8->position = first.position;
    Component00469b70 *component =
        static_cast<Component00469b70 *>(owner10->node->component(D_57d4a68));
    if (!component || !D_57c9390->world->unknown900->unknown208)
        return;
    const int index = component->part->currentIndex();
    if (index == 4 || index == 5)
        return;
    Record00f51f20 record;
    fillPlaced(record, source);
    records->push(record);
}

/* FUN_00f3dc40, slot 2 of Object016bf260: everything the object gathered
 * given up. For each of the four indices the word at +0xa0 and the vector at
 * +0xc0 are cleared and the four arrays emptied with their blocks; then the
 * entries and the elements; then the counters, and the frame at +0x680 made
 * the identity. The class's key function: this file emits its vtable and its
 * destructors (FUN_013d1d50, FUN_013d1d60, FUN_013d2440). */
/* The elements at +0x130 are emptied through the owner their block's header
 * names (`movzx eax, byte [rsi-0x10]; xor edi, edi; cmp eax, 0xa; jne` at
 * 0xf3df8b), the five emptyings before them through the array's own. */
void Object016bf260::clear()
{
    for (int i = 0; i < 4; ++i) {
        unknowna0[i] = 0;
        unknownc0[i].set(0.0f, 0.0f, 0.0f, 0.0f);
        arrays2c0[i].clear();
        arrays328[i].clear();
        arrays390[i].clear();
        arrays3f8[i].clear();
    }
    entries118.clear();
    elements130.clearOwned();
    unknown2a0 = 1;
    unknown148 = 0;
    unknown2a4 = 0.0f;
    unknown2b8 = 0;
    unknown14c = 0;
    unknown6a0 = 0;
    frame680 = JointFrame013eb0a0::identity();
}

/* derived names: the two turns of a two-bone chain about one axis, from the
 * bones' lengths (a, b) and the distance to reach (c) by the law of
 * cosines, as rotations (sine of the half angle times the axis, its cosine
 * in w): the first bone's turn from the angle at its root, the second's from
 * the angle at the joint, the other way. Out of reach (the distance at or
 * past the bones' difference or their sum) both are set straight (no turn,
 * or half turns about the axis) and 0 is returned. */
// NONMATCHING: 633 bytes for 699 (round 1491E, 3 compiles; 637 before round 1786F wrote VECTOR_W
// assigned without the view): the base keeps the root cosine's clamp in
// memory, the cosine stored and the bounds 1 and -1 two stack temporaries, two pointer selects (`cmovb`,
// `cmovae`) and a load, so the function has a stack guard; clampTo here (and std::max(std::min())
// before it) is folded to vminss/vmaxss by SROA. The joint's clamp (value-wise, a min and a masked
// select) and the rest are the base's operations. Lead: what keeps the nested select of addresses
// from SROA's speculation (a select whose operand is a select is not speculated; here the conditional
// operator's branches are folded first).
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first,
                 Float4A &second) /* derived name */
{
    const float difference = a - b;
    if ((difference > 0.0f ? difference : -difference) >= c) {
        if (a > b)
            first = VECTOR_W;
        else
            first.set(axis.x, axis.y, axis.z, 0.0f);
        second.set(-axis.x, -axis.y, -axis.z, 0.0f);
        return 0;
    }
    if (a + b <= c) {
        second = VECTOR_W;
        first = second;
        return 0;
    }
    const float rootCosine = (a * a - b * b + c * c) * 0.5f / (a * c);
    const float jointCosine = (a * a + b * b - c * c) * 0.5f / (a * b);
    const float rootHalf = clampTo(rootCosine, -1.0f, 1.0f) * 0.5f;
    float joint = jointCosine < 1.0f ? jointCosine : 1.0f;
    if (jointCosine < -1.0f)
        joint = -1.0f;
    const float jointHalf = joint * -0.5f;
    const float rootMinus = 0.5f - rootHalf;
    const float rootSine = sqrtf(0.0f > rootMinus ? 0.0f : rootMinus);
    const float jointMinus = 0.5f - jointHalf;
    const float jointSine = sqrtf(0.0f > jointMinus ? 0.0f : jointMinus);
    const float rootPlus = rootHalf + 0.5f;
    const float jointPlus = jointHalf + 0.5f;
    first.set(rootSine * axis.x, rootSine * axis.y, rootSine * axis.z,
              sqrtf(0.0f > rootPlus ? 0.0f : rootPlus));
    second.set(-jointSine * axis.x, -jointSine * axis.y, -jointSine * axis.z,
               sqrtf(0.0f > jointPlus ? 0.0f : jointPlus));
    return 1;
}

/* derived names: the rotation that turns the axis onto the direction (x, y,
 * z), both of unit length, the shorter way: the cross product of the two
 * with a zero w, the dot product plus VECTOR_ONE's lane in w (VECTOR_MASK_W's
 * pick, read through the address chosen); when the two point opposite ways
 * (w within 1e-10 of zero) a half turn about an axis square to the axis:
 * the cross product of the axis with VECTOR_Y, or with VECTOR_Z or VECTOR_X
 * by the axis's larger lanes, turned back across the axis and the direction
 * (each lane by the sign of the dot product against VECTOR_ZERO's lane).
 * Then made of unit length and returned through the hidden pointer (one
 * unaligned store, 0xf544ce). FUN_013d0100, FUN_0140c010 and FUN_01436020
 * call it. */
// NONMATCHING: 803 bytes for 807, 78/186 by position (round 1928C, 1 compile). Every operation and
// block is the base's (the picks through the address chosen, VECTOR_MASK_W read as two 8-byte
// integers, the half turn's three cross products, the root and the one unaligned store). Left: (1)
// VECTOR_ZERO's lanes 1 and 2: the base loads them in the first block (0xf543d7) and compares in
// the later ones; here each is loaded where its pick is (the pick's select, made a branch by
// CodeGenPrepare, splits the block there: the compares' loads must precede the first pick in the
// IR); (2) other's copy: the base reads both halves before the four stores (0xf5431d), as a
// temporary copied whole; (3) the products' operand order (Reassociate ranks: the base's axis x is
// read again after the first cross product, its y and z are not); (4) the mask's high half read
// after lane 0's load (0xf5427b).
Float4A FUN_00f541c0(const Float4Data &axis, float x, float y, float z) /* derived name */
{
    Float4A turn(axis.y * z - axis.z * y, axis.z * x - axis.x * z, axis.x * y - axis.y * x, 0.0f);
    const float cosine = axis.x * x + axis.y * y + axis.z * z;
    const Vector4 cosines(cosine, cosine, cosine, cosine);
    const Vec4 sum = _mm_add_ps(cosines.v, VECTOR_ONE.v);
    const Float4A plusOne(lane(sum, 0), lane(sum, 1), lane(sum, 2), lane(sum, 3));
    if (fabsf(plusOne.x) > 1e-10f) {
        turn = select(turn, plusOne, VECTOR_MASK_W);
    } else {
        const float ax = axis.x > 0.0f ? axis.x : -axis.x;
        const float ay = axis.y > 0.0f ? axis.y : -axis.y;
        const float az = axis.z > 0.0f ? axis.z : -axis.z;
        const Float4A other(ax >= az ? VECTOR_Z : VECTOR_X);
        const Float4Data &square =
            ax >= ay ? VECTOR_Y.data() : static_cast<const Float4Data &>(other);
        const float px = axis.y * square.z - axis.z * square.y;
        const float py = axis.z * square.x - axis.x * square.z;
        const float pz = axis.x * square.y - axis.y * square.x;
        const float ex = axis.y * pz - axis.z * py;
        const float ey = axis.z * px - axis.x * pz;
        const float ez = axis.x * py - axis.y * px;
        const float gx = y * pz - z * py;
        const float gy = z * px - x * pz;
        const float gz = x * py - y * px;
        const Float4A plus(gx + ex, gy + ey, gz + ez, 0.0f);
        const Float4A minus(ex - gx, ey - gy, ez - gz, 0.0f);
        turn.set((cosine < lane(VECTOR_ZERO.v, 0) ? minus : plus).x,
                 (cosine < lane(VECTOR_ZERO.v, 1) ? minus : plus).y,
                 (cosine < lane(VECTOR_ZERO.v, 2) ? minus : plus).z, 0.0f);
    }
    const float scale = 1.0f / sqrtf(dotLanes(turn, turn));
    return Float4A(turn.x * scale, turn.y * scale, turn.z * scale, turn.w * scale);
}

/* derived name: the rotation that looks from a point toward another, its up
 * toward a third. `axes` names the rows: the forward row in its high four
 * bits, the up row in its low four, the side taking the row left over (and
 * the other sign when the two are not in cyclic order). The identity and 0
 * when the points are too close or in one line. */
Float4A relativeTo(const Float4A &point, float x, float y, float z) /* derived name */
{
    return Float4A(point.x - x, point.y - y, point.z - z, point.w);
}

void makeUnit(Float4A &v) /* derived name */
{
    const float scale = 1.0f / sqrtf(lengthSquared(v.x, v.y, v.z));
    v.set(scale * v.x, scale * v.y, scale * v.z, v.w);
}

// NONMATCHING: 640 bytes for 640, 120 of 135 instructions (round 1768F, 3 compiles): every operation is
// the base's. What remains is one scheduling tie and the registers that follow it: the side's three
// products with its scale (0xf525f1) come x, z, y in the base and z, y, x here (the scheduler's queue
// order for three nodes ready together), so the base's z sits in xmm6 from 0xf52586 and the normalized
// x and z end in xmm5 and xmm3 where ours end in xmm3 and xmm5. Lead: an asymmetry between the three
// products in the base's block (a use of the x product that ours lacks, or the y and z products ready
// before it); the cross products around them and the sign change after are already in the base's order.
int FUN_00f52470(Matrix010c25d0 *out, const Float4A *upPoint, float fromX, float fromY, float fromZ,
                 float toX, float toY, float toZ, int axes) /* derived name */
{
    float forwardX = toX - fromX;
    float forwardY = toY - fromY;
    float forwardZ = toZ - fromZ;
    const float forwardSquared = lengthSquared(forwardX, forwardY, forwardZ);
    if (fabsf(forwardSquared) > 1e-10f) {
        const float forwardScale = forwardSquared >= 1e-30f ? 1.0f / sqrtf(forwardSquared) : 0.0f;
        forwardX *= forwardScale;
        forwardY *= forwardScale;
        forwardZ *= forwardScale;
        float upX = upPoint->x - fromX;
        float upY = upPoint->y - fromY;
        float upZ = upPoint->z - fromZ;
        const float upSquared = lengthSquared(upX, upY, upZ);
        if (fabsf(upSquared) > 1e-10f) {
            const float upScale = upSquared >= 1e-30f ? 1.0f / sqrtf(upSquared) : 0.0f;
            upX *= upScale;
            upY *= upScale;
            upZ *= upScale;
            float sideX = upY * forwardZ - upZ * forwardY;
            float sideY = upZ * forwardX - upX * forwardZ;
            float sideZ = upX * forwardY - upY * forwardX;
            const float sideSquared = lengthSquared(sideX, sideY, sideZ);
            if (fabsf(sideSquared) > 1e-10f) {
                const int upRow = axes & 0xf;
                const int forwardRow = axes >> 4;
                const int sideRow = 3 - upRow - forwardRow;
                const float sideScale = sideSquared >= 1e-30f ? 1.0f / sqrtf(sideSquared) : 0.0f;
                sideX *= sideScale;
                sideY *= sideScale;
                sideZ *= sideScale;
                upX = sideZ * forwardY - sideY * forwardZ;
                upY = sideX * forwardZ - sideZ * forwardX;
                upZ = sideY * forwardX - sideX * forwardY;
                const int order = upRow - forwardRow;
                if (order == 1 || order == -2) {
                    sideX = -sideX;
                    sideY = -sideY;
                    sideZ = -sideZ;
                }
                lane(out->rows[forwardRow], 0) = forwardX;
                lane(out->rows[forwardRow], 1) = forwardY;
                lane(out->rows[forwardRow], 2) = forwardZ;
                lane(out->rows[forwardRow], 3) = 0.0f;
                lane(out->rows[upRow], 0) = upX;
                lane(out->rows[upRow], 1) = upY;
                lane(out->rows[upRow], 2) = upZ;
                lane(out->rows[upRow], 3) = 0.0f;
                lane(out->rows[sideRow], 0) = sideX;
                lane(out->rows[sideRow], 1) = sideY;
                lane(out->rows[sideRow], 2) = sideZ;
                lane(out->rows[sideRow], 3) = 0.0f;
                out->rows[3] = VECTOR_W.v;
                return 1;
            }
        }
    }
    out->rows[0] = VECTOR_X.v;
    out->rows[1] = VECTOR_Y.v;
    out->rows[2] = VECTOR_Z.v;
    out->rows[3] = VECTOR_W.v;
    return 0;
}

/* derived name: tlg_game_rotation.h's makeWPositive for a rotation handed
 * over as its four floats: the negation a vector of its own built from the
 * four negated lanes (0x13cf15b to 0x13cf17a), each lane read from the one
 * picked (0x13cf17f to 0x13cf1ad), all four before the four stores */
static inline void makeWPositive(float *q) /* derived name */
{
    const Vector4Loop v(q[0], q[1], q[2], q[3]);
    const float w = v.v[3];
    bool below[4];
    for (int k = 0; k < 4; ++k)
        below[k] = w < lane(VECTOR_ZERO.v, k);
    const Vector4Loop neg(-v.v[0], -v.v[1], -v.v[2], -v.v[3]);
    float r[4];
    for (int k = 0; k < 4; ++k)
        r[k] = (below[k] ? neg.v : q)[k];
    for (int k = 0; k < 4; ++k)
        q[k] = r[k];
}

/* derived name: a rotation's quaternion from its matrix: the greatest of the
 * trace and the three diagonal differences picks the lane the square root
 * gives, the other three come from the sums and differences across the
 * diagonal; outside the trace's arm w may be negative and the rotation is
 * turned to the half where it is not. The rotation is handed over as its four
 * floats (tlg_game_matrix010c25d0.h): the trace arm's four stores are one
 * unaligned store (0x13cf003) where the callers' slots are 16-byte aligned.
 * The sums across the diagonal are written lower address first (the base
 * loads the higher one: 0x13cef44) and each arm stores its diagonal lane
 * before it makes the scale (the base's scale in xmm0 at 0x13cef3b). */
void FUN_013cee80(float *rotation, const Matrix010c25d0 *matrix) /* derived name */
{
    const float m00 = lane(matrix->rows[0], 0);
    const float m11 = lane(matrix->rows[1], 1);
    const float m22 = lane(matrix->rows[2], 2);
    const float trace = m00 + m11 + m22;
    if (trace >= 0.0f) {
        const float sum = trace + 1.0f;
        const float root = sqrtf(0.0f > sum ? 0.0f : sum);
        const float scale = 0.5f / root;
        const float x = (lane(matrix->rows[1], 2) - lane(matrix->rows[2], 1)) * scale;
        const float y = (lane(matrix->rows[2], 0) - lane(matrix->rows[0], 2)) * scale;
        const float z = (lane(matrix->rows[0], 1) - lane(matrix->rows[1], 0)) * scale;
        const float w = root * 0.5f;
        rotation[0] = x;
        rotation[1] = y;
        rotation[2] = z;
        rotation[3] = w;
    } else {
        if (m00 - m11 - m22 >= 0.0f) {
            const float sum = m00 - m11 - m22 + 1.0f;
            const float root = sqrtf(0.0f > sum ? 0.0f : sum);
            rotation[0] = root * 0.5f;
            const float scale = 0.5f / root;
            rotation[1] = (lane(matrix->rows[0], 1) + lane(matrix->rows[1], 0)) * scale;
            rotation[2] = (lane(matrix->rows[0], 2) + lane(matrix->rows[2], 0)) * scale;
            rotation[3] = (lane(matrix->rows[1], 2) - lane(matrix->rows[2], 1)) * scale;
        } else if (m11 - m00 - m22 >= 0.0f) {
            const float sum = m11 - m00 - m22 + 1.0f;
            const float root = sqrtf(0.0f > sum ? 0.0f : sum);
            rotation[1] = root * 0.5f;
            const float scale = 0.5f / root;
            rotation[0] = (lane(matrix->rows[0], 1) + lane(matrix->rows[1], 0)) * scale;
            rotation[2] = (lane(matrix->rows[1], 2) + lane(matrix->rows[2], 1)) * scale;
            rotation[3] = (lane(matrix->rows[2], 0) - lane(matrix->rows[0], 2)) * scale;
        } else {
            const float sum = 1.0f - m00 - m11 + m22;
            const float root = sqrtf(0.0f > sum ? 0.0f : sum);
            rotation[2] = root * 0.5f;
            const float scale = 0.5f / root;
            rotation[0] = (lane(matrix->rows[0], 2) + lane(matrix->rows[2], 0)) * scale;
            rotation[1] = (lane(matrix->rows[1], 2) + lane(matrix->rows[2], 1)) * scale;
            rotation[3] = (lane(matrix->rows[0], 1) - lane(matrix->rows[1], 0)) * scale;
        }
        makeWPositive(rotation);
    }
}

/* derived name: the rotation of a skeleton's pose with its parents' applied,
 * made when the pose's flag says so and kept: the parent's rotation (made
 * the same way) times the pose's own, or for a root the skeleton's rotation
 * times its data's, turned to w not negative; the product turned the same
 * way, kept, and handed out */
// The pose's own rotation is stored whole into its four floats; the identity copies are the unit's
// VECTOR_W assigned as the Float4A it is read as (Float4A's own assignment: one aligned move each way,
// each copy its own load, 0x13ce6c0, 0x13ce6e6, 0x13ce714), the result's copy after the parent is read.
void Object013cd320::FUN_013ce660(Quaternion *rotation, int index,
                                  const Entry00c14000 *given) /* derived name */
{
    Slot013cd320 &slot = world.poses[index];
    if (!(*slot.state & 2)) {
        rotation->xyzw = slot.rotation;
        return;
    }
    Quaternion local;
    _mm_store_ps(&local.xyzw.x, given[index].transform.rotation.xyzw.vector());
    const int parent = bone(index)->parentIndex;
    Quaternion result;
    result.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
    if (parent >= 0) {
        Quaternion parentRotation;
        parentRotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013ce660(&parentRotation, parent, given);
        FUN_013439c0(&result, &parentRotation, &local);
    } else {
        Quaternion root;
        root.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013439c0(&root, &rootFrame.unknown10, &model->unknown140);
        makeWPositive(root.xyzw);
        FUN_013439c0(&result, &root, &local);
    }
    makeWPositive(result.xyzw);
    slot.rotation = result.xyzw;
    *slot.state &= ~2;
    rotation->xyzw = slot.rotation;
}

/* derived name: the position of a skeleton's pose with its parents' applied,
 * made when the pose's flag says so and kept: the pose's own position turned
 * by the parent's rotation and added to the parent's position (each made the
 * same way), or for a root turned by the skeleton's rotation times its
 * data's and added to the sum of their positions; w is the first row's */
// NONMATCHING: 925 bytes for 900 single-unit, 87 of 186 (round 1806F: the identity copies are VECTOR_W
// assigned whole, as in FUN_013ce660; 975 bytes in round 1804F): the flow, the callees and their order, the
// fields, the bit, the copies and the sums' order in x and y are the base's. Left: the base reads the first
// row's z and w as ONE 64-bit load in each arm (`mov rax, [rbp-0x68]`, z by `vmovd xmm4, eax` at 0x13ce425
// and 0x13ce5ba, w by `shr rax, 0x20` and an integer store at 0x13ce617): GVN's widening of an earlier
// INTEGER load of z (MemoryDependenceAnalysis getLoadLoadClobberFullWidthSize returns 0 for a float load;
// the rows' 16-byte alignment, 0x134bb12, is the other half of its test); here z is a float load and the z
// sums take another order through Reassociate (base 0x13ce5d2: (x*z0 + y*z1) + (z*z2 + origin z)). Lead:
// the source form that reads z as an integer (a lane copy of the row) in each arm, not found. Round 1808F
// (1 compile, taken back): `world.position = rows.rows[0];` after FUN_0134b9f0 in each arm (the lanes then
// overwritten) gives four separate dword loads, each kept by the store to world between them (rows escapes
// to FUN_0134b9f0, so a store through world may alias it): 50/203. So in the base nothing is stored between
// z's integer load and w's, and x and y are float loads (memory operands, 0x13ce40c): only z's first read is
// integer, which GVN forwards to the z products and widens with w's (the copy's x and y loads would have been
// forwarded from earlier float reads of x and y, z having none before the copy).
void Object013cd320::FUN_013ce2d0(Float4A *position, int index,
                                  const Entry00c14000 *given) /* derived name */
{
    Slot013cd320 &slot = world.poses[index];
    if (!(*slot.state & 1)) {
        *position = slot.position;
        return;
    }
    const Float4A &own = given[index].transform.position;
    const float x = own.x;
    const float y = own.y;
    const float z = own.z;
    const int parent = bone(index)->parentIndex;
    Rows0134b9f0 rows;
    float worldX;
    float worldY;
    float worldZ;
    if (parent >= 0) {
        Quaternion parentRotation;
        parentRotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        Float4A parentPosition(0.0f, 0.0f, 0.0f, 0.0f);
        FUN_013ce660(&parentRotation, parent, given);
        FUN_013ce2d0(&parentPosition, parent, given);
        FUN_0134b9f0(&rows, parentRotation.xyzw);
        worldX = rows.rows[0].x * x + rows.rows[1].x * y + rows.rows[2].x * z + parentPosition.x;
        worldY = rows.rows[0].y * x + rows.rows[1].y * y + rows.rows[2].y * z + parentPosition.y;
        worldZ = rows.rows[0].z * x + rows.rows[1].z * y + rows.rows[2].z * z + parentPosition.z;
    } else {
        Quaternion root;
        root.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
        FUN_013439c0(&root, &rootFrame.unknown10, &model->unknown140);
        makeWPositive(root.xyzw);
        const float originX = rootFrame.unknown0.x + model->unknown120.x;
        const float originY = rootFrame.unknown0.y + model->unknown120.y;
        const float originZ = rootFrame.unknown0.z + model->unknown120.z;
        FUN_0134b9f0(&rows, root.xyzw);
        worldX = rows.rows[0].x * x + rows.rows[1].x * y + rows.rows[2].x * z + originX;
        worldY = rows.rows[0].y * x + rows.rows[1].y * y + rows.rows[2].y * z + originY;
        worldZ = rows.rows[0].z * x + rows.rows[1].z * y + rows.rows[2].z * z + originZ;
    }
    slot.position.set(worldX, worldY, worldZ, rows.rows[0].w);
    *slot.state &= ~1;
    *position = slot.position;
}

/* derived name: bit 1 of the update for the target's entry `index`: its world
 * pose made if it is not yet, the rotation turned by `w` from it toward the
 * rotation of this state's entry (its first frame's), then taken under the
 * parent's world rotation and made unit into the entry's pose; the pose is
 * marked */
inline void Object016d3908::blendRotation(int index, int parent, const FadeEntry00f509e0 &entry,
                                          float w)
{
    Quaternion r;
    FadeTarget013d2490 *owned = owner->target;
    FadeTargetEntry013d2490 &own = owned->entries[index];
    if (own.unknown90 == 0) {
        Object013cd320 &skeleton = *model;
        const int pose = owned->unknown28[index];
        skeleton.FUN_013ce2d0(&own.unknown50.unknown0, pose, skeleton.poses);
        skeleton.FUN_013ce660(&own.unknown50.unknown10, pose, skeleton.poses);
        own.unknown90 = 1;
    }
    const Float4Data &rotation = entry.unknown0.unknown10.xyzw; /* derived name */
    r.xyzw = slerp(own.unknown50.unknown10.xyzw, rotation, w);
    Quaternion parentRotation;
    parentRotation.xyzw = reinterpret_cast<const Float4A &>(VECTOR_W);
    model->FUN_013ce660(&parentRotation, owned->unknown28[parent], model->poses);
    Quaternion local;
    const Quaternion inverse(-parentRotation.xyzw.x, -parentRotation.xyzw.y, -parentRotation.xyzw.z,
                             parentRotation.xyzw.w);
    FUN_013439c0(&local, &inverse, &r);
    model->setRotation(owned->unknown28[index], local.xyzw, true);
}

/* derived names: the fade's large update (this unit's copy; fourteen more in
 * the units of the other fading states). The weight is the sine ease of the
 * owner's length times the level, times the word the state points at and
 * its own factor; for each of the target's entries with a parent and with
 * update bits, the bits choose what is moved by it (the whole weight when
 * the target's entry says so): 4 the pose's rotation from the target's
 * toward the entry's second frame, 8 the pose's position likewise, 1 the
 * rotation toward the entry's first frame under the parent's, 2 the position
 * likewise; each marks the pose and sets bit 0x10. Every entry's low four
 * bits and the int at +0x6c are cleared after; nonzero when the weight was. */
// NONMATCHING: draft (rounds 1948C to 1980C): 517 of 795 instructions, 4028 bytes for 4044
// single-file module (the 16 short are the base's loop-alignment nop before 0x13d13b0, gone at our
// offsets), frame 0x138 (the base's). The base's: the flow, the calls, the ease, the five stack
// objects and their places (round 1958C), the slerps inlined in the unit, one call each, so bit 1's
// `to` is its own type (round 1976C), bit 8's target lanes read first and its start's lane by lane
// (0x13d09de..0x13d0a6b), bit 2's lanes all read before its sums, the start's then the target's
// (0x13d10b2..0x13d10e3, both round 1978C), bit 8's two w stores (0x13d0a91, 0x13d0a95), bit 1's
// ensure (0x13d0b0e `jne`, no edge block: the slerp's `from` a lane GEP of its own, round 1968C),
// bit 2's select (round 1974C: all four compares before the selects), and the loop's four counters
// in the base's order (zeros 0x13d05b4..0x13d05bd, latch 0x13d13c2/0x13d13c6, round 1976C):
// blendRotation takes the entry and forms the rotation's address itself (read at 0x13d0bcf through
// the 0x80 counter, not the `sar` index of 0x13d0ae8), so the link's InstCombine makes that 0x80
// user after bit 1's shl and LSR creates the 0x80 counter before the shifted one. Left: register
// allocation. The two strided counters' registers are exchanged (base i*0x80 r14 and i*0xa0 r8,
// spilled at -0xa8 around the calls; ours i*0x80 r8 and i*0xa0 r14). Their uses are the base's site
// for site; greedy queues the 0xa0 counter first (the hoisted zero joined), puts it in R14 on a tie
// with R15, and `this` then evicts the lighter counter: here the 0x80 one (spill weights 22.90 against
// 22.19 before normalising). One 0xa0 use less (round 1978C's probe) makes the 0xa0 counter the
// lighter and gives the base's r8 for it, `this` r14; the base also has the 0xa0 counter in R15 at
// its first assignment. Bit 2's normalise is the base's register for register, point.x in xmm8
// (round 1980C: the four epsilon compares before the unit vector, so the epsilon lanes are live
// over the rotation and the scale, the scale evicts point.x from xmm0); bit 4's setRotation squares
// (0x13d08e3..0x13d091a) follow the allocation; bit 2's two copies `mov r13, r14` / `mov r14, r13`
// (0x13d12e2, 0x13d1399). Round 1984C: the two frame addresses are the base's use for use (the
// rotation's slot -0x40: 0x13d0ea3 and the three select leas 0x13d12db/0x13d12ee/0x13d12fb; the local's
// -0x50: 0x13d0ec1, 0x13d130e), so their weights are ours (1.054 against 0.859 by block frequency)
// and cannot decide the counters' R14/R15 tie; the lead is the tie's other occupants.
int Object016d3908::FUN_013d0470()
{
    using fade013e7030::easeInSine;
    using fade013e7030::easeOutSine;
    int ran = 0;
    FadeTarget013d2490 *target = owner->target;
    if (!(level < 1e-9f) && !(owner->length < 1e-9f)) {
        const float t = owner->length * level;
        const float eased =
            t < 0.5f ? easeInSine(t * 2.0f) * 0.5f : easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
        const float weight = eased * *static_cast<const float *>(unknown50) * unknown60;
        if (weight > 0.0f) {
            ran = 1;
            for (int i = 0; i < target->count; ++i) {
                const int parent = target->entries[i].parent;
                if (parent == target->count || parent == -1)
                    continue;
                FadeEntry00f509e0 &entry = entries.at(i);
                if (entry.unknown40 == 0)
                    continue;
                const float w = (target->entries[i].unknown4 & 1) == 0 ? weight : 1.0f;
                if (entry.unknown40 & 4) {
                    const Float4A r = slerp(owner->target->entries[i].unknown70.unknown10.xyzw,
                                            entry.unknown20.unknown10.xyzw, w);
                    model->setRotation(target->unknown28[i], r, true);
                    entry.unknown40 |= 0x10;
                }
                if (entry.unknown40 & 8) {
                    const Float4A &from = owner->target->entries[i].unknown70.unknown0;
                    const Float4A to(entry.unknown20.unknown0);
                    const int index = target->unknown28[i];
                    Object013cd320 &skeleton = *model;
                    Float4A &position = skeleton.poses[index].transform.position;
                    Float4A p;
                    for (int k = 0; k < 3; ++k)
                        p[k] = from[k] + (to[k] - from[k]) * w;
                    p.w = from.w;
                    position = p;
                    position.w = 1.0f;
                    FUN_013d0160(&skeleton.world, index, 1);
                    entry.unknown40 |= 0x10;
                }
                if (entry.unknown40 & 1) {
                    blendRotation(i, parent, entry, w);
                    entry.unknown40 |= 0x10;
                }
                if (entry.unknown40 & 2) {
                    FadeTarget013d2490 *owned = owner->target;
                    FadeTargetEntry013d2490 &own = owned->entries[i];
                    if (own.unknown90 == 0) {
                        Object013cd320 &skeleton = *model;
                        const int index = owned->unknown28[i];
                        skeleton.FUN_013ce2d0(&own.unknown50.unknown0, index, skeleton.poses);
                        skeleton.FUN_013ce660(&own.unknown50.unknown10, index, skeleton.poses);
                        own.unknown90 = 1;
                    }
                    const Float4A from(own.unknown50.unknown0);
                    const Float4A to(entry.unknown0.unknown0);
                    Float4A point(from.x + (to.x - from.x) * w, from.y + (to.y - from.y) * w,
                                  from.z + (to.z - from.z) * w, from.w);
                    FadeTarget013d2490 *again = owner->target;
                    FadeTargetEntry013d2490 &above = again->entries[parent];
                    if (above.unknown90 == 0) {
                        Object013cd320 &skeleton = *model;
                        const int index = again->unknown28[parent];
                        skeleton.FUN_013ce2d0(&above.unknown50.unknown0, index, skeleton.poses);
                        skeleton.FUN_013ce660(&above.unknown50.unknown10, index, skeleton.poses);
                        above.unknown90 = 1;
                    }
                    Frame016c1128 frame(above.unknown50);
                    normalizeRotation(frame.unknown10.xyzw);
                    point.x -= frame.unknown0.x;
                    point.y -= frame.unknown0.y;
                    point.z -= frame.unknown0.z;
                    FUN_0135b050(&frame.unknown10, &point);
                    Float4A inParent; /* derived name: the point in the parent's space */
                    inParent = point;
                    const int index = target->unknown28[i];
                    Object013cd320 &skeleton = *model;
                    Float4A &position = skeleton.poses[index].transform.position;
                    position = inParent;
                    position.w = 1.0f;
                    FUN_013d0160(&skeleton.world, index, 1);
                    entry.unknown40 |= 0x10;
                }
            }
        }
    }
    for (int i = 0; i < target->count; ++i)
        entries.at(i).unknown40 &= ~0xf;
    unknown6c = 0;
    return ran;
}

// NONMATCHING: 1001 bytes for 1004, 192 of 195 aligned (round 2300D); every slot the base's. One
// statement is left, `reach.lengths = lengths`: the base stores it through a register that holds the
// address (0xf52c1b, 0xf52c38), as the root's and the end's are, and loads VECTOR_W ahead of it (0xf52c03); here
// the store is at the frame address itself
/* derived names: bends the limb root, middle, end so that its end reaches its target entry's
 * point (+0x10), giving the fade's entries of the root and the middle the turns found and the
 * end its target entry's rotation (+0x20), each entry's flag 1 and the fade's word at +0x6c set
 * after it: FUN_00fbc9b0 (func_00fba4b0.cpp) over this file's constants, its lengths a call here
 * (0xf52bfe). Its solver is FUN_013ce8a0 */
void FUN_00f52950(Object016d3908 *fade, int end, int root, int middle) /* derived name */
{
    const Vector4 target(fade->owner->target->entries[end].unknown10.unknown0);
    Reach013df660 reach;
    reach.target = target.floats();
    reach.root = joint(fade, root).unknown50;
    reach.end = joint(fade, end).unknown50;
    Float4A lengths;
    FUN_00f51a70(lengths, target.floats().unaligned(), end, middle, root, fade);
    reach.lengths = lengths;
    Turns013df660 turns;
    turns.root = VECTOR_W.floats();
    turns.middle = VECTOR_W.floats();
    if (solveLimb<Object016d3908>(&turns, &reach)) {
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

/* derived names: a vector turned toward this file's VECTOR_X or away from
 * it: its angle from that axis in degrees (0 when either length is too
 * short) goes through the curve with the curve's two bounds, and the vector
 * becomes the x axis turned by the result about the cross product of the
 * two (VECTOR_Z where they are parallel), its length kept and its w the
 * turned axis's. The turn is built over VECTOR_W, each half angle's sine
 * the cosine a quarter turn back over VECTOR_HALF. -1 for a vector with no
 * length, 0 when the curve gives 0 (the vector untouched), 1 otherwise. */
int FUN_00f54500(Float4A *vector, float (*curve)(float, float, float), float end,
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
