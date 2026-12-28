/* src/include/tlg_game_object016d6730.h: the members at +0x4a0 and +0x2d0
 * of the classes whose destructors are 0x11cf340 and 0x129f5b0 and their
 * bases (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D6730_H
#define TLG_GAME_OBJECT016D6730_H

#include "tlg_libc.h"
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object011e3df0.h"
#include "tlg_game_object013f7ea0.h"
#include "tlg_game_object0140ccc0.h"
#include "tlg_game_object016d7eb0.h"

/* derived names: the class whose vtable is at 0x16d6708
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_01473dd0, FUN_001af750), no destructor among them. The destructor,
 * inlined at 0x11cf58a, stores the vtable and releases the arrays at +0x80
 * and +0x40, the array of lists at +0x28 (24-byte elements, each a list)
 * and the array at +0x10: the fields of Object016d7eb0
 * (tlg_game_object016d7eb0.h). The rest is not traced. */
class Object016d6708 /* derived name */
{
  public:
    /* slot 0, FUN_013e7660 here: the frame kept at +0x60 */
    virtual void slot0(const Frame016c1128 *frame); /* derived name */
    /* slot 1: each key's pair made relative to the one before it (the
     * first to the frame at +0x60) into the element `element` of its list */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    struct FadeModel013d4610 *model; /* +0x8: kept by the class below's slot 3 */
    Array05943280<u32>
        values10; /* +0x10: 4-byte values, made one for each key (the count at +0x98) */
    Array05943280<List013e72e0<Frame016c1128>> lists28; /* +0x28: tlg_game_object016d7eb0.h */
    Array05943280<Frame016c1128> pairs40;               /* +0x40: made one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;         /* +0x60: the frame slot 0 is given */
    Array05943280<float> values80; /* +0x80: one for each key, the lengths of their positions */
    unsigned count;                /* +0x98: the number of keys */
    u8 unknown9c[0x78];
    int root114; /* +0x114: the element of the first list slot 0 places the frame on */
};

/* derived names: the keys' points kept while they are blended, and the part
 * of the blend each key takes: its start and its end between 0 and 1
 * (FUN_014728e0 reads the three through one address: the points at +0x0,
 * 0x14729be, the ends at +0x208, 0x14729d0) */
struct Blend014728e0 { /* derived name */
    Float4A points[26];
    float starts[26]; /* +0x1a0 */
    float ends[26];   /* +0x208 */
};

/* derived names: the class over it whose vtable is at 0x16d6730
 * (config/vtables.derived.base.txt): slot 0 is its own (FUN_01471f40), slot
 * 3 its own (FUN_014741f0). Its destructor, inlined at 0x11cf501, stores
 * that vtable and releases the blocks at +0x138 and +0x118. Slot 0 is its
 * key function (leaf_01471f40.cpp); the rest is not traced. */
class Object016d6730 : public Object016d6708 /* derived name */
{
  public:
    /* slot 0, FUN_01471f40 here: the frame kept, and the first list's
     * element `root114` placed on it kept at +0x160 with its x axis */
    virtual void slot0(const Frame016c1128 *frame); /* derived name */
    /* slot 3: the model kept, then each key's frame set made `frames` frames
     * long (func_011e4930.cpp, the unit of the VECTOR_W its frames are built
     * from) */
    virtual void FUN_014741f0(struct FadeModel013d4610 *model, unsigned frames);

    /* derived name: frame `index` of the keys' lists posed in the world, then
     * the 26 lengths' sum and each one's share of its rest length
     * (leaf_01471b70.cpp; called by FUN_011d38f0 and FUN_011dd5c0) */
    void toWorld(int index);

    /* derived name: the frame made the model's pose of the bone at +0x198,
     * the root element and its axis with it, as slot 0 does for a frame it
     * is given (FUN_011dd3c0, func_011e4930.cpp) */
    void takeBonePose();

    /* derived name: the keys' frames made from their positions in the world:
     * each frame turned by the arc from the segment before it to its own
     * (func_011e4930.cpp; called by FUN_011d38f0 and FUN_011dd5c0) */
    void turnAlong(const Array05943280<Float4A> &points);

    /* the keys' points moved from the blend's to the given ones, `part` of
     * the way (not written; called by FUN_011d38f0 and FUN_011e4640) */
    void FUN_014728e0(const Array05943280<Float4A> &points, Blend014728e0 *blend,
                      float part); /* derived name */

