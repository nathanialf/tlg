/* src/include/tlg_game_object016c17c0.h: the class whose vtable is at
 * 0x016c17c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C17C0_H
#define TLG_GAME_OBJECT016C17C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_fade013e7030.h"
#include "tlg_game_fadetrack013e8390.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016d4d28.h"

/* derived names: the fading track at +0x230 of the class below, its vtable at
 * 0x16d6100 (config/vtables.derived.base.txt): Object016d74b8's fields and
 * constructor (tlg_game_object016c2520.h) */
class Object016d6100 : public FadeTrack013e8390 /* derived name */
{
  public:
    Object016d6100()
        : owner(0), control(0), unknown18(0), unknown20(_mm_setzero_ps()), unknown30(VECTOR_W.v),
          unknown40(), value(0.0f), time(0.0f), duration(0.75f), restarted(0)
    {
    }

    /* slot 3: one step of the sine fade, FUN_01447ec0 (leaf_01447ec0.cpp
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

class Object016c17c0;

/* derived names: a joint's bend, 0x28 bytes, sixteen from +0x2d8 of
 * Object016c17c0 (built in a loop by FUN_01166b80: the array at +0x8 made
 * four long, the float at +0x20 one; stepped by FUN_01174f80); the destructor
 * releases each array's block, unrolled (0x1167ffb up to 0x1167c82).
 * Record016c02b0 (tlg_game_object016c02b0.h) is its copy. */
struct Element016c17c0 { /* derived name */

    Element016c17c0() : owner(0), unknown20(1.0f)
    {
        joints.resize(4);
    }

    Object016c17c0 *owner;     /* +0x0: the object itself (0x11683f4) */
    Array01343a80<int> joints; /* +0x8: joints' indices, the first the one turned */
    float unknown20;           /* +0x20: the turn's scale, one from the constructor */
};

/* derived names: the 0x70-byte record, five of them from +0x560 of
 * Object016c17c0, stepped by FUN_01174640: the owner, three joints' indices
 * (found by name, 0x116c66f, 0x116c72f, 0x116c7ef), two frames and two floats
 * (1.0 and 0.5 from FUN_011681c0, 0x116c87f) */
struct Record016c17c0 { /* derived name */

    Record016c17c0()
        : owner(0), unknown8(0), unknownc(0), unknown10(0), unknown60(0.0f), unknown64(0.0f)
    {
    }

    void *owner;             /* +0x0 */
    int unknown8;            /* +0x8 */
    int unknownc;            /* +0xc */
    int unknown10;           /* +0x10 */
    Frame016c1128 unknown20; /* +0x20 */
    Frame016c1128 unknown40; /* +0x40 */
    float unknown60;         /* +0x60 */
    float unknown64;         /* +0x64 */
};

/* derived names: the 0x70-byte element of the array at +0xab0 of
 * Object016c17c0; its block at +0x50 is released (0x116787d). The rest is not
 * traced. */
struct Entry016c17c0 { /* derived name */
    u8 unknown0[0x50];
    OwnedBlock05943280 block50; /* +0x50 */
    u8 unknown58[0x18];
};

/* derived names: what drives a Slot016c17c0, set by its owner before each
 * step (FUN_0116ef40: 0x117135c to 0x117137f). The slot's constructor clears
 * it whole (0x1c bytes for each slot, 0x11672c7 to 0x116730d). */
struct Drive016c17c0 { /* derived name */
    int unknown0;      /* +0x0 */
    float unknown4;    /* +0x4: a factor (0x14470c0) */
    float unknown8;    /* +0x8 */
    int unknownc;      /* +0xc: 0, 1 or 2 (0x116e98d, 0x116ea79, 0x116eb59) */
    int unknown10;     /* +0x10: a joint's index (0x116ea36) */
    int unknown14;     /* +0x14 */
    int unknown18;     /* +0x18: the last +0x14 (0x144709c) */
};

/* derived names: the 0x60-byte member, four of them from +0xb80 of
 * Object016c17c0, zero from FUN_01166b80 but for the owner, which
 * FUN_011681c0 sets (0x116e986); the destructor releases the name of each
 * (0x11675e4 down to 0x116769e). FUN_01446f20 names it from the two ints at
 * +0x14, FUN_01447030 steps it. */
struct Slot016c17c0 { /* derived name */

    Slot016c17c0() : drive() {}

