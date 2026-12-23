/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_object016d3ad0.h"
#include "tlg_game_object016d4d28.h"
#include "tlg_game_object016bf378.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_debug_axis.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_reach013df660.h"
#include "tlg_game_unit_x.h"

/* derived names: FUN_00f6d1a0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 6 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c541c[25];
extern const char D_15c91d2[10];
extern const char D_15c91dc[10];
extern const char D_15c9538[11];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5acea90(D_15cb5dd, false);
Name D_5acea94(D_15cb5e6, false);
Name D_5ace904(D_15c9538, false);
Name D_5ace908(D_15c91dc, false);
Name D_5ace90c(D_15c91d2, false);
Name D_5ace900(D_15c541c, false);

/* FUN_013d4760 */
template void Array05943280<FadeEntry00f6d1a0>::resize(unsigned);

/* derived name: the fade's entries take their target's rotations (the
 * model's pose for each, +0x10 of a 0x40-byte pose), turned to w not
 * negative, and VECTOR_W at +0x60 */
void Object016d3ad0::slot2()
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
void Object016d3ad0::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_013d4aa0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d3b18 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_013d5a70 */
class Object016d3b18 : public FadeRig013d1440 /* derived name */
{
  public:
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d3b18();

    int unknown48; /* +0x48: zero from the constructor, after the vptr (inlined into FUN_00f59e00 here) */
};

/* FUN_013d5c30 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_013d5c20): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d3b18::~Object016d3b18()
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
void FUN_013d5a70(Object016d3b18 *self) /* derived name */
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

/* derived name: the work slot 4 of each class derived from Object016ca148
 * hands its two constants to (leaf_00f66e00.cpp) */
void FUN_00f67000(Object016ca148 *self, int, u64); /* derived name */

/* derived names: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use, the
 * entry's int at +0x90 set (func_00fba4b0.cpp's joint() in this unit) */
static inline FadeTargetEntry013d2490 &joint(Object016d3ad0 *fade, const int &i) /* derived name */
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

/* derived names: the classes over Object016ca148 whose slot 4 (the key
 * function) does more than hand its constants over: each takes the record of
 * its kind from the table at +0x128 (a static record of zeros and VECTOR_W
 * when there is none) and sets the rotation of the fade's fifth entry's
 * second frame from it, relative to the joint of the fifth target entry's
 * parent */
class Object016bf620 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016bf670 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

/* derived name: the one of the vtable at 0x16bf6c0, for kinds 5, 6 and 7 */
class Object016bf6c0 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

/* derived names: three more of them, the vtables at 0x16bf710, 0x16bf760
 * and 0x16bf7b0, whose slot 4 is the same body for kinds 8, 12 and 16 */
class Object016bf710 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016bf760 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

class Object016bf7b0 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

/* derived name: the last of the thirteen, the vtable at 0x16bf800, for kind
 * 17: it sets the source's float at +0xe40 from the fade's weight first */
class Object016bf800 : public Object016ca148 /* derived name */
{
  public:
    virtual void slot4();
};

/* FUN_00f68e60: the record of kind 3, taken as a frame into the space of the
 * joint of the fourth target entry's parent, is the fade's fourth entry's
 * second frame: its rotation, then its position */
void Object016bf620::slot4()
{
    FUN_00f67000(this, 1, 3);
    const Record00f691a0 record = recordOf(3);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[3].parent);
    const Frame016c1128 local =
        underParent(offsetFrom(Frame016c1128(record.position.lanes, record.turn.rotation.lanes),
                               parent.unknown50),
                    parent.unknown50);
    entries.at(3).unknown20.unknown10 = local.unknown10;
    entries.at(3).unknown40 |= 4;
    unknown6c = 1;
    entries.at(3).unknown20.unknown0 = local.unknown0;
    entries.at(3).unknown40 |= 8;
    unknown6c = 1;
}

