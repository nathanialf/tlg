/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include <functional>
#include <new>

#include "tlg_game_array.h"
#include "tlg_game_component00469b70.h"
#include "tlg_game_element01225c30.h"
#include "tlg_game_frames00f3bf40.h"
#include "tlg_game_record00f51f20.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d68e8.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c1cd0.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_unit_x.h"

/* derived names: FUN_01212640 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 13 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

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

Name D_5ad7720(D_15cb5dd, false);
Name D_5ad7724(D_15cb5e6, false);
Name D_5ad7610(D_15c91d2, false);
Name D_5ad7614(D_15c91dc, false);
Name D_5ad7728(D_15c91e6, false);
Name D_5ad772c(D_15c91fa, false);
Name D_5ad7730(D_15c920d, false);
Name D_5ad7734(D_15c921f, false);
Name D_5ad7738(D_15c9233, false);
Name D_5ad773c(D_15c9246, false);
Name D_5ad7630(D_15c9258, false);
Name D_5ad7634(D_15c9270, false);
Name D_5ad7650(D_15c9287, false);

/* FUN_01478060 */
template void Array05943280<FadeEntry01212640>::resize(unsigned);

/* derived name: this file's copy of FUN_013d4610 (func_00f6d1a0.cpp) */
void Object016d68e8::slot2()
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
void Object016d68e8::slot6()
{
    if (state != 0 && unknown6c != 0 && FUN_014763d0() != 0) {
        FadeTarget013d2490 *target = owner->target;
        for (int i = 0; i < target->count; ++i)
            takePose(target->entries[i].unknown70, *model, target->unknown28[i]);
    }
}

/* derived name: the class whose vtable is at 0x16d6930 (config/vtables.derived.base.txt),
 * whose slot 1 calls FUN_014773a0 */
class Object016d6930 : public FadeRig013d1440 /* derived name */
{
  public:
    Object016d6930(FadeModel013d4610 *model, FadeTarget013d2490 *target);
    FadeElement016d7b30 *findElement(const int *id);
    void slot1(void *argument);
    ~Object016d6930();

    int unknown48; /* +0x48: zero from the constructor, after the vptr */
};

/* FUN_01475840: each of the target's entries takes the length of its pose's
 * position, then the target's index of its bone's parent (the count for a
 * root, -1 for a parent the target lacks) */
Object016d6930::Object016d6930(FadeModel013d4610 *model, FadeTarget013d2490 *target)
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

/* FUN_01477560 (the executable's base-object destructor, folded into the
 * complete one here; its complete one, a jump to it, is FUN_01477550): each
 * element deleted and its slot cleared, then the array emptied, before the
 * base class's destructor releases its block */
Object016d6930::~Object016d6930()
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
void FUN_014773a0(Object016d6930 *self) /* derived name */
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

/* derived names: the class of the vtable at 0x16c1dc8; its destructors
 * (0x120af30, 0x120b0c0) and slots 7 and 8 (0x120b200, 0x120b6c0) are not written. Slot 2
 * resets it: the int at +0x10, then the 12 and 13 words at +0x160 and +0xa0
 * cleared, the pairs at +0x1a0 emptied with their block given back, and four
 * more ints cleared. What the cleared fields hold is not traced. */