    /* derived name: the state its step keeps: the holder clears the four
     * slots' after all four are made (0x1167327 to 0x1167373); FUN_01447030
     * sets +0x40 and +0x50 anew together where +0x14 changes (0x1447090,
     * 0x144709f) */
    void reset()
    {
        unknown30 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown40 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown50 = 0.0f;
    }

    void *owner;         /* +0x0: not set by the constructor */
    Drive016c17c0 drive; /* +0x8 */
    Float4A unknown30;   /* +0x30 */
    Float4A unknown40;   /* +0x40 */
    float unknown50;     /* +0x50 */
    Name name54;         /* +0x54 */
};

/* derived names: the member FUN_01166b80 builds at +0xad0: a class over
 * Object016d6178 that adds no slot (its vtable 0x16d6178's constant, merged,
 * stored after the part's constructor, 0x116719a) and a pointer
 * (Track016d5eb8's form, tlg_game_object01439e30.h): nine keys, the frame at
 * +0x60 assigned anew, every frame set one frame long */
class Track016d6178 : public Object016d6178 /* derived name */
{
  public:
    /* the keys and the frames of each (0x1167175, 0x1167210) are the class's
     * own, as the siblings' that stand alone fix theirs (0x1446550, 0x1458a70,
     * 0x1458df0). setSize() and not resize(): inferred from the growth, which
     * has no test of the block's tag (0x116722e; ownerOfBlock(),
     * tlg_game_block.h) */
    Track016d6178() : Object016d6178(9), owner(0)
    {
        frame60 = Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), VECTOR_W.floats());
        for (unsigned i = 0; i < count; ++i)
            sets28.at(i).frames.setSize(1);
    }

    void *owner; /* +0xa0: null from the constructor; not traced */
};

/* derived names: the class whose vtable is at 0x016c17c0
 * (config/vtables.derived.base.txt, stored by FUN_01166b80), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_01167470 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01166a20 takes the
 * first type of the pair at 0x5ad4780. The fields are traced where
 * FUN_01171d10 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, two
 * Object01446550 at +0x790 (tlg_game_object016d4d28.h) and a track member at
 * +0xad0. */
class Object016c17c0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01166b80 (func_01174d00.cpp, the unit whose VECTOR_W it reads) */
    Object016c17c0(const Name &name);
    virtual ~Object016c17c0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    float _WingMid_ArmUp_FixRatio;   /* +0x1c0 */
    float _WingMid_ArmUp_AngleLimit; /* +0x1c4 */
    float _WingMid_Hand_FixRatio;    /* +0x1c8 */
    float _WingMid_Hand_AngleLimit;  /* +0x1cc */
    u32 DisableFlag;                 /* +0x1d0 */
    int Disp2D;                      /* +0x1d4 */
    int Disp3D;                      /* +0x1d8 */
    Name name1dc;               /* +0x1dc: set by the constructor, released by the destructor */
    bool unknown1e0;            /* +0x1e0: false from the constructor; not traced */
    int unknown1e4;             /* +0x1e4: -1 from the constructor; not traced */
    int unknown1e8;             /* +0x1e8: -1 from the constructor; not traced */
    int active1ec;              /* +0x1ec: cleared by the destructor where it is set */
    int unknown1f0;             /* +0x1f0: zero from the constructor; not traced */
    Registry00f516f0 *registry; /* +0x1f8: the array this object is entered in, or null */
    void *unknown200;           /* +0x200: not traced */
    AtomicRef0045c470<Object016b9108> held; /* +0x208: a counted reference */
    void *unknown210;                       /* +0x210: null from the constructor; not traced */
    void *unknown218;                       /* +0x218: null from the constructor; not traced */
    u8 unknown220[0x10];
    Object016d6100 track230;                 /* +0x230 */
    int unknown2a0;                          /* +0x2a0: not set by the constructor; not traced */
    Frame016c1128 frame2b0;                  /* +0x2b0 */
    int unknown2d0;                          /* +0x2d0: not set by the constructor; not traced */
    Element016c17c0 elements2d8[16];         /* +0x2d8 */
    Record016c17c0 records560[5];            /* +0x560 */
    Object01446550 posers790[2];             /* +0x790: each built by FUN_01446550 */
    Array01343a80<Entry016c17c0> entriesab0; /* +0xab0 */
    Track016d6178 trackad0;                  /* +0xad0: nine keys (FUN_01446a80) */
    Slot016c17c0 slotsb80[4];                /* +0xb80 */
    u8 unknownd00[0x10];
};

static_assert(sizeof(Object016c17c0) == 0xd10, "Object016c17c0: the registered 0xd10 bytes");

#endif
