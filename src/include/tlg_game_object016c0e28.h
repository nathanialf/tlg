/* src/include/tlg_game_object016c0e28.h: the class whose vtable is at
 * 0x016c0e28 (game region; docs/TARGETS.md), registered as
 * "boyA_runBank_Instance". The names of its registered fields are the
 * registration's; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016C0E28_H
#define TLG_GAME_OBJECT016C0E28_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_frame.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the fading track whose vtable is at 0x16d53e8
 * (config/vtables.derived.base.txt), below the track of the class below:
 * Object016d74b8's fields and constructor (tlg_game_object016c2520.h) */
class Object016d53e8 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d53e8()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade, FUN_013f33b0 (leaf_013f33b0.cpp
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

/* derived names: the settings of the track below, +0x280 of the class
 * below: the offset and the angle are written from the registered fields at
 * each step (0x10277bd, 0x10277ad) */
struct BankParam016c0e28 { /* derived name */

    BankParam016c0e28() : unknown0(18.0f), axisOffsetY(1.0f), unknown8(0.125f), maxAngle(25.0f) {}

    float
        unknown0; /* +0x0: the angle the bank's is divided by (0x1027fdf); 18.0 from the constructor */
    float axisOffsetY; /* +0x4: _axis_offset_y at each step */
    float unknown8;    /* +0x8: 0.125 from the constructor; not traced */
    float maxAngle;    /* +0xc: _bank_max_angle at each step */
};

/* derived names: the track at +0x290 of the class below, its vtable at
 * 0x16c0ea8, stored after its base's (0x1026ac2). Its own fields follow its
 * base's: FUN_01027740 reads the settings at +0x70 (0x1027fdf) and the
 * owner's _enable_4dir_bank through the pointer at +0x8 (0x102805a,
 * 0x1028122), and the constructor clears them after its own vtable
 * (0x1026ac9) */
class Object016c0ea8 : public Object016d53e8 /* derived name */
{
  public:
    Object016c0ea8()
        : param(0), unknown78(0.0f), unknown7c(0.0f), unknown80(0.0f, 0.0f, 0.0f, 0.0f),
          unknown90(0.0f, 0.0f, 0.0f, 0.0f), unknowna0(0.0f, 0.0f, 0.0f, 0.0f),
          unknownb0(0.0f, 0.0f, 0.0f, 0.0f), unknownc0(0)
    {
    }

    /* slot 3: the step held back by the owner's DisableFlag, FUN_0102f960
     * (leaf_0102f960.cpp holds the body) */
    virtual void step(); /* derived name */

    const BankParam016c0e28 *param; /* +0x70 */
    float unknown78;                /* +0x78 */
    float unknown7c;                /* +0x7c */
    Float4A unknown80;              /* +0x80: the four vectors zero from the constructor */
    Float4A unknown90;              /* +0x90 */
    Float4A unknowna0;              /* +0xa0: copied from the next at each step (0x1027d23) */
    Float4A unknownb0;              /* +0xb0 */
    int unknownc0;                  /* +0xc0: zero from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x016c0e28
 * (config/vtables.derived.base.txt, stored by FUN_010267b0 FUN_010271a0),
 * over Object00c1b7f0 and Object013cd320: its destructor FUN_010271a0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01026650 takes the
 * first type of the pair at 0x5acff28 (0x500 bytes). Its fields are traced
 * where its constructor FUN_010267b0, its destructor, FUN_01027740 and
 * FUN_0102ce10 use them. */
class Object016c0e28 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_010267b0 (func_0102fcb0.cpp, the unit whose VECTOR_W it reads) */
    Object016c0e28(const Name &name);

    virtual ~Object016c0e28();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u32 DisableFlag; /* +0x1c0: bit 0 holds the track back (FUN_0102f960) */
    u8 unknown1c4[0x4];
    /* +0x1c8 to +0x20f: the joints' indices (0x10277dd reads the trunk's first) */
    Array01343a80<int> jtId_trunk;
    Array01343a80<int> jtId_foot_L;
    Array01343a80<int> jtId_foot_R;
    float _bank_max_angle;      /* +0x210 */
    float _axis_offset_y;       /* +0x214 */
    float _bank_interp_lv;      /* +0x218 */
    float _recover_interp_lv;   /* +0x21c */
    int _enable_4dir_bank;      /* +0x220 */
    int _disp_axis;             /* +0x224 */
    int _disp_pose;             /* +0x228 */
    Name name22c;               /* +0x22c: set by the constructor, released by the destructor */
    bool unknown230;            /* +0x230: false from the constructor; not traced */
    int unknown234;             /* +0x234: -1 from the constructor; not traced */
    int unknown238;             /* +0x238: -1 from the constructor; not traced */
    int active23c;              /* +0x23c: cleared by the destructor where it is set */
    int unknown240;             /* +0x240: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x248: the array this object is entered in, or null */
    void *unknown250;           /* +0x250: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x258: a counted reference */
    void *unknown260;                       /* +0x260: null from the constructor; not traced */
    void *unknown268;                       /* +0x268: null from the constructor; not traced */
    u8 unknown270[0x10];
    BankParam016c0e28 param280; /* +0x280: what track290 points at from its owner's set-up */
    Object016c0ea8 track290;    /* +0x290 */
    /* +0x360 to +0x3a7: the poses of the trunk and the two feet's joints
     * (0x10277ed copies the trunk's) */
    Array01343a80<Frame016c1128> poses360;
    Array01343a80<Frame016c1128> poses378;
    Array01343a80<Frame016c1128> poses390;
    u8 unknown3a8[0x8];
    void *unknown3b0; /* +0x3b0: null from the constructor; not traced */
    u8 unknown3b8[0x18];
    Frame016c1128 frame3d0;                 /* +0x3d0 */
    Frame016c1128 frame3f0;                 /* +0x3f0 */
    Array01343a80<Frame016c1128> frames410; /* +0x410: two from the constructor */
    Array01343a80<Frame016c1128> frames428; /* +0x428: four from the constructor */
    Array01343a80<Frame016c1128> frames440; /* +0x440: four from the constructor */
    Array01343a80<u32> values458;           /* +0x458: four from the constructor, not set */
    Array01343a80<u32> values470;           /* +0x470: four from the constructor, not set */
    Frame016c1128 frame490;                 /* +0x490 */
    Frame016c1128 frame4b0;                 /* +0x4b0 */
    Vec4 unknown4d0;                        /* +0x4d0: VECTOR_W from the constructor */
    Vec4 unknown4e0;                        /* +0x4e0: VECTOR_W from the constructor */
    u8 unknown4f0[0x10];

    /* derived name: the five arrays given their sizes, the constructor's
     * first statement (0x1026d49 to 0x1027072). That it is a function is
     * inferred: all five growths keep the test of the block's tag, which goes
     * where a growth stands in the constructor itself (ownerOfBlock(),
     * tlg_game_block.h) */
    void sizeArrays()
    {
        frames410.resize(2);
        frames428.resize(4);
        frames440.resize(4);
        values458.resize(4);
        values470.resize(4);
    }
};

static_assert(sizeof(Object016c0e28) == 0x500, "Object016c0e28: the registered 0x500 bytes");

#endif
