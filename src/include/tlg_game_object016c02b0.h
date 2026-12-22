/* src/include/tlg_game_object016c02b0.h: the class whose vtable is at
 * 0x016c02b0 (game region; docs/TARGETS.md), registered as
 * "boyA_jointMiddle_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C02B0_H
#define TLG_GAME_OBJECT016C02B0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object0140ccc0.h"

/* derived names: the fading track whose vtable is at 0x16d4db8
 * (config/vtables.derived.base.txt), the member at +0x220 of the class
 * below: Object016d74b8's fields and constructor
 * (tlg_game_object016c2520.h) */
class Object016d4db8 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d4db8()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade, FUN_013e90a0 (leaf_013e90a0.cpp
     * holds the body) */
    virtual void step(); /* derived name */

  private:
    Owner013fca70 *owner;         /* +0x8: null from the constructor */
    FadeControl013e7030 *control; /* +0x10: null from the constructor */
    int unknown18;                /* +0x18: zero from the constructor */
    Vec4 unknown20;               /* +0x20: zero from the constructor */
    Vec4 unknown30;               /* +0x30: VECTOR_W from the constructor */
    u8 unknown40[0x20];           /* +0x40: zero from the constructor */
    float value;                  /* +0x60 */
    float time;                   /* +0x64 */
    float duration;               /* +0x68: 0.75 from the constructor */
    int restarted;                /* +0x6c */
};

class Object016c02b0;

/* derived names: the four joints' records at +0x290 of the class below, 0x28
 * bytes: made by a loop over the four (0xfdb930), each array four long */
struct Record016c02b0 { /* derived name */

    Record016c02b0() : owner(0), unknown20(1.0f)
    {
        joints.resize(4);
    }

    Object016c02b0 *owner;     /* +0x0: the object itself (0xfdc3c3) */
    Array01343a80<u32> joints; /* +0x8: joints' indices */
    float unknown20;           /* +0x20: 1.0 from the constructor, -1.0 after (0xfdc715) */
};

/* derived names: the record FUN_00fdb6d0 makes two of: an array of three
 * values with its lock at +0x8, 32 cleared bytes from +0x20 and the
 * VECTOR_W of the constructor's file (func_00fe12e0.cpp) at +0x40, a Float4
 * built from it and assigned whole (two 8-byte loads, four 4-byte stores,
 * 0x13e85d3); the pointer is left to the owner. Not traced. */
struct Record013e8590 { /* derived name */
    Record013e8590();

    Object016c02b0 *owner;     /* +0x0: the object itself (0xfdd0e0) */
    Array01343a80<u32> values; /* +0x8 */
    u32 unknown20[8];          /* +0x20 */
    Float4 unknown40;          /* +0x40: VECTOR_W */
};

/* derived names: the 0x70-byte element of the array at +0x3d0: a block at
 * +0x50, released for each element when the array is destroyed (0xfdbfa9:
 * `imul rax, rax, 0x70`, the block read at `[rcx+rax+0x50]`). The rest is
 * not traced. */
struct Element00fdbd90 { /* derived name */
    u8 unknown0[0x50];
    OwnedBlock05943280 block50; /* +0x50 */
    u8 unknown58[0x18];
};

/* derived names: a pair of joints and their frames, 0x70 bytes (two of them,
 * read by FUN_00fdf160 from 0xfe0674) */
struct JointPair016c02b0 { /* derived name */

    JointPair016c02b0() : owner(0), unknown68(0) {}

    Object016c02b0 *owner; /* +0x0: the object itself (0xfde59a) */
    u8 unknown8[0x4];
    int joints[2]; /* +0xc: set at 0xfde65f and 0xfde71f */
    u8 unknown14[0xc];
    Frame016c1128 frame20; /* +0x20 */
    Frame016c1128 frame40; /* +0x40 */
    float unknown60;       /* +0x60: 0.056 at 0xfde5a1 */
    float unknown64;       /* +0x64: 0.016 at 0xfde5ac */
    int unknown68;         /* +0x68: zero from the constructor; not traced */
};

/* derived names: a pinned joint, 0x30 bytes (two of them, given to a call
 * at 0xfe0c5d and 0xfe0c85) */
struct PinnedJoint016c02b0 { /* derived name */

    PinnedJoint016c02b0() : owner(0), side(-1), joint(-1), unknown20(_mm_setzero_ps()) {}

