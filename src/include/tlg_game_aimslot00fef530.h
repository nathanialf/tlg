/* src/include/tlg_game_aimslot00fef530.h: what the slots that place the
 * joints of a lift read (slots 3, 4 and 6 of the classes whose vtables are at
 * 0x16c0588, 0x16c05b0 and 0x16c0628, and of their copies in the other
 * unit), and the steps they share (game region; docs/TARGETS.md). Every name
 * here is derived. The helpers are static, one copy in each unit: each reads
 * its unit's constants. */
#ifndef TLG_GAME_AIMSLOT00FEF530_H
#define TLG_GAME_AIMSLOT00FEF530_H

#include "tlg_game_axis01353470.h"
#include "tlg_game_contact00ff5660.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d5140.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the target entries the slots pick among, one for each
 * joint, all 0 when made; the two hands' are set after (the third's zero is
 * stored before the pair, 0xff4673) */
struct EntryIndices00fef530 { /* derived name */

    EntryIndices00fef530()
    {
        indices[0] = 0;
        indices[1] = 0;
        indices[2] = 0;
    }

    int indices[3];
};

/* derived names: a joint's position and its rotation */
struct JointPose00fef530 { /* derived name */

    JointPose00fef530 &operator=(const JointFrame013eb0a0 &frame)
    {
        position = frame.position;
        rotation.xyzw = frame.rotation;
        return *this;
    }

    JointPose00fef530 &operator=(const Frame016c1128 &frame)
    {
        position = frame.unknown0;
        rotation = frame.unknown10;
        return *this;
    }

    Float4A position;    /* +0x0 */
    Quaternion rotation; /* +0x10: copied whole, as the position (0xff3a1e, 0xff3a38) */
};

/* derived names: the joints placed, after a head of 32 bytes */
struct Joints01260be0 { /* derived name */
    u8 unknown0[0x20];
    JointPose00fef530 joints[1]; /* +0x20 */
};

/* derived names: what slot 8 below answers for a node: a word of flags at
 * +0x28, the first tested before the hands are placed (0xff2c50) */
struct Answer00ff2bf0 { /* derived name */
    u8 unknown0[0x28];
    u32 flags; /* +0x28 */
};

/* derived names: what is asked, through its slot 8, whether a node will do
 * for two ints (0xff5759); its class is not traced */
class Asked00ff5660 /* derived name */
{
  public:
    virtual ~Asked00ff5660();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual Answer00ff2bf0 *slot8(Object016b85e0 *node, int first, int second); /* derived name */
};

/* derived names: the state of a node that can be held: a box about the node's
 * position, 2 when it is free, and an int kept by the slots */
struct State00ff5660 { /* derived name */
    u8 unknown0[0x90];
    Float4A low;  /* +0x90 */
    Float4A high; /* +0xa0 */
    int state;    /* +0xb0 */
    u8 unknownb4[0x18];
    int unknowncc; /* +0xcc */
};

/* derived name: the component of the type at 0x5946a58 */
struct Component00ff5660 : Object01343880 { /* derived name */
    u8 unknown34[0x34];
    State00ff5660 *state68; /* +0x68 */
    u8 unknown70[0xc0];
    /* +0x130 and +0x140: FUN_00eb6be0 copies each whole from the component it
     * finds by the type at 0x5946a58 (`vmovaps xmm0, [rdi+0x130]` at
     * 0xeb7a1e, `vmovaps xmm0, [rbx+0x140]` at 0xeb8735); the lengths of
     * their three floats become the emitter's speed and ang_speed */
    Float4A unknown130; /* +0x130 */
    Float4A unknown140; /* +0x140 */
};

extern Type00503fb0 *D_5946a58; /* derived name */

/* derived names: what the slots measure against: a member handed on by
 * address, a frame at +0x200 and a pointer handed on */
struct Reference01260be0 { /* derived name */
    u8 unknown0[0x8];
    Object016b85e0 *node; /* +0x8: the node held */
    u8 unknown10[0xc];
    int unknown1c; /* +0x1c */
    int unknown20; /* +0x20 */
    u8 unknown24[0xc];
    u8 unknown30[0x1b8];     /* +0x30: type not traced; its address is passed */
    Asked00ff5660 *asked1e8; /* +0x1e8 */
    u8 unknown1f0[0x10];
    Float4A position; /* +0x200 */
    Float4A rotation; /* +0x210 */
    void *unknown220; /* +0x220 */
};

/* derived name: the z axis of a rotation by value, through a local of its own (its slot
 * shared from statement to statement, as axisX and axisY) */
static inline Float4 frontAxis(const Float4A &rotation) /* derived name */
{
    Float4A axis;
    FUN_0134b910(&axis, rotation);
    return Float4(axis.x, axis.y, axis.z, axis.w);
}

