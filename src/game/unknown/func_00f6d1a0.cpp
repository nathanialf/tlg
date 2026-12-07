/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_blend013d43c0.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_object016d3ad0.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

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
        reinterpret_cast<Vector4 &>(entry.unknown50) =
            model->skeleton.poses[target->unknown28[i]].rotation;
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
            takePose(target->entries[i].unknown70, model, target->unknown28[i]);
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
        FUN_013ce2d0(&model->skeleton, &entry.unknown50, index, model->skeleton.poses);
        FUN_013ce660(&model->skeleton, &entry.unknown60, index, model->skeleton.poses);
        takePose(entry.unknown70, self->model, target->unknown28[i]);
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
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[i];
        FUN_013ce2d0(&skeleton, &entry.unknown50, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown60, index, skeleton.poses);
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
class Object016bf670 : public Object016ca148 /* derived name */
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

/* FUN_00f691a0 */
// NONMATCHING: 46/129, 574 bytes against 569 (round 1151B, four compiles; round 1451S, two): the
// frame and the shared static are the base's (the lookup an inline member of Object016ca148 whose
// local static every override reads, 0x5ace970); left, the same in each of the four: (1) the
// static's three zero ints stored one by one in the base, the first two merged into a qword here;
// (2) the record's copy: the base moves the rotation with one `vmovaps` (the copy member by member:
// two vector moves, then the ints as a dword and a qword), here Float4A's lane copy constructor gives
// four dword moves, each load chained after the previous store; a trivially copyable rotation makes
// the position and rotation one 32-byte copy (two ymm moves for the 0x30-byte record, compiled)
void Object016bf670::slot4()
{
    FUN_00f67000(this, 0, 4);
    const Record00f691a0 record = recordOf(4);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[4].parent);
    Float4A rotation;
    const Float4A inverse(-lane(parent.unknown60, 0), -lane(parent.unknown60, 1),
                          -lane(parent.unknown60, 2), lane(parent.unknown60, 3));
    FUN_013439c0(&rotation, &inverse, &record.rotation);
    reinterpret_cast<Float4A &>(entries.at(4).unknown20.unknown10) = rotation;
    entries.at(4).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69920 */
// NONMATCHING: 46/129, 574 bytes against 569 (round 1151B, four compiles; round 1451S, two): the
// frame and the shared static are the base's (the lookup an inline member of Object016ca148 whose
// local static every override reads, 0x5ace970); left, the same in each of the four: (1) the
// static's three zero ints stored one by one in the base, the first two merged into a qword here;
// (2) the record's copy: the base moves the rotation with one `vmovaps` (the copy member by member:
// two vector moves, then the ints as a dword and a qword), here Float4A's lane copy constructor gives
// four dword moves, each load chained after the previous store; a trivially copyable rotation makes
// the position and rotation one 32-byte copy (two ymm moves for the 0x30-byte record, compiled)
void Object016bf710::slot4()
{
    FUN_00f67000(this, 0, 7);
    const Record00f691a0 record = recordOf(8);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[8].parent);
    Float4A rotation;
    const Float4A inverse(-lane(parent.unknown60, 0), -lane(parent.unknown60, 1),
                          -lane(parent.unknown60, 2), lane(parent.unknown60, 3));
    FUN_013439c0(&rotation, &inverse, &record.rotation);
    reinterpret_cast<Float4A &>(entries.at(8).unknown20.unknown10) = rotation;
    entries.at(8).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69b60 */
// NONMATCHING: 46/129, 574 bytes against 569 (round 1151B, four compiles; round 1451S, two): the
// frame and the shared static are the base's (the lookup an inline member of Object016ca148 whose
// local static every override reads, 0x5ace970); left, the same in each of the four: (1) the
// static's three zero ints stored one by one in the base, the first two merged into a qword here;
// (2) the record's copy: the base moves the rotation with one `vmovaps` (the copy member by member:
// two vector moves, then the ints as a dword and a qword), here Float4A's lane copy constructor gives
// four dword moves, each load chained after the previous store; a trivially copyable rotation makes
// the position and rotation one 32-byte copy (two ymm moves for the 0x30-byte record, compiled)
void Object016bf760::slot4()
{
    FUN_00f67000(this, 0, 7);
    const Record00f691a0 record = recordOf(12);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[12].parent);
    Float4A rotation;
    const Float4A inverse(-lane(parent.unknown60, 0), -lane(parent.unknown60, 1),
                          -lane(parent.unknown60, 2), lane(parent.unknown60, 3));
    FUN_013439c0(&rotation, &inverse, &record.rotation);
    reinterpret_cast<Float4A &>(entries.at(12).unknown20.unknown10) = rotation;
    entries.at(12).unknown40 |= 4;
    unknown6c = 1;
}