    Object016c02b0 *owner; /* +0x0: the object itself (0xfde8d3) */
    s8 side;               /* +0x8: 0 for one and 1 for the other (0xfde8da, 0xfdea91) */
    int joint;             /* +0xc: a joint's index (0xfde96f) */
    Name name;             /* +0x10: released by the destructor */
    Vec4 unknown20;        /* +0x20: zero from the constructor; not traced */
};

/* derived names: a joint turned after another, 0x80 bytes (two of them, given
 * to FUN_013e8e90); the constructor leaves the pointer */
struct FollowedJoint016c02b0 { /* derived name */

    FollowedJoint016c02b0()
        : disp(0), unknownc(0), unknown10(0), unknown14(-1), joint(0), target(0), unknown60(0.0f),
          unknown64(0.0f), unknown68(0.0f, 0.0f, 0.0f, 0.0f)
    {
    }

    Object016c02b0 *owner; /* +0x0: the object itself (0xfdec5c) */
    int disp;              /* +0x8: _debug_disp_pin at each step (0xfe0dc4) */
    int unknownc;          /* +0xc: 0 at 0xfdec7a */
    int unknown10;         /* +0x10: 1 at 0xfdec85 */
    int unknown14;         /* +0x14: -1 from the constructor */
    int joint;             /* +0x18: a joint's index (0xfe0ca6) */
    int target;            /* +0x1c: a joint's index (0xfe0cf4) */
    Frame016c1128 frame20; /* +0x20: the joint's */
    Frame016c1128 frame40; /* +0x40: the target's */
    float unknown60;       /* +0x60: from the parameters (0xfe0dd7) */
    float unknown64;       /* +0x64: the same (0xfe0de3) */
    Float4 unknown68;      /* +0x68 */
};

/* derived names: the class whose vtable is at 0x016c02b0
 * (config/vtables.derived.base.txt, stored by FUN_00fdb6d0 FUN_00fdbd90),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_00fdbd90 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_00fdb570 takes the
 * first type of the pair at 0x5acf5c8 ("boyA_jointMiddle_Instance", 0x920
 * bytes). The names of its registered fields are the registration's; the
 * rest is traced where its constructor FUN_00fdb6d0, its destructor and its
 * step FUN_00fdc330 use it. */
class Object016c02b0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_00fdb6d0 (func_00fe12e0.cpp, the unit whose VECTOR_W it reads) */
    Object016c02b0(const Name &name);
    virtual ~Object016c02b0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    int _debug_disp_contact_ray; /* +0x1c0 */
    int _debug_disp_pin;         /* +0x1c4 */
    Name name1c8;                /* +0x1c8: set by the constructor, released by the destructor */
    bool unknown1cc;             /* +0x1cc: false from the constructor; not traced */
    int unknown1d0;              /* +0x1d0: -1 from the constructor; not traced */
    int unknown1d4;              /* +0x1d4: -1 from the constructor; not traced */
    int active1d8;               /* +0x1d8: cleared by the destructor where it is set */
    int unknown1dc;              /* +0x1dc: zero from the constructor; not traced */
    Registry00f516f0 *registry;  /* +0x1e0: the array this object is entered in, or null */
    void *unknown1e8;            /* +0x1e8: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x1f0: a counted reference */
    void *unknown1f8;                       /* +0x1f8: null from the constructor; not traced */
    void *unknown200;                       /* +0x200: null from the constructor; not traced */
    u8 unknown208[0x18];
    Object016d4db8 track220;                 /* +0x220 */
    Record016c02b0 records290[4];            /* +0x290 */
    Record013e8590 record330;                /* +0x330 */
    Record013e8590 record380;                /* +0x380 */
    Array01343a80<Element00fdbd90> array3d0; /* +0x3d0: each element owns a block */
    u8 unknown3e8[0x8];
    JointPair016c02b0 pair3f0;      /* +0x3f0 */
    JointPair016c02b0 pair460;      /* +0x460 */
    PinnedJoint016c02b0 pinned4d0;  /* +0x4d0 */
    PinnedJoint016c02b0 pinned500;  /* +0x500 */
    Object013e8670 part530;         /* +0x530: destroyed by FUN_013e8670 */
    FollowedJoint016c02b0 joint820; /* +0x820 */
    FollowedJoint016c02b0 joint8a0; /* +0x8a0 */
};

static_assert(sizeof(Object016c02b0) == 0x920, "Object016c02b0: the registered 0x920 bytes");

#endif