class Object016c1dc8 /* derived name */
{
  public:
    virtual ~Object016c1dc8();
    virtual void reset(); /* slot 2, FUN_0120b0e0 */
    virtual void slot3(); /* derived name; 0x1af750 */
    virtual void slot4(); /* derived name; 0x1af750 */
    /* slot 5, FUN_01477f00: the pairs emptied and their block given back */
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

void Object016c1dc8::reset()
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

void Object016c1dc8::clearPairs()
{
    unknown1a0.clear();
}

/* derived names: the string the Name at +0x210 is made from (68
 * characters) and the name the object is made under (15) */
extern const char D_15c9060[69];
extern const char D_15c90a5[16];

/* derived name: the complete constructor (called by the creator
 * FUN_011f72a0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, then the name set and the pointers
 * after it cleared (FUN_00f6f220's form) */
Object016c1cd0::Object016c1cd0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(0), unknown1c8(0),
      unknown1cc(1.0f), unknown1d0(1.0f), unknown1d4(1), unknown1d8(1), unknown1dc(0.3f),
      unknown1e0(0.4f), unknown1e4(0.6f), unknown1e8(0.8f), unknown1ec(1.0f), unknown1f0(45.0f),
      unknown1f4(0), unknown1f8(0), unknown1fc(0), unknown200(0), unknown204(0), unknown208(0),
      unknown20c(0), name210(D_15c9060, false), unknown214(40), count288(4)
{
    unknown21c = false;
    unknown220 = -1;
    unknown224 = -1;
    active228 = 0;
    unknown22c = 0;
    name218 = Name(D_15c90a5, false);
    registry = 0;
    unknown248 = 0;
    unknown250 = 0;
}

/* derived name: the record of Object016cd3f8's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of target (leaf_00f8c790.cpp) */
extern const char *D_16c2ae0[4];

/* derived names: FUN_00f3bc70's body (func_00f509e0.cpp, where it is
 * described) for this class, the name read from the object at +0x248 */
void FUN_01206150(Ref00503fb0<Object016cd3f8> *target, Object016c1cd0 *owner,
                  int kind) /* derived name */
{
    AtomicRef0045c470<Object016cd3f8> &slot = owner->refs268[kind];
    if (!slot.get()) {
        Ref00503fb0<Object016cd3f8> made(static_cast<Object016cd3f8 *>(D_5945a38->object(
            Name(String01331840("ChoiceTarget%s%s", owner->unknown248->name.string(),
                                (unsigned)kind < 4 ? D_16c2ae0[kind] : 0)),
            D_58222f8)));
        made.get()->unknowna0 = D_5938c40->world.get();
        made.get()->allowPAOverwrite = 1;
        slot.set(made.get());
    }
    slot.get()->unknown74 = 0;
    new (target) Ref00503fb0<Object016cd3f8>(slot.get());
}

/* derived name: a point turned back in place by the inverse of a rotation (leaf_0135b050.cpp) */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */

/* derived name: a value kept between two bounds, the high one by std::min
 * (cookbook 11800: the clamp its own inline, so the caller gets its select:
 * `vminss`, then `vcmpltss; vandnps` on the share, 0x120211a) */
static inline float clamp01201f40(float value, float low, float high)
{
    return value < low ? low : std::min(value, high);
}

/* derived names: the target point held off the body: taken into the frame
 * of the skeleton's root (its position, the skeleton's plus its data's, and
 * the product of their rotations turned to w not negative), its x kept to
 * one side (1: not above -epsilon, 2: not below epsilon) by a share that
 * grows from 0 to 1 as z goes from 0.2 to 0.4, put back in the world, then
 * taken into the frame of the target's entry 7 and pushed out to 0.35 from
 * it when nearer; written to out after each step (called by FUN_01202480 and
 * FUN_01203d30) */
// NONMATCHING: 1267 bytes for 1343 (1264 before round 1972C, when the frame became Frame016c1128: its
// rotation, the class, handed to FUN_0135b050 by its own address, rbp-0x60 at 0x1202085), 21 of 282
// (rounds 1810F, 1822F): the flow, the calls, both
// lazy joint(fade, 7) reads, the root frame's product and its turn to w not negative (the pointer
// picks, 0x120204b) and the copies out are the base's. Left: (1) the base stores the frame's position
// as a 16-byte zero (0x1201f80) before its lanes; here the zero lanes are dropped; (2) the base builds
// each point (the turned-back target, the held one, the offset, the reach) as a NEW object in one slot
// (-0x40), all four lanes stored each time, the old one read as two 64-bit loads (0x12020d0); here the
// point is assigned in place (y and w not stored again). The share is the base's select (vminss,
// vcmpltss, vandnps at 0x120211a) since round 1822F through clamp01201f40 (cookbook 11800; written
// in line with std::min the low test stays a branch, `vucomiss; ja`). Lead: the points as the by-value
// parameters of two small inline helpers (turned back into a frame, turned out of it: each used twice),
// whose temporaries end with their calls; the frame's zero as Frame016c1128's vector zero.
// Round 1812F (2 compiles, both taken back): the two helpers' bodies are FUN_01206720's too (into the
// frame 0x12070fa..0x1207143, out of it 0x1207181..0x12071c2, the same slot and two-qword read), so
// they are the source's; but the point taken by value as Float4A (returned as Float4A: 1516 bytes,
// 18/286; returned as Float4Data: 1525, 14/285) gives each point its own slot (-0x80, -0x90: the
// by-value temporaries carry no lifetime markers here, cookbook 120's are the callee's own locals)
// and reads the result back as floats or <2 x float> (vmovq), where the base reads two i64 halves
// (0x12020d0) and carries y, z, w and the side's bound as integers into the next point. Open: the type
// whose copy out of the slot SROA types as two i64 halves (the same class as FUN_013e7a70's and
// FUN_013d95f0's pose writes: four qword loads, eight dword stores).
void FUN_01201f40(Float4A *out, Object016d68e8 *fade, int side,
                  const Float4A *target) /* derived name */
{
    Object013cd320 &skeleton = *fade->model;
    Frame016c1128 frame(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                        reinterpret_cast<const Float4A &>(VECTOR_W));
    const float x = skeleton.rootFrame.unknown0.x + skeleton.model->unknown120.x;
    const float y = skeleton.rootFrame.unknown0.y + skeleton.model->unknown120.y;
    const float z = skeleton.rootFrame.unknown0.z + skeleton.model->unknown120.z;
    frame.unknown0.x = x;
    frame.unknown0.y = y;
    frame.unknown0.z = z;
    frame.unknown0.w = skeleton.rootFrame.unknown0.w;
    Quaternion product;
    FUN_013439c0(&product, &skeleton.rootFrame.unknown10, &skeleton.model->unknown140);
    frame.unknown10.xyzw = product.xyzw;
    makeWPositive(frame.unknown10.xyzw);
    Float4A point(target->x - x, target->y - y, target->z - z, target->w);
    FUN_0135b050(&frame.unknown10, &point);
    float bound = point.x;
    if (side == 1) {
        if (point.x > -VECTOR_EPSILON_VALUE)
            bound = -VECTOR_EPSILON_VALUE;
    } else if (side == 2) {
        if (point.x < VECTOR_EPSILON_VALUE)
            bound = VECTOR_EPSILON_VALUE;
    }
    const float height = clamp01201f40(point.z, 0.2f, 0.4f);
    const float share = (height - 0.2f) * 5.0f;
    point = Float4A(bound + (point.x - bound) * share, point.y, point.z, point.w);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    point.x += x;
    point.y += y;
    point.z += z;
    const Float4A world(point);
    *out = world;

    const FadeTargetEntry013d2490 &entry = joint(fade, 7);
    point = Float4A(world.x - entry.unknown50.unknown0.x, world.y - entry.unknown50.unknown0.y,
                    world.z - entry.unknown50.unknown0.z, world.w);
    FUN_0135b050(&entry.unknown50.unknown10, &point);
    float ox = point.x;
    float oy = point.y;
    float oz = point.z;
    const float lengthSquared = ox * ox + oy * oy + oz * oz;
    const float length = sqrtf(lengthSquared);
    if (length < 0.35f) {
        const float unit = lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / length : 0.0f;
        ox = ox * 0.35f * unit;
        oy = oy * 0.35f * unit;
        oz = oz * 0.35f * unit;
    }
    point = Float4A(ox, oy, oz, point.w);
    const FadeTargetEntry013d2490 &again = joint(fade, 7);
    FUN_0134b990(&again.unknown50.unknown10.xyzw, &point);
    point.x = again.unknown50.unknown0.x + point.x;
    point.y = again.unknown50.unknown0.y + point.y;
    point.z = again.unknown50.unknown0.z + point.z;
    const Float4A placed(point);
    *out = placed;
}

/* derived names: a two-bone limb as FUN_01475a20 solves it (its other
 * maker is FUN_01202a80): the point the end is to reach, the root's and the
 * middle joint's positions and rotations, the bones' lengths, an axis, an
 * optional pole and a callback FUN_01475a20 calls when it is set (slot 2,
 * given the limb and a point, `call [rax+0x10]` at 0x1475cd7) */
struct Limb012140b0 { /* derived name */

