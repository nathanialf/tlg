/* src/include/tlg_game_object016c1380.h: the class whose vtable is at
 * 0x016c1380 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C1380_H
#define TLG_GAME_OBJECT016C1380_H

#include "tlg_game_block.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

/* derived names: the 0x1a0-byte element of the array at +0x240 of
 * Object016c1380 (eight, built inline by FUN_010a0940 from +0x240 to
 * +0xf40): its destructor clears the count at +0x48 and sets the int at +0x5c
 * to -1 before the block at +0x40 is released (0x10a2a16: `mov dword
 * [r15+0xde8], 0; mov dword [r15+0xdfc], -1`, then the block at +0xde0). The
 * rest is not traced. */
struct Element016c1380 { /* derived name */

    ~Element016c1380()
    {
        count48 = 0;
        index5c = -1;
    }

    u8 unknown0[0x40];
    OwnedBlock05943280 block40; /* +0x40 */
    int count48;                /* +0x48 */
    u8 unknown4c[0x10];
    int index5c; /* +0x5c: -1 when empty */
    u8 unknown60[0x140];
};

/* derived names: the 0x330-byte member, eight of them from +0xf40 of
 * Object016c1380: a count at +0x0 and an Object00214e10 at +0x10, reset
 * with the count cleared by clear(), which the destructor runs before the
 * object's own destructor (0x10a2906: `mov dword [r15+0x2590], 0`, then
 * FUN_00214e10 and FUN_002150c0 on +0x25a0); FUN_010a0940 builds the
 * object, then six 16-byte vectors from +0x2d0, then clears it. */
struct Collection016c1380 { /* derived name */

    ~Collection016c1380()
    {
        clear();
    }

    void clear() /* derived name */
    {
        count0 = 0;
        FUN_00214e10(&unknown10);
    }

    int count0; /* +0x0 */
    u8 unknown4[0xc];
    Object00214e10 unknown10; /* +0x10 */
    Float4A unknown2d0[6];    /* +0x2d0: not traced */
};

/* derived names: the 0x110-byte member, four of them from +0x28c0 of
 * Object016c1380: two ints, -1 from FUN_010a0940, then two arrays and a
 * block, released last first (0x10a27a2: the block at +0x2c50, then
 * FUN_0134f620 on +0x2c10 and FUN_01347230 on +0x2bf8). The rest is not
 * traced. */
struct Group016c1380 {      /* derived name */
    int unknown0;           /* +0x0: -1 from the constructor */
    int unknown4;           /* +0x4: -1 from the constructor */
    Object01347230 array8;  /* +0x8 */
    Object0134f620 array20; /* +0x20 */
    u8 unknown38[0x28];
    OwnedBlock05943280 block60; /* +0x60 */
    u8 unknown68[0xa8];
};

/* derived names: what the pointer at +0x238 of Object016c1380 leads to; the
 * destructor clears its pointers at +0x77d0 and +0x77d8 while the object is
 * active. Not traced further. */
struct Target016c1380 { /* derived name */
    u8 unknown0[0x77d0];
    void *unknown77d0; /* +0x77d0 */
    void *unknown77d8; /* +0x77d8 */
};

/* derived names: the class whose vtable is at 0x016c1380
 * (config/vtables.derived.base.txt, stored by FUN_010a0940), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_010a2410 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_010a07e0 takes the
 * first type of the pair at 0x5ad1250. The fields are traced where
 * FUN_010a7a40 reads them and where the destructor releases them: the shape
 * of FUN_00fbe380 (leaf_00fbe380.cpp) with this class's offsets, the eight
 * collections from +0xf40 cleared in pairs while the object is active. */
class Object016c1380 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    Object016c1380(const Name &name); /* FUN_010a0940, not written */
    virtual ~Object016c1380();

  private:
    u8 unknown194[0x24]; /* +0x194: in the tail padding of Object013cd320; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0x8];
    OwnedBlock05943280 block1c8; /* +0x1c8 */
    u8 unknown1d0[0x20];
    Name name1f0; /* +0x1f0: released by the destructor */
    u8 unknown1f4[0xc];
    int active200; /* +0x200: cleared by the destructor where it is set */
    u8 unknown204[0x4];

  public:
    Registry00f516f0 *registry; /* +0x208: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x210: the object whose slot 5 made it (FUN_010a76a0) */
    /* +0x218: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

    /* called by its maker's slot 5 with the context (FUN_010a76a0); not traced */
    void FUN_010a2e90(Context016b4560 *context); /* derived name */

  private:
    u8 unknown220[0x18];
    Target016c1380 *target238;             /* +0x238 */
    Element016c1380 elements240[8];        /* +0x240 */
    Collection016c1380 collectionsf40[4];  /* +0xf40 */
    Collection016c1380 collections1c00[4]; /* +0x1c00 */
    Group016c1380 groups28c0[4];           /* +0x28c0 */
    u8 unknown2d00[0x18];
    AtomicRef0045c470<Object016b9108> ref2d18; /* +0x2d18 */
    u8 unknown2d20[0x10];
    Member013455b0 members2d30[8]; /* +0x2d30: each built by FUN_013455b0 */
    u8 unknown32b0
        [0x2e0]; /* to the registered 0x3590 bytes ("condorA_ai_before_postureControl_Instance") */
};

#endif