/* FUN_00f691a0 */
void Object016bf670::slot4()
{
    FUN_00f67000(this, 0, 4);
    const Record00f691a0 record = recordOf(4);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[4].parent);
    Float4A rotation;
    const Float4A inverse(-parent.unknown50.unknown10.xyzw.x, -parent.unknown50.unknown10.xyzw.y,
                          -parent.unknown50.unknown10.xyzw.z, parent.unknown50.unknown10.xyzw.w);
    record.turn.after(inverse, &rotation);
    entries.at(4).unknown20.unknown10.xyzw = rotation;
    entries.at(4).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f693e0: a chain of three: the rotation of kind 5 relative to the
 * joint of the sixth target entry's parent, then those of kinds 6 and 7 each
 * relative to the one before, for the sixth, seventh and eighth entries */
void Object016bf6c0::slot4()
{
    FUN_00f67000(this, 0, 5);
    const Record00f691a0 first = recordOf(5);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[5].parent);
    Float4A rotation;
    const Float4A inverse5(-parent.unknown50.unknown10.xyzw.x, -parent.unknown50.unknown10.xyzw.y,
                           -parent.unknown50.unknown10.xyzw.z, parent.unknown50.unknown10.xyzw.w);
    first.turn.after(inverse5, &rotation);
    entries.at(5).unknown20.unknown10.xyzw = rotation;
    entries.at(5).unknown40 |= 4;
    unknown6c = 1;
    const Record00f691a0 second = recordOf(6);
    const Float4A inverse6(-first.turn.rotation.lanes.x, -first.turn.rotation.lanes.y,
                           -first.turn.rotation.lanes.z, first.turn.rotation.lanes.w);
    second.turn.after(inverse6, &rotation);
    entries.at(6).unknown20.unknown10.xyzw = rotation;
    entries.at(6).unknown40 |= 4;
    unknown6c = 1;
    const Record00f691a0 third = recordOf(7);
    const Float4A inverse7(-second.turn.rotation.lanes.x, -second.turn.rotation.lanes.y,
                           -second.turn.rotation.lanes.z, second.turn.rotation.lanes.w);
    third.turn.after(inverse7, &rotation);
    entries.at(7).unknown20.unknown10.xyzw = rotation;
    entries.at(7).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69920 */
void Object016bf710::slot4()
{
    FUN_00f67000(this, 0, 7);
    const Record00f691a0 record = recordOf(8);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[8].parent);
    Float4A rotation;
    const Float4A inverse(-parent.unknown50.unknown10.xyzw.x, -parent.unknown50.unknown10.xyzw.y,
                          -parent.unknown50.unknown10.xyzw.z, parent.unknown50.unknown10.xyzw.w);
    record.turn.after(inverse, &rotation);
    entries.at(8).unknown20.unknown10.xyzw = rotation;
    entries.at(8).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69b60 */
void Object016bf760::slot4()
{
    FUN_00f67000(this, 0, 7);
    const Record00f691a0 record = recordOf(12);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[12].parent);
    Float4A rotation;
    const Float4A inverse(-parent.unknown50.unknown10.xyzw.x, -parent.unknown50.unknown10.xyzw.y,
                          -parent.unknown50.unknown10.xyzw.z, parent.unknown50.unknown10.xyzw.w);
    record.turn.after(inverse, &rotation);
    entries.at(12).unknown20.unknown10.xyzw = rotation;
    entries.at(12).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69da0 */
void Object016bf7b0::slot4()
{
    FUN_00f67000(this, 0, 16);
    const Record00f691a0 record = recordOf(16);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[16].parent);
    Float4A rotation;
    const Float4A inverse(-parent.unknown50.unknown10.xyzw.x, -parent.unknown50.unknown10.xyzw.y,
                          -parent.unknown50.unknown10.xyzw.z, parent.unknown50.unknown10.xyzw.w);
    record.turn.after(inverse, &rotation);
    entries.at(16).unknown20.unknown10.xyzw = rotation;
    entries.at(16).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69fe0 */