    Limb012140b0()
        : rootRotation(VECTOR_W), endRotation(VECTOR_W), lengths(0.0f, 0.0f, 0.0f, 0.0f),
          axis(VECTOR_Z), pole(0)
    {
    }

    Vector4 point;        /* +0x0 */
    Vector4 rootPosition; /* +0x10 */
    Vector4 rootRotation; /* +0x20 */
    Vector4 endPosition;  /* +0x30 */
    Vector4 endRotation;  /* +0x40 */
    Float4A lengths;      /* +0x50: FUN_01213150's */
    Vector4 unknown60;    /* +0x60 */
    Float4 axis;          /* +0x70 */
    const Vector4 *pole;  /* +0x80: read when not null */
    u8 unknown88[0x8];
    std::function<Float4A(const Limb012140b0 &, const Float4A &)> adjust; /* +0x90 */
};

/* derived names: the two rotations FUN_01475a20 gives, the root's and the
 * middle joint's, the unit's VECTOR_W until it does */
struct LimbRotations012140b0 { /* derived name */

    LimbRotations012140b0() : root(VECTOR_W), middle(VECTOR_W) {}

    Vector4 root;   /* +0x0 */
    Vector4 middle; /* +0x10 */
};

/* derived name: solves the limb, nonzero when the rotations were found */
int FUN_01475a20(LimbRotations012140b0 *rotations, const Limb012140b0 *limb);

// NONMATCHING: 989 bytes for 1004 single-unit, 15 of 196 (round 1960C). Under the Frame model (the target
// entry's +0x50 one Frame016c1128, round 1958C) the rotation's address is kept on both paths and the position
// read after the join, as in the base. First divergence, instruction 6: the base copies `root` into ebx and
// spills it from there (`mov ebx, edx` 0x12140cb, `mov [rbp-0x150], ebx` 0x12140ed, its index sign-extended
// from ebx 0x12140f7); here it is spilled straight from edx. Next: the base loads the VECTOR_W lane copy's
// second qword (rdx, 0x1214120) before the end entry's +0x10 read; here both qwords are loaded after it.
/* derived name: bends the limb root, middle, end so that the end reaches its
 * target entry's point (+0x10), giving the fade entries of the root and the
 * middle joint the rotations found and the end its target entry's rotation
 * (+0x20); each entry's flag 1 and the fade's word at +0x6c set after it */
void FUN_012140b0(Object016d68e8 *fade, int end, int root, int middle) /* derived name */
{
    const Vector4 point =
        reinterpret_cast<const Vector4 &>(fade->owner->target->entries[end].unknown10.unknown0);
    Limb012140b0 limb;
    limb.point = point;
    const FadeTargetEntry013d2490 &rootEntry = joint(fade, root);
    limb.rootPosition = reinterpret_cast<const Vector4 &>(rootEntry.unknown50.unknown0);
    limb.rootRotation = reinterpret_cast<const Vector4 &>(rootEntry.unknown50.unknown10);
    const FadeTargetEntry013d2490 &endEntry = joint(fade, end);
    limb.endPosition = reinterpret_cast<const Vector4 &>(endEntry.unknown50.unknown0);
    limb.endRotation = reinterpret_cast<const Vector4 &>(endEntry.unknown50.unknown10);
    Float4A lengths;
    FUN_01213150(lengths, reinterpret_cast<const Float4 &>(point), end, middle, root, fade);
    LimbRotations012140b0 rotations;
    limb.lengths = lengths;
    if (FUN_01475a20(&rotations, &limb)) {
        reinterpret_cast<Vector4 &>(fade->entries.at(root).unknown0.unknown10) = rotations.root;
        fade->entries.at(root).unknown40 |= 1;
        fade->unknown6c = 1;
        reinterpret_cast<Vector4 &>(fade->entries.at(middle).unknown0.unknown10) = rotations.middle;
        fade->entries.at(middle).unknown40 |= 1;
        fade->unknown6c = 1;
    }
    const Rotation01225c30 rotation = reinterpret_cast<const Rotation01225c30 &>(
        fade->owner->target->entries[end].unknown10.unknown10);
    reinterpret_cast<Rotation01225c30 &>(fade->entries.at(end).unknown0.unknown10) = rotation;
    fade->entries.at(end).unknown40 |= 1;
    fade->unknown6c = 1;
}

/* derived name: the same text as FUN_00f54500 (func_00f509e0.cpp) over this
 * file's constants: a vector turned toward this file's VECTOR_X or away from
 * it by the curve of its angle from that axis. */
int FUN_012150f0(Float4A *vector, float (*curve)(float, float, float), float end,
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

/* derived names: the object at +0x10 of Object016c1f30: its node at +0x248 */
struct Owner01206420 { /* derived name */
    u8 unknown0[0x248];
    Object016b85e0 *node; /* +0x248 */
};

/* derived names: the class whose vtable is at 0x16c1f30
 * (config/vtables.derived.base.txt, stored by FUN_011f8030), the other
 * unit's Object016bf188 (func_00f509e0.cpp) */
class Object016c1f30 /* derived name */
{
  public:
    virtual ~Object016c1f30();
    virtual void slot2(); /* derived name */
    virtual void slot3(Array05943280<Record00f51f20> *records,
                       const Source00f3bf40 *source); /* derived name */

  private:
    Target00f3bf40 *target8; /* +0x8 */
    Owner01206420 *owner10;  /* +0x10 */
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

/* derived names: FUN_01206420, slot 3: the target's position set from the
 * source's first frame; then, when the owner's node has a component of the
 * type D_57d4a68 points to, the game's flag is set and the component's
 * current slot is not 4 or 5, the source's point placed by its second frame
 * (turned by the rotation, moved by the position) is appended with its int */
void Object016c1f30::slot3(Array05943280<Record00f51f20> *records, const Source00f3bf40 *source)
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