  protected:
    OwnedBlock05943280 block118; /* +0x118 */
    u8 unknown120[0x10];
    float length130;             /* +0x130: added to length154 for the reach (FUN_011e4080) */
    float length134;             /* +0x134: the lengths' sum but the first */
    OwnedBlock05943280 block138; /* +0x138 */
    u8 unknown140[0x10];
    int unknown150;   /* +0x150: the last key whose height counts (FUN_011e4080) */
    float length154;  /* +0x154 */
    float unknown158; /* +0x158 */
    u8 unknown15c[0x4];
    Frame016c1128 frame160;  /* +0x160: the root element placed on the frame */
    Float4A axis180;         /* +0x180: the x axis of the rotation at +0x170 */
    Object011e3df0 *context; /* +0x190 (tlg_game_object011e3df0.h) */
    int bone198;             /* +0x198: the bone whose pose the frame is made (FUN_011dd3c0) */
    u8 unknown19c[0x24];

    /* derived names: the blocks' floats, one for each key: the rest lengths
     * (+0x118) and the lengths' shares of them (+0x138) */
    const float *restLengths() const
    {
        return static_cast<const float *>(block118.get());
    }

    float *shares() const
    {
        return static_cast<float *>(block138.get());
    }
};

/* derived names: the member at +0x4a0 of the class whose destructor is
 * 0x11cf340: a class over Object016d6730 with no slot of its own, so its
 * vtable has the same content as its base's: the base stores ONE address
 * for both (0x16d6730: `lea rbx, [rip+...]; mov [r14+0x4a0], rbx` at
 * 0x11cf4a6, again at 0x11cf501 after its own members; the constructor
 * 0x11ce120 likewise). Its destructor releases the part at +0x1540
 * (FUN_0140ccc0) and the block at +0x1c0. The rest is not traced. */
class Member011cf340 : public Object016d6730 /* derived name */
{
  public:
    /* FUN_011e4080 (leaf_011e4080.cpp; called twice by FUN_011d38f0): where
     * and when the owner's record comes down on the tail */
    void FUN_011e4080(int limited); /* derived name */

    /* FUN_011e4640 (leaf_011e4640.cpp; called twice by FUN_011dd5c0): the
     * blend into the given points taken a step on */
    void FUN_011e4640(const Array05943280<Float4A> &points, int restart); /* derived name */

  private:
    OwnedBlock05943280 block1c0; /* +0x1c0 */
    u8 unknown1c8[0xd18];
    float blendPart;     /* +0xee0: how far the blend is, 0 to 1 */
    float blendTime;     /* +0xee4: the time it takes */
    Blend014728e0 blend; /* +0xef0 */
    u8 unknown1160[0x50];
    Float4A positions[26]; /* +0x11b0: the first keys', placed (FUN_011e4080) */
    u8 unknown1350[0xf0];
    Float4 landing; /* +0x1440 */
    u8 unknown1450[0xd0];
    float rise;     /* +0x1520: from the lowest key up to the landing's height */
    float fallTime; /* +0x1524: until the record is at that height */
    float start;    /* +0x1528: the step's time and the fall's */
    float end;      /* +0x152c: the same */
    int reachable;  /* +0x1530: 0 where a limited fall is too short */
    int outOfReach; /* +0x1534: 1 where the record is farther than the tail reaches */
    u8 unknown1538[0x8];
    Object0140ccc0 part1540; /* +0x1540 */
};

/* derived names: the member at +0x2d0 of the class whose destructor is
 * 0x129f5b0 and its two bases, the same construction: the class whose
 * vtable is at 0x16d7bb0 (slots FUN_013e7660, FUN_0148a850, FUN_001af750;
 * the fields of Object016d6708), the class over it whose vtable is at
 * 0x16d7bd8 (the same three slots in the base: its slot 1 is its own, of
 * the same bytes; arrays at +0xa8 and +0xc8), and the member over that
 * with no slot of its own (an array at +0x2e0, the part at +0x300 destroyed
 * by FUN_013f7ea0): 0x16d7bd8 is stored for both (0x129f716, 0x129f771). */
class Object016d7bb0 /* derived name */
{
  public:
    /* in line in FUN_0129ea30 with ten keys: Object016d5e90's constructor
     * (tlg_game_object01439e30.h), each frame's first vector cleared by a
     * memset (the second induction variable of the loop at 0x129efa0) */
    explicit Object016d7bb0(unsigned count) : model(0), count(count)
    {
        values10.resize(count);
        sets28.resize(count);
        frames40.resize(count);
        values80.resize(count);
        for (u8 key = 0; key < count; ++key) {
            values10[key] = 0;
            values80[key] = 0;
            memset(&frames40[key].unknown0, 0, sizeof(Vec4));
            frames40[key].resetSecond();
        }
    }