/* derived name: the fade's target entry `index`, its pose made first */
static inline FadeTargetEntry013d2490 &posedEntry(Object016d5140 *fade, int index)
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[index];
    if (!entry.unknown90) {
        Object013cd320 &skeleton = *fade->model;
        const int pose = target->unknown28[index];
        skeleton.FUN_013ce2d0(&entry.unknown50.unknown0, pose, skeleton.poses);
        skeleton.FUN_013ce660(&entry.unknown50.unknown10, pose, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived name: a vector copied lane by lane, turned in place by a rotation
 * and handed back */
static inline Float4 turnedInPlace(const Float4A &rotation, const Float4 &vector)
{
    Float4A turned(vector);
    FUN_0134b990(&rotation, &turned);
    return Float4(turned);
}

/* a point turned back by a rotation, in place (leaf_0135b050.cpp) */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point); /* derived name */

/* derived name: a point taken into a frame: less its position, turned back by
 * its rotation */
/* The point is a copy: x, y and z are read as floats and w as a word that goes on as it is, all
 * ahead of the subtractions (0x1057564 to 0x105757c, 0x105a46a to 0x105a47f) */
static inline AxisValue01353470 pointInto(const Frame016c1128 &frame, Float4A point)
{
    Float4A moved(point[0], point[1], point[2], point[3]);
    /* the frame's y and z are read from the object the frame stands in, its x through the kept
     * address (0x1058cff to 0x1058d0a) */
    const float x = point[0] - frame.unknown0.x;
    const float y = point[1] - frame.unknown0.y;
    const float z = point[2] - frame.unknown0.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    FUN_0135b050(&frame.unknown10, &moved);
    return moved;
}

/* derived name: a point taken out of a frame, given by its position and its
 * rotation: turned by the rotation, the position added (a contact's two ends,
 * contact00ff5660.cpp; the edge's picked point, FUN_00ff2bf0 at 0xff3aaf) */
static inline AxisValue01353470 pointOutOf(const Float4A &position, const Quaternion &rotation,
                                           const Float4A &point)
{
    Float4A moved(point.unaligned());
    FUN_0134b990(&rotation.xyzw, &moved);
    const float x = moved.x + position.x;
    const float y = moved.y + position.y;
    const float z = moved.z + position.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    return moved;
}

/* derived name: a direction taken into a frame, read back through the
 * pointer the call returns */
static inline Float4A directionInto(const Frame016c1128 &frame, const Float4A &direction)
{
    Float4A turned(direction.unaligned());
    const Float4A &moved = *FUN_0135b050(&frame.unknown10, &turned);
    return Float4A(moved[0], moved[1], moved[2], moved[3]);
}

/* derived name: a contact taken out of a node's space, the node's position and
 * rotation given (contact00ff5660.cpp) */
Contact00ff5660 contactOutOf(const Float4A &position, const Quaternion &rotation,
                             const Contact00ff5660 &contact);

/* derived name: a matrix's rotation handed back by value, w not negative: the value keeps its four
 * lanes behind the choice (0x1116000 to 0x1116015; the other arm, 0x111601e, writes nothing to it).
 * FUN_01225d40 has the same four stores, a jump and no later use of the slot (0x1225f3b to
 * 0x1225f4d) */
static inline Vector4Loop rotationOf(const Matrix010c25d0 &matrix)
{
    Vector4Loop q;
    FUN_013cee80(q.v, &matrix);
    makeWPositive(q);
    return q;
}

/* derived name: the rotation looking along `toward` with its up along `up`,
 * the unit's VECTOR_W when there is none */
static inline void look(Vector4Loop &rotation, const Float4A &up, const Float4 &toward, int axes)
{
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, toward.x, toward.y, toward.z, axes)) {
        rotation = rotationOf(matrix);
    } else {
        const Float4A unit(VECTOR_W);
        rotation.set(unit.x, unit.y, unit.z, unit.w);
    }
}

/* derived name: look into a rotation that is a class without an array (its
 * slot is far from the guard, 0xff3eae: rbp-0x150, where the quaternion read
 * from the matrix is at -0xb0; a joint's own, 0xff4425 and 0xff442d) */
static inline void look(Float4A &rotation, const Float4A &up, const Float4 &toward, int axes)
{
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, toward.x, toward.y, toward.z, axes)) {
        Vector4Loop turn;
        matrix.getRotation(turn);
        _mm_store_ps(&rotation.x, turn.vector());
    } else {
        const Float4A unit(VECTOR_W);
        rotation.set(unit.x, unit.y, unit.z, unit.w);
    }
}

#endif
