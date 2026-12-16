/* src/include/tlg_game_object016b2468.h: the class whose vtable is at
 * 0x16b2468 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2468_H
#define TLG_GAME_OBJECT016B2468_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016b2430.h"
#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"

/* derived names: an entry of the block at +0xa8, 0xb0 bytes (`imul rax,
 * rax, 0xb0` over the count at -8), 16-byte aligned (the cookie is 0x10
 * bytes: the block freed at -0x10), with a counted reference at +0x98 that
 * its destructor releases; the rest is not traced */
struct Entry016b2468 {                           /* derived name */
    Float4A unknown0;                            /* +0x0: not traced */
    u8 unknown10[0x88];                          /* +0x10: not traced */
    AtomicRef0045c470<Object016b9108> reference; /* +0x98 */
    u8 unknowna0[0x10];                          /* +0xa0: not traced */
};

/* derived names: the object FUN_00a7eaa0 is handed (its second argument)
 * as FUN_00a82c70 reads it: a point at +0x50. The class is not traced (the
 * name's index at +0xc, pointers at +0x118 and +0x138 in FUN_00a7eaa0). */
struct Holder00a82c70 { /* derived name */
    u8 unknown0[0x50];  /* +0x0: not traced */
    Float4A unknown50;  /* +0x50 */
};

/* derived names: the class whose vtable is at 0x16b2468
 * (config/vtables.derived.base.txt, stored by FUN_00a7d7e0 FUN_00a7e620),
 * the type FUN_002370b0 registers as "Ai2AreaInformation" (0x5828c88,
 * 0x3b0 bytes; regs.txt), held by the condor at +0x6f8 (`mov edi, 0x3b0` before operator new in its creator
 * FUN_00a7d680), derived from Object016b9108 (`call 0xcb6310` first in the
 * constructor; the root's destructor in line last in the destructor). Its
 * complete destructor FUN_00a7e620 frees the two blocks and empties the
 * three reference arrays, then the members' destructors run last first (the
 * two shape objects' in line); FUN_00a7ea80, slot 1, is the deleting one.
 * The destructor is the class's key function, so its file
 * (leaf_00a7e620.cpp) emits the vtable. */
class Object016b2468 : public Object016b9108 /* derived name */
{
  public:
    explicit Object016b2468(const Name &name); /* FUN_00a7d7e0 */
    virtual ~Object016b2468();

    /* FUN_00a82c70 (leaf_00a7e620.cpp), called twice by FUN_00a7eaa0 */
    void FUN_00a82c70(Holder00a82c70 *holder, Float4A point, int reset); /* derived name */

    /* FUN_00a82880 (leaf_00a7e620.cpp), tail-called by FUN_00a7eaa0 and
     * called by FUN_003073c0 */
    void FUN_00a82880(Holder00a82c70 *holder); /* derived name */

    /* the radial rays at +0x90: a script function (FUN_00336820) tests
     * the count, then searches the second and the first */
    const RefArray0134f620<Object016b2430> &areas() const /* derived name */
    {
        return references90;
    }

  private:
    Name name24;                                    /* +0x24: zero from the constructor */
    int unknown28;                                  /* +0x28: 1 from FUN_00a82c70 */
    int unknown2c;                                  /* +0x2c: four times it, 4 at least, is +0x30 */
    int unknown30;                                  /* +0x30 */
    float unknown34;                                /* +0x34: handed to the four objects at +0x78 */
    float unknown38;                                /* +0x38: the point's y (FUN_00a82c70) */
    float unknown3c;                                /* +0x3c: the same */
    u8 unknown40[0x10];                             /* +0x40: not traced */
    Float4A unknown50;                              /* +0x50: the point FUN_00a82c70 is handed */
    Float4A unknown60;                              /* +0x60: the holder's point */
    u8 unknown70[0x8];                              /* +0x70: not traced */
    RefArray0134f620<Object016b2430> references78;  /* +0x78 */
    RefArray0134f620<Object016b2430> references90;  /* +0x90 */
    Entry016b2468 *entriesa8;                       /* +0xa8: new[] */
    u8 *blockb0;                                    /* +0xb0: new[], elements not traced */
    Array01343a80<u32> valuesb8;                    /* +0xb8: elements not traced */
    int unknownd0;                                  /* +0xd0: 0 from FUN_00a82c70 */
    u8 unknownd4[0xc];                              /* +0xd4: not traced */
    Array01343a80<u32> valuese0;                    /* +0xe0: elements not traced */
    AtomicRef0045c470<Object016b9108> referencef8;  /* +0xf8 */
    AtomicRef0045c470<Object016b9108> reference100; /* +0x100 */
    Array01343a80<Ref00503fb0<Object016b9108>> references108; /* +0x108 */
    Array01343a80<Ref00503fb0<Object016b9108>> references120; /* +0x120 */
    Array01343a80<Ref00503fb0<Object016b9108>> references138; /* +0x138 */
    int unknown150;          /* +0x150: 0 from FUN_00a82c70 when asked */
    u8 unknown154[0xc];      /* +0x154: not traced */
    Float4A unknown160;      /* +0x160: zero from FUN_00a82c70 when asked */
    u8 unknown170[0xc];      /* +0x170: not traced */
    int unknown17c;          /* +0x17c: 0 from FUN_00a82c70; FUN_00a7eaa0 compares it with 1 */
    u8 unknown180[0x30];     /* +0x180: not traced */
    Object0134a810 shape1b0; /* +0x1b0 (vptr 0x16c7338) */
    u8 unknown240[0x40];     /* +0x240: not traced */
    Object0134b370 shape280; /* +0x280 (vptr 0x16c7448) */
    u8 unknown3a0[0x4];      /* +0x3a0: not traced */
    int unknown3a4;          /* +0x3a4: 0 from FUN_00a82c70 */
    u8 unknown3a8[0x8];      /* +0x3a8: not traced */
};

#endif