    virtual void slot0(); /* derived name: slot 0, FUN_013e7660 here; not traced */
    /* slot 1: Object016d6708's (leaf_0148a850.cpp) */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model;               /* +0x8: null from the constructor */
    Array01343a80<u32> values10;            /* +0x10: one for each key, cleared */
    Array01343a80<FrameSet00fda5c0> sets28; /* +0x28: one for each key (FUN_013e71b0) */
    Array01343a80<Frame016c1128> frames40;  /* +0x40: one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60; /* +0x60 */
    /* +0x80: one for each key, cleared: the lengths between the keys, read
     * as floats (FUN_0129faf0, 0x12a2440) */
    Array01343a80<float> values80;
    unsigned count; /* +0x98: the number of keys */
};

class Object016d7bd8 : public Object016d7bb0 /* derived name */
{
  public:
    /* in line in FUN_0129ea30: one length and one ratio for each key */
    explicit Object016d7bd8(unsigned count) : Object016d7bb0(count), lengthc0(0.0f), lengthc4(0.0f)
    {
        lengthsa8.resize(count);
        ratiosc8.resize(count);
    }

    virtual void toLocal(int index); /* derived name: slot 1, the same bytes (leaf_0148a850.cpp) */

  protected:
    int joint9c;   /* +0x9c: in the base's tail padding; the joint of the track at +0x220, set by
                    FUN_0129faf0 (0x12a04b3) */
    int unknowna0; /* +0xa0: not set by the constructor; not traced */
    Array01343a80<float> lengthsa8; /* +0xa8: each key's own length (0x12a1707) */
    float lengthc0;                 /* +0xc0: the sum of the lengths at +0xa8 past the first */
    float lengthc4;                 /* +0xc4: the sum of the lengths at +0x80 past the first */
    /* +0xc8: each key's length at +0x80 over its own at +0xa8 (0x12a2478) */
    Array01343a80<float> ratiosc8;
};

/* derived names: one of the ten poses blended by the member at +0x2d0: the
 * node and its component found by name (FUN_0129faf0, 0x12a0cb8, 0x12a0d14),
 * the component's state kept with the one it was in before, and the weight
 * between 0 and 1 that follows it (0x12a1bf1..0x12a1d3d) */
struct Pose012a0cb8 { /* derived name */

    Pose012a0cb8() : node(0), component(0), state(0), unknown14(-1), weight(0.0f) {}

    void *node;      /* +0x0 */
    void *component; /* +0x8 */
    int state;       /* +0x10: the component's int at +0xac (2 or 3) */
    int unknown14;   /* +0x14: -1 from the constructor; 0 where the state goes from 3 to 2, 1 from
                        2 to 3 */
    float weight;    /* +0x18 */
};

/* derived names: four points and a pointer to each: FUN_0129faf0 moves the
 * points only through the pointers (0x12a2af7..0x12a2bcf, 0x12a3418..0x12a3465) */
struct Points0129f2b6 { /* derived name */

    Points0129f2b6()
    {
        first = &points[0];
        second = &points[1];
        third = &points[2];
        fourth = &points[3];
        for (int i = 0; i < 4; ++i)
            points[i] = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    Float4A points[4]; /* +0x0 */
    Float4A *first;    /* +0x40 */
    Float4A *second;   /* +0x48 */
    Float4A *third;    /* +0x50 */
    Float4A *fourth;   /* +0x58 */
};

class Member0129f5b0 : public Object016d7bd8 /* derived name */
{
  public:
    Member0129f5b0()
        : Object016d7bd8(10), unknowne0(0), unknowne8(0), unknown2d0(0.0f, 0.0f, 0.0f, 0.0f),
          unknown3e0(0.0f), unknown3e4(0), unknown3e8(0)
    {
        points2e0.resize(10);
        part300.unknown10 = -1;
        part300.unknown14 = 0x2000;
        part300.unknown20 = 0;
        part300.count = 1;
    }

  private:
    void *unknowne0; /* +0xe0: null from the constructor, set by FUN_0129faf0 (0x12a04a5) */
    int unknowne8;   /* +0xe8: 1 while a pose is between its two ends (0x12a1e5c) */
    Pose012a0cb8 posesf0[10]; /* +0xf0 */
    Points0129f2b6 points230; /* +0x230 */
    Frame016c1128 frame290;   /* +0x290 */
    Frame016c1128 frame2b0;   /* +0x2b0 */
    Float4A unknown2d0;       /* +0x2d0: zero from the constructor */
    /* +0x2e0: ten, each key's position (0x12a2747) */
    Array01343a80<Vector4> points2e0;
    Object013f7ea0 part300; /* +0x300 */
    float unknown3e0;       /* +0x3e0: zero from the constructor */
    int unknown3e4;         /* +0x3e4: zero from the constructor, 0 or 1 */
    int unknown3e8;         /* +0x3e8: zero from the constructor, 0 or 1 */
};

static_assert(sizeof(Member0129f5b0) == 0x3f0, "Member0129f5b0: 0x3f0 bytes");

#endif