/* FUN_00f69da0 */
// NONMATCHING: 46/129, 574 bytes against 569 (round 1151B, four compiles; round 1451S, two): the
// frame and the shared static are the base's (the lookup an inline member of Object016ca148 whose
// local static every override reads, 0x5ace970); left, the same in each of the four: (1) the
// static's three zero ints stored one by one in the base, the first two merged into a qword here;
// (2) the record's copy: the base moves the rotation with one `vmovaps` (the copy member by member:
// two vector moves, then the ints as a dword and a qword), here Float4A's lane copy constructor gives
// four dword moves, each load chained after the previous store; a trivially copyable rotation makes
// the position and rotation one 32-byte copy (two ymm moves for the 0x30-byte record, compiled)
void Object016bf7b0::slot4()
{
    FUN_00f67000(this, 0, 16);
    const Record00f691a0 record = recordOf(16);
    const FadeTargetEntry013d2490 &parent = joint(this, owner->target->entries[16].parent);
    Float4A rotation;
    const Float4A inverse(-lane(parent.unknown60, 0), -lane(parent.unknown60, 1),
                          -lane(parent.unknown60, 2), lane(parent.unknown60, 3));
    FUN_013439c0(&rotation, &inverse, &record.rotation);
    reinterpret_cast<Float4A &>(entries.at(16).unknown20.unknown10) = rotation;
    entries.at(16).unknown40 |= 4;
    unknown6c = 1;
}

/* derived name: the dot product of two rotations, lane by lane */
static inline float dot4(const Vec4 &a, const Vec4 &b) /* derived name */
{
    float r = 0.0f;
    for (int k = 0; k < 4; ++k)
        r += lane(a, k) * lane(b, k);
    return r;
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

/* derived names: the class whose vtable is at 0x16bf8a0
 * (config/vtables.derived.base.txt, made by FUN_00f59e00); slot 4 is
 * FUN_00f6b4a0, slot 7 FUN_00f6a330 */
class Object016bf8a0 : public FadeState00f6a330 /* derived name */
{
  public:
    float time; /* +0x70: the blend's time, 0 to 1 */
};

// NONMATCHING: 161/209, 949 bytes against 977 (round 1482B, three compiles): the order and the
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
    const Vec4 &from = joint(self, 27).unknown60;
    const Vec4 &to = self->owner->target->entries[27].unknown20;
    const float t = self->time;
    float weight;
    if (t < 0.5f)
        weight = fade013e7030::easeInSine(t * 2.0f) * 0.5f;
    else
        weight = fade013e7030::easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    self->entries.at(27).unknown0.unknown10 = slerp(from, to, weight);
    self->entries.at(27).unknown40 |= 1;
    self->unknown6c = 1;
}

/* derived names: the rotation `from` turned toward `to` by the weight, the
 * shorter way (`to` negated when the dot product is negative): along the arc
 * (the arc cosine of the dot product, the two sines over the arc's sine) when
 * the two are more than a little apart, else the straight blend normalised,
 * VECTOR_W when that is too short (FUN_013d43c0, FUN_013dee70 and
 * FUN_0147ac80 call it; it reads this file's VECTOR_W, 0x5ace8f0) */
static Vector4Loop blendNormalized(const Vector4Loop &from, const Vector4Loop &to,
                                   float weight) /* derived name */
{
    Vector4Loop target(to);
    if (dot(from, target) < 0.0f)
        target = -target;
    const Vector4Loop r = lerp013d43c0(from, target, weight);
    const float length2 = dot(r, r);
    if (length2 > 1e-10f)
        return r * (1.0f / sqrtf(length2));
    const Float4Data w = reinterpret_cast<const Float4Data &>(VECTOR_W);
    Vector4Loop identity;
    identity.v[0] = w.x;
    identity.v[1] = w.y;
    identity.v[2] = w.z;
    identity.v[3] = w.w;
    return identity;
}

// NONMATCHING: 130 lines of 142 in order, 591 bytes in the base (round 1500D, three compiles): the frame, the
// arc's branch to its two sines and the stores are the base's. Left: (1) the two products of the arc's sum,
// lane 0 crossed: the base multiplies a splat of each sine by the reloaded `from` ([rbx]) and the spilled target
// ([rbp-0x40]), here lane 0 of each product takes the other operand (vinsertps and vblendps build the two vectors:
// the per-lane adds' operands are ordered differently in lane 0, so the SLP lanes do not line up); (2) the
// normalised blend's dot product: the base multiplies target by from (target first) and sums (z + x) + (w + y),
// here from first and (x + z) + (y + w): Reassociate's ranks, unchanged by the source's operand order (compile 2
// swapped both dots and every product and gave the same object). The first dot product took the base's order once
// `*from` and `*to` were read for it before the copy of `to` (compile 3)
void FUN_00f6ee70(Vector4Loop *out, const Vector4Loop *from, const Vector4Loop *to, float weight)
{
    const float d = dot(*from, *to);
    Vector4Loop target(*to);
    if (d < 0.0f)
        target = -target;
    const float cosine = fabsf(d);
    Vector4Loop r;
    if (cosine < 0.95f) {
        const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f));
        const float inverseSine = 1.0f / sqrtf(1.0f - cosine * cosine);
        const float a = sinf((1.0f - weight) * angle) * inverseSine;
        const float b = sinf(weight * angle) * inverseSine;
        r = *from * a + target * b;
    } else {
        r = blendNormalized(*from, target, weight);
    }
    for (int i = 0; i < 4; ++i)
        out->v[i] = r.v[i];
}