void Object016bf800::slot4()
{
    FUN_00f67000(this, 0, 17);
    FadeSource00f6b880 *source = model->source;
    source->unknowne40 = weight() * 0.5f + 0.5f;
    const Record00f691a0 record = recordOf(17);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[17].parent);
    Float4A rotation;
    const Float4A inverse(-parent.unknown50.unknown10.xyzw.x, -parent.unknown50.unknown10.xyzw.y,
                          -parent.unknown50.unknown10.xyzw.z, parent.unknown50.unknown10.xyzw.w);
    record.turn.after(inverse, &rotation);
    entries.at(17).unknown20.unknown10.xyzw = rotation;
    entries.at(17).unknown40 |= 4;
    unknown6c = 1;
}

/* derived name: a rotation made unit length in place, the unit's VECTOR_W
 * when it is too short to scale */
static inline void normalize(Vec4 &q) /* derived name */
{
    const float lengthSquared = dot4(q, q);
    if (lengthSquared > 1e-10f) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        for (int k = 0; k < 4; ++k)
            lane(q, k) = lane(q, k) * scale;
    } else {
        setLanes(q, VECTOR_W);
    }
}

/* derived name: the rotation a weight of the way from one to another along
 * the straight line, turned to the same half as the first and made unit
 * length (the unit's VECTOR_W when it is too short to scale) */
static inline Vec4 nlerp(const Vec4 &from, const Vec4 &to, float weight) /* derived name */
{
    Vec4 target;
    for (int k = 0; k < 4; ++k)
        lane(target, k) = lane(to, k);
    if (dot4(to, from) < 0.0f) {
        for (int k = 0; k < 4; ++k)
            lane(target, k) = -lane(target, k);
    }
    Vec4 r;
    for (int k = 0; k < 4; ++k)
        lane(r, k) = lane(from, k) + (lane(target, k) - lane(from, k)) * weight;
    normalize(r);
    return r;
}

/* derived name: the rotation a weight of the way from one to another along
 * the arc (FUN_00f6ee70's body), by the straight line when they are close */
static inline Vec4 slerp(const Vec4 &from, const Vec4 &to, float weight) /* derived name */
{
    Vec4 target;
    for (int k = 0; k < 4; ++k)
        lane(target, k) = lane(to, k);
    const float d = dot4(to, from);
    if (d < 0.0f) {
        for (int k = 0; k < 4; ++k)
            lane(target, k) = -lane(target, k);
    }
    const float cosine = fabsf(d);
    if (cosine >= 0.95f)
        return nlerp(from, target, weight);
    const float angle = acosf(fade013e7030::clamp(cosine, -1.0f, 1.0f));
    const float sine = sqrtf(1.0f - cosine * cosine);
    const float a = sinf(angle * (1.0f - weight)) / sine;
    const float b = sinf(angle * weight) / sine;
    Vec4 r;
    for (int k = 0; k < 4; ++k)
        lane(r, k) = lane(from, k) * a + lane(target, k) * b;
    return r;
}

/* derived names: the joints of the model's four limbs: the root, the middle and the end */
static const int D_1523cb0[4][3] = {{9, 10, 11}, {13, 14, 15}, {22, 23, 24}, {25, 26, 27}};

/* derived name: a vector's length by x, y and z */
static inline float lengthOf(const Float4A &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived name: how far one point is from another */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived names: this file's limbLengths() (func_00fba4b0.cpp's, 0xf6a87c to 0xf6aad1) */
inline Float4A limbLengths(Object016d3ad0 *fade, const Float4A &point, int end, int root,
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

/* derived name: one point less another, the first's w kept (func_00fba4b0.cpp's): the other's lanes
 * by value, the point's w read with its x, y and z ahead of the differences (0xf6ab2d to 0xf6ab5d,
 * 0xf6abdf to 0xf6ac05) */
static inline Float4A less(const Float4A &point, Float4A origin) /* derived name */
{
    return Float4A(point.x - origin.x, point.y - origin.y, point.z - origin.z, point.w);
}

/* derived name: the unit direction from one point to another, the second's w kept; nothing where
 * they are one point (0xf6ab2d to 0xf6acad, twice; FUN_013df660 has the same, 0x13df6e6 to
 * 0x13df821) */
static inline Float4A directionTo(const Float4A &from, const Float4A &to) /* derived name */
{
    const Float4A way = less(to, from);
    const float square = way.x * way.x + way.y * way.y + way.z * way.z;
    const float scale = square - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
    return Float4A(scale * way.x, scale * way.y, scale * way.z, way.w);
}

const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                               const Float4 &value);                     /* derived name */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* derived names: this file's FUN_013df660 (its own copies of the constants), its one call taken in
 * line (0xf6aa80 to 0xf6b00a) */
