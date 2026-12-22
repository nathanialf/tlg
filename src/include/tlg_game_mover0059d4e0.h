/* src/include/tlg_game_mover0059d4e0.h: what FUN_0059d4e0, FUN_005a4b00,
 * FUN_005a4e70, FUN_005a5b90 and FUN_005a6110 (the calls FUN_0059d3f0 and
 * its four copies queue) read from the machine they are run on
 * (tlg_game_stacks00c09610.h: the step at +0xc, the node at +0x28 and the
 * body at +0x660, whose last slot holds a counted reference to a target). Each call takes the
 * node's component of one type, the target's first record of limits, and
 * moves or turns the body by them. Every name here is derived. */
#ifndef TLG_GAME_MOVER0059D4E0_H
#define TLG_GAME_MOVER0059D4E0_H

#include "tlg_device_thunk.h"
#include "tlg_game_fadeparam013f9ca0.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_stacks00c09610.h"
#include "tlg_game_record006df470.h"
#include "tlg_game_result013685a0.h"
#include "tlg_math.h"

struct Second0059d4e0; /* derived name: what a target's array at +0xf0 holds; not traced */

/* derived names: the first record of a target's limits (+0x48 FUN_005a4e70,
 * +0x58 FUN_005a5b90, +0x68 and +0x6c FUN_0059d4e0, +0x74 FUN_005a4b00) */
struct Limits0059d4e0 {
    u8 unknown0[0x48];
    float unknown48; /* +0x48 */
    u8 unknown4c[0xc];
    float unknown58; /* +0x58 */
    u8 unknown5c[0xc];
    float deadZone; /* +0x68: below it a tilt is no tilt (FUN_0059d4e0) */
    float turnRate; /* +0x6c: degrees a step at most (FUN_0059d4e0) */
    u8 unknown70[0x4];
    float unknown74; /* +0x74 */
};

/* derived names: the object a body's slot refers to, a clip played on a
 * time (FUN_013fa6f0 and its copies): bit 0 of its flags makes it loop, its
 * first and last frames (the last negative: the frames' last); its records
 * of limits at +0xa8, their count after them */
struct Target0059d4e0 : Object016b9108 {
    u8 unknown24[0xc];
    unsigned flags; /* +0x30: bit 0 the clip loops */
    u8 unknown34[0x4];
    int first; /* +0x38: negative counts as 0 */
    int last;  /* +0x3c: negative counts as the frames' last */
    u8 unknown40[0x20];
    Object016c7fb0 *frames; /* +0x60 */
    u8 unknown68[0x40];
    Limits0059d4e0 **limits; /* +0xa8 */
    unsigned limitCount;     /* +0xb0 */
    u8 unknownb4[0x3c];
    Second0059d4e0 **seconds; /* +0xf0 */
    unsigned secondCount;     /* +0xf8 */
    u8 unknownfc[0x24];
    u8 unknown120[0x10]; /* +0x120: its address handed on */

    /* the first record, null when there is none */
    Limits0059d4e0 *firstLimits() const
    {
        return limitCount ? limits[0] : 0;
    }

    /* the first of the second array, null when there is none (FUN_013cd810) */
    Second0059d4e0 *firstSecond() const
    {
        return secondCount ? seconds[0] : 0;
    }
};

/* derived names: a slot of the body, 16 bytes: the reference at +0x8 */
struct Slot0059d4e0 {
    u8 unknown0[0x8];
    Ref00503fb0<Target0059d4e0> target; /* +0x8 */
};

/* derived names: the body at +0x660 of the machine: the clips it plays at
 * +0x258 (FUN_0059cc80), its slots at +0x390 with their count after them, a
 * rotation at +0x460 and a position at +0x470 */
struct Body0059d4e0 {
    u8 unknown0[0x258];
    ClipList013fa6f0 clips; /* +0x258 */
    u8 unknown268[0x118];
    Ref00503fb0<Target0059d4e0> target380; /* +0x380: its records read by FUN_013cd810 */
    u8 unknown388[0x8];
    Slot0059d4e0 *slots; /* +0x390 */
    unsigned slotCount;  /* +0x398 */
    u8 unknown39c[0xc4];
    Float4A rotation;        /* +0x460 */
    Vector0077bac0 position; /* +0x470 */

    /* the target of the last slot, null without one (body0059d4e0_currenttarget.cpp) */
    Target0059d4e0 *currentTarget() const;
};

/* SensorExt: registered with 0x50 bytes (FUN_007b1760, 0x7b1ba9), a
 * component without fields of its own */
struct SensorExt : Object01343880 {
    u8 unknown34[0x1c];
};

/* derived names: something the sensor has found: where, whether, and what */
struct Found007aa900 {
    Float4A point; /* +0x0 */
    u8 unknown10[0x20];
    int found; /* +0x30 */
    u8 unknown34[0x1c];
    Object016b9108 *object; /* +0x50 */
    u8 unknown58[0x68];
};