inline int solveLimb(Turns013df660 *turns, const Reach013df660 *reach) /* derived name */
{
    Float4A first;
    first = VECTOR_W.floats();
    Float4A second;
    second = VECTOR_W.floats();
    if (!FUN_00f53f00(reach->lengths.x, reach->lengths.y, reach->lengths.z, reach->axis.unaligned(),
                      first, second))
        return 0;
    Float4A middle(0.0f, 0.0f, 0.0f, 0.0f);
    /* where the middle is to lie: the root's place moved along its z axis, turned as the limb's
     * end is toward the target, then as the record's function says. A step of its own: its
     * vectors' slots are the rotation's and the second product's after it (-0x180 and -0x190
     * here, 0xf6ac80 and 0xf6ae6e, 0xf6ac6a and 0xf6afa6; -0xc0 and -0xd0 in FUN_013df660,
     * 0x13df7fc and 0x13df9c6, 0x13df7f1 and 0x13dfae7), below `middle`, which it sets */
    {
        const Float4A toEnd = directionTo(reach->root.unknown0, reach->end.unknown0);
        const Float4 toTarget(directionTo(reach->root.unknown0, reach->target));
        Float4A turn;
        turn = VECTOR_W.floats();
        FUN_013d0100(turn, &toEnd, toTarget);
        Float4A across = axisZ(reach->root.unknown10.xyzw);
        Float4A turned;
        FUN_01343bb0(&turned, across, turn);
        across = turned;
        if (reach->skeleton)
            debugDrawAxis(reach->skeleton, reach->root.unknown0, axisZ(reach->root.unknown10.xyzw));
        middle.set(reach->root.unknown0.x + across.x, reach->root.unknown0.y + across.y,
                   reach->root.unknown0.z + across.z, reach->root.unknown0.w);
        if (reach->move)
            middle = reach->move(*reach, middle);
    }
    const Float4A unit(VECTOR_W);
    Float4A rotation(unit.x, unit.y, unit.z, unit.w);
    Matrix010c25d0 matrix;
    matrix.rows[0] = VECTOR_X.v;
    matrix.rows[1] = VECTOR_Y.v;
    matrix.rows[2] = VECTOR_Z.v;
    matrix.rows[3] = VECTOR_W.v;
    if (FUN_00f52470(&matrix, &middle, reach->root.unknown0.x, reach->root.unknown0.y,
                     reach->root.unknown0.z, reach->target.x, reach->target.y, reach->target.z,
                     2)) {
        FUN_013cee80(&rotation.x, &matrix);
        normalizeRotation(rotation);
    }
    /* the root's lanes are read before the second product's call and stored after it (0xf6af98 to
     * 0xf6affc; 0x13dfadf to 0x13dfb1c in FUN_013df660), the call's operand the product itself */
    const Float4A upper = product(rotation, first);
    const Float4A root = upper;
    const Float4A lower = product(upper, second);
    turns->root = root;
    turns->middle = lower;
    return 1;
}

// NONMATCHING: 644 of 654 aligned, 654 instructions, 3483 bytes for 3471, every slot and the frame
// (0x248) the base's (round 2296D). 0xf6a99c to the end is the base's. Left, all of it order and
// registers in front of that: the target's entries are loaded behind the two table words (the base
// before them, 0xf6a4d5), the middle joint's index and the end's two copies in other registers
// (0xf6a747 to 0xf6a783), and the axis's address made once more over the last joint (0xf6a99c)
/* derived names: fades one of the model's four limbs in or out and, while it has a weight, bends
 * it so that its end reaches its target entry's point (+0x10): the fade's entries of the root and
 * the middle take the turns found, each entry's flag 1 and the fade's word at +0x6c set after it.
 * The hind limbs (2 and 3) stay while either of the two arguments asks for it, the fore limbs
 * while both do. 0 when there is no weight or no solution */
int Object016ca198::slot7(int limb, int isOn, float amount)
{
    if (limb == 2 || limb == 3) {
        if (isOn || amount > 0.0f) {
            if (state == 3 || state == 0)
                state = 1;
        } else if (state == 1 || state == 2) {
            state = 3;
        }
    } else {
        if (isOn && amount > 0.0f) {
            if (state == 3 || state == 0)
                state = 1;
        } else if (state == 1 || state == 2) {
            state = 3;
        }
    }
    if (weight() < 1e-5f)
        return 0;
    const int root = D_1523cb0[limb][0];
    const int end = D_1523cb0[limb][2];
    const Vector4 target(owner->target->entries[end].unknown10.unknown0);
    const Frame016c1128 frame(joint(this, root).unknown50);
    debugDrawAxis(model, frame.unknown0, axisY(frame.unknown10.xyzw));
    Reach013df660 reach;
    reach.target = target.floats();
    reach.root = joint(this, root).unknown50;
    const int middle = D_1523cb0[limb][1];
    reach.end = joint(this, end).unknown50;
    reach.lengths = limbLengths(this, target.floats(), end, root, middle);
    reach.skeleton = model;
    Turns013df660 turns;
    turns.root = VECTOR_W.floats();
    turns.middle = VECTOR_W.floats();
    if (!solveLimb(&turns, &reach))
        return 0;
    debugDrawAxis(model, frame.unknown0, axisY(turns.root));
    entries.at(root).unknown0.unknown10.xyzw = turns.root;
    entries.at(root).unknown40 |= 1;
    unknown6c = 1;
    entries.at(middle).unknown0.unknown10.xyzw = turns.middle;
    entries.at(middle).unknown40 |= 1;
    unknown6c = 1;
    return 1;
}

/* derived names: the class whose vtable is at 0x16bf8a0
 * (config/vtables.derived.base.txt, made by FUN_00f59e00); slot 4 is
 * FUN_00f6b4a0, slot 7 FUN_00f6a330 */
class Object016bf8a0 : public Object016ca198 /* derived name */
{
  public:
    float time; /* +0x70: the blend's time, 0 to 1 */
};

// NONMATCHING: 982 bytes against 977 since round 1804F (the joint's +0x60 is now Float4A, one model with
// FUN_013ce660's; this unit's slerp still takes the lane class, so the joint's rotation is built into a
// Vector4 here: OPEN, the slerp's operands to be one class); before it 161/209, 949 bytes against 977
// (round 1482B, three compiles): the order and the
// joint are the base's; left: (1) the unit's VECTOR_W in the short arm is loaded lane by lane as
// floats (`vinsertps`) where the base loads two 64-bit words and builds the lanes from them (the
// setLanes copy reaching the vector as integers; normalize() in place did not change it); (2) the
// dot products' operand order in the slerp (base `to * from`) and the sum's pairing in both; the
// dot taken before the target's copy put the target's load first (worse, taken back)
/* derived name: slot 4: unless slot 7 says no for the source's int at
 * +0x6e0 and float at +0x5c8, the fade's 28th entry takes the rotation
 * between the 28th joint's (+0x60) and the 28th target entry's vector at
 * +0x20, by the eased time, and its flag 1 */
void FUN_00f6b4a0(Object016bf8a0 *self) /* derived name */
{
    if (!self->slot7(3, self->model->source->unknown6e0, self->model->source->unknown5c8))
        return;
    const Float4A &joint27 = joint(self, 27).unknown50.unknown10.xyzw;
    const Vector4 from(joint27.x, joint27.y, joint27.z, joint27.w);
    const Float4A &to = self->owner->target->entries[27].unknown10.unknown10.xyzw;
    const float t = self->time;
    float weight;
    if (t < 0.5f)
        weight = fade013e7030::easeInSine(t * 2.0f) * 0.5f;
    else
        weight = fade013e7030::easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    const Vec4 rotation = slerp(from.v, to.vector(), weight);
    _mm_store_ps(&self->entries.at(27).unknown0.unknown10.xyzw.x, rotation);
    self->entries.at(27).unknown40 |= 1;
    self->unknown6c = 1;
}