/* derived names: the same of the longer record the first kind reads */
struct FoundFar007aa900 {
    Float4A point; /* +0x0 */
    u8 unknown10[0x40];
    int found; /* +0x50 */
    u8 unknown54[0x54];
    Object016b9108 *object; /* +0xa8 */
};

/* derived names: the record the fourth kind reads. Where it starts is not
 * known, only that its point is not its first field: the point is read off
 * the sensor (0x7aae43), where the other records' own addresses are made
 * (0x7aaa40, 0x7aab92, 0x7aace4) */
struct FoundLast007aa900 {
    u8 unknown0[0x10];
    Float4A point; /* +0x10 */
    u8 unknown20[0x10];
    int found; /* +0x30 */
    u8 unknown34[0x44];
    Object016b9108 *object; /* +0x78 */
};

/* derived names: the second base of the sensor below, at +0x50 (FUN_007aa900
 * reads the records through `lea rax, [r14+0x50]`, 0x7aaa26, and the kind
 * at +0x14c0 of the whole); the fields named by an offset have the whole's */
struct SensorState007aa900 {
    u8 unknown0[0xd4];
    float tilt; /* +0xd4 */
    u8 unknownd8[0x8];
    Vector0077bac0 velocity; /* +0xe0 */
    u8 unknownec[0x78];
    float unknown1b4; /* +0x164 */
    u8 unknown168[0x1308];
    int targetKind; /* +0x1470: which of the records below is the target, 1 to 5 */
    u8 unknown1474[0x3c];
    int hasHit; /* +0x14b0 */
    u8 unknown14b4[0x4c];
    Result013685a0 hit; /* +0x1500 */
    u8 unknown1570[0x2f0];
    Found007aa900 found1860; /* +0x1860 */
    Found007aa900 found1920; /* +0x1920 */
    u8 unknown19e0[0x4c0];
    FoundFar007aa900 found1ea0; /* +0x1ea0 */
    u8 unknown1f50[0x3d0];
    /* +0x2320: a flag, and at +0x2330 the rigid body a constraint of the
     * registered "RagdollNodeConstraintDirect" ties its node to (0x7abf7e) */
    Binding006df730 unknown2370;
    u8 unknown2340[0x60];
    FoundLast007aa900 found23a0; /* +0x23a0 */

    /* derived name: the target seen from `position`, empty without one
     * (FUN_007aa900: 0x7aa9d5 to 0x7ab058) */
    Result013685a0 target(const Float4A &position) const;
};

/* derived name: the unit direction from `from` to `to`, the w kept, zero
 * where the two are one point (four times in FUN_007aa900: 0x7aaa61,
 * 0x7aabb3, 0x7aad05, 0x7aae54) */