/* derived name: slerp through pointers, the result set with an unaligned store */
void FUN_00f6ee70(Vector4Loop *out, const Vector4Loop *from, const Vector4Loop *to, float weight)
{
    const Vector4Loop r = slerp(*from, *to, weight);
    out->set(r.v[0], r.v[1], r.v[2], r.v[3]);
}

/* the part's constructor (in line in FUN_00f58fd0): Object016d6a50's
 * (tlg_game_object016c2098.h) member for member, then its own members after
 * the parts are cleared again: the int, a vector set from a copy of VECTOR_W
 * (both halves read first: 0xf5953b to 0xf59563), two runs of (-45, 45, 0,
 * 1) as one 32-byte constant and the float */
inline Object016d39f0::Object016d39f0()
    : unknown8(0), unknown10(0), unknown18(0), unknown1c(1.0f), unknown20(0), unknown28(0),
      unknown30(0), unknown38(30.0f), unknown3c(30.0f), unknown40(0), unknownd0(_mm_setzero_ps()),
      unknowne0(VECTOR_W.v), unknownf0(_mm_setzero_ps()), unknown100(VECTOR_W.v), unknown110(),
      unknown150(0), unknown158(0.8f), unknown15c(10.0f), unknown160(0),
      unknown170(lanes(VECTOR_W)), unknown180(lanes(VECTOR_W)), unknown190(0.0f, 0.0f, 0.0f, 0.0f),
      unknown1a0(1.0f)
{
    setLanes(unknown1b0, VECTOR_W);
    setLanes(unknown1c0, VECTOR_W);
    unknown1d0 = 0.0f;
    unknown1d4 = 0.0f;
    unknown1d8 = 0.0f;
    unknown1dc = 0.0f;
    unknown1e0 = 1.0f;
    unknown1f4 = 0;
    pool.make(0, 0);
    pool.get()->flags &= ~2u;
    part50.clear();
    part90.clear();
    unknown210 = 4;
    setLanes(unknown220, VECTOR_W);
    unknown230 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
    unknown240 = Float4(-45.0f, 45.0f, 0.0f, 1.0f);
    unknown250 = 45.0f;
}

/* the name Object016bf378's constructor sets */
extern const char D_15c5326[10];

/* FUN_00f58fd0: the constructor of the registered boyA_gaze_Instance (0x8e0
 * bytes; registered by FUN_00f54e40): the form of Object016c2098's
 * (FUN_01215b10, func_01225a30.cpp) with this class's members: the part at
 * +0x390 (its pool made), the six arrays from +0x5f8, the part at +0x690,
 * then the body's clears, the name from its string, the registry and the
 * two pointers. */
Object016bf378::Object016bf378(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1d8(0), unknown1dc(1.0f, 1.0f, 1.0f, 1.0f),
      unknown1ec(1.0f), unknown1f0(1.0f), unknown1f4(1.0f, 1.0f, 1.0f, 1.0f),
      unknown204(1.0f, 1.0f, 1.0f, 1.0f), unknown214(1.0f), unknown218(1.0f), unknown21c(1.0f),
      unknown220(), unknown290(28.0f), unknown294(11.0f), unknown298(-8.0f), unknown29c(0),
      unknown2a0(1), unknown340(_mm_setzero_ps()), unknown5f0(1), unknown5f4(0), unknown640(1),
      unknown644(0), unknown8d0(0.0f), unknown8d4(0), unknown8d8(-1), unknown8dc(1)
{
    active2b4 = 0;
    unknown2b8 = 0;
    unknown2a8 = false;
    unknown2ac = -1;
    unknown2b0 = -1;
    name2a4 = Name(D_15c5326, false);
    registry = 0;
    unknown2d8 = 0;
    unknown2e0 = 0;
}

/* derived name: the same text as FUN_00f54500 (func_00f509e0.cpp) over this
 * file's constants: a vector turned toward this file's VECTOR_X or away from
 * it by the curve of its angle from that axis. */
int FUN_00f6e820(Float4A *vector, float (*curve)(float, float, float), float end,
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