static inline Float4A directionTo(const Float4A &to, const Float4A &from)
{
    const Float4A delta(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
    const float lengthSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    return Float4A(delta.x * scale, delta.y * scale, delta.z * scale, delta.w);
}

/* derived name: a result made from one of the sensor's records when it holds
 * something, seen from `position` (four times in FUN_007aa900, at 0x7aaa33,
 * 0x7aab85, 0x7aacd7 and 0x7aae29: the record's address made before its flag
 * is tested) */
template <class Found>
static inline void takeFound(Result013685a0 &result, const Found &record, const Float4A &position)
{
    if (record.found) {
        result.found = 1;
        result.point = record.point;
        result.unknown40 = directionTo(position, record.point);
        result.object = record.object;
        result.setKind();
    }
}

inline Result013685a0 SensorState007aa900::target(const Float4A &position) const
{
    Result013685a0 result;
    result.clear(); /* the pair one quad, 0x7aa9fa */
    switch (targetKind) {
    case 1:
        takeFound(result, found1ea0, position);
        break;
    case 2:
        takeFound(result, found1860, position);
        break;
    case 3:
        takeFound(result, found1920, position);
        break;
    case 4:
        takeFound(result, found23a0, position);
        break;
    case 5:
        if (hasHit)
            result = hit;
        break;
    }
    return result;
}

/* the node's component of the type at 0x5814678, "CharacterSensorExt"
 * (0x5500 bytes, parent SensorExt), as FUN_0059d4e0 and FUN_005a4e70 read it */
struct Mover0059d4e0 : SensorExt, SensorState007aa900 { /* derived name */
};

static_assert(sizeof(SensorExt) == 0x50 && sizeof(Found007aa900) == 0xc0 &&
                  __builtin_offsetof(SensorState007aa900, targetKind) == 0x1470 &&
                  __builtin_offsetof(SensorState007aa900, hit) == 0x1500 &&
                  __builtin_offsetof(SensorState007aa900, unknown2370) == 0x2320 &&
                  __builtin_offsetof(SensorState007aa900, found23a0.object) == 0x2418,
              "SensorState007aa900");

/* derived names: the node's component of the type at 0x5814e08, as
 * FUN_005a4b00 and FUN_005a5b90 read it: a flag at +0x14d8 and a normal at
 * +0x1640; registered "CustomProxyExt" (0xade0 bytes, FUN_006e1f00), which
 * names its step's turn and move */
struct Slider0059d4e0 : Object01343880 {
    u8 unknown34[0x4fc];
    Float4A up; /* +0x530: the direction FUN_005a6110 turns the body to */
    u8 unknown540[0x650];
    Float4A rotDelta; /* +0xb90: "rotDelta" */
    Float4A posDelta; /* +0xba0: "posDelta" */
    u8 unknownbb0[0x928];
    int unknown14d8; /* +0x14d8 */
    u8 unknown14dc[0x2c];
    /* +0x1508: a node whose parent stands for the character's own while
     * +0x14d8 is set (FUN_007acf80; Body0077bac0's node1508) */
    Object016b85e0 *node1508;
    u8 unknown1510[0x130];
    float normal[3]; /* +0x1640 */
};

/* derived names: the node FUN_005a5b90's arguments carry: a flag at +0x48
 * that turns its slope the other way */
struct Argument0059d4e0 {
    u8 unknown0[0x48];
    int unknown48; /* +0x48 */
};

/* derived names: the rotation between two directions (FUN_00208b90,
 * leaf_00208b90.cpp), 16-byte aligned: a copy of it lane by lane is two
 * 64-bit loads and four 32-bit stores (0x5a639a to 0x5a63d3, 0x5a5f0a to
 * 0x5a5f43), the first of each pair of loads widened over the second, which
 * takes an alignment of eight at least */
struct Object0020d4b0;
void FUN_00208b90(Object0020d4b0 *self, float ax, float ay, float az, float bx, float by,
                  float bz); /* derived name */

struct Object0020d4b0 {
    Object0020d4b0() {}

    Object0020d4b0(float ax, float ay, float az, float bx, float by, float bz)
    {
        FUN_00208b90(this, ax, ay, az, bx, by, bz);
    }

    /* from two vectors, the first a copy made before the second is computed
     * (leaf_00208b90.cpp, the unit of the constructor it calls: the callers
     * hold a unit's VECTOR_Z as integers while the other direction is made
     * unit: a 64-bit load of the copy's x and y and a 32-bit one of its z at
     * 0x43c372 and 0x43c394, and the lanes handed over from integer registers
     * at the calls of 0x31599d, 0x74dfc8, 0xa14241 and 0xb0ab1d too. Their
     * units did not see that the copy is read as three floats, and only the
     * link puts this body in line; the executable keeps no copy) */
    Object0020d4b0(const Float4A &from, const Float4A &to);

    Float4A rotation;
};

/* derived names: a point turned by a rotation (leaf_01343bb0.cpp) */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: a rotation's angles in degrees (leaf_0134ab60.cpp) */
void FUN_0134ab60(Float4A *angles, const Float4A *rotation); /* derived name */

/* derived name: the same by value: the result a temporary of the caller,
 * which shares no stack slot with the values that are dead by then
 * (0x43c4a4, 0x75d0c1) */
static inline Float4A anglesOf(const Float4A &rotation) /* derived name */
{
    Float4A angles;
    FUN_0134ab60(&angles, &rotation);
    return angles;
}

/* derived name: a rotation's axis and angle in degrees (leaf_0134bb20.cpp) */
float FUN_0134bb20(const Float4A &rotation, Float4A &axis); /* derived name */

/* derived names: a rotation of `angle` degrees about the axis (x, y, z)
 * (FUN_00206950, leaf_00206950.cpp; its body FUN_00206a90 normalizes the
 * axis and stores the four lanes) */
struct Object00206a90;
void FUN_00206950(Object00206a90 *self, float x, float y, float z, float angle); /* derived name */

struct Object00206a90 {
    Object00206a90() {}

    explicit Object00206a90(const Float4A &lanes) : rotation(lanes) {}

    Object00206a90(float x, float y, float z, float angle)
    {
        set(x, y, z, angle);
    }

    /* made over in place (FUN_005a5b90: the address the rotation was read
     * at, `mov rdi, r14` at 0x5a5f1f, is the one written at 0x5a5f8d) */
    void set(float x, float y, float z, float angle) /* derived name */
    {
        FUN_00206950(this, x, y, z, angle);
    }

    Float4A rotation;
};

/* derived names: the five calls (leaf_0059d4e0.cpp) */
int FUN_0059d4e0(void *vm, const CallArguments583950 *arguments); /* derived name */
int FUN_005a4b00(void *vm, const CallArguments583950 *arguments); /* derived name */
int FUN_005a4e70(void *vm, const CallArguments583950 *arguments); /* derived name */
int FUN_005a5b90(void *vm, const CallArguments583950 *arguments); /* derived name */
int FUN_005a6110(void *vm, const CallArguments583950 *arguments); /* derived name */

#endif
