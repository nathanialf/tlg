/* src/include/tlg_game_object016b2468.h: the class whose vtable is at
 * 0x16b2468 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2468_H
#define TLG_GAME_OBJECT016B2468_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134b370.h"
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

/* derived names: the class whose vtable is at 0x16b2468
 * (config/vtables.derived.base.txt, stored by FUN_00a7d7e0 FUN_00a7e620),
 * 0x3b0 bytes (`mov edi, 0x3b0` before operator new in its creator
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

  private:
    Name name24;                                             /* +0x24: zero from the constructor */
    u8 unknown28[0x50];                                      /* +0x28: not traced */
    Array01343a80<Ref00503fb0<Object016b9108>> references78; /* +0x78 */
    Array01343a80<Ref00503fb0<Object016b9108>> references90; /* +0x90 */
    Entry016b2468 *entriesa8;                                /* +0xa8: new[] */
    u8 *blockb0;                                             /* +0xb0: new[], elements not traced */
    Array01343a80<u32> valuesb8;                             /* +0xb8: elements not traced */
    u8 unknownd0[0x10];                                      /* +0xd0: not traced */
    Array01343a80<u32> valuese0;                             /* +0xe0: elements not traced */
    AtomicRef0045c470<Object016b9108> referencef8;           /* +0xf8 */
    AtomicRef0045c470<Object016b9108> reference100;          /* +0x100 */
    Array01343a80<Ref00503fb0<Object016b9108>> references108; /* +0x108 */
    Array01343a80<Ref00503fb0<Object016b9108>> references120; /* +0x120 */
    Array01343a80<Ref00503fb0<Object016b9108>> references138; /* +0x138 */
    u8 unknown150[0x60];                                      /* +0x150: not traced */
    Object0134a810 shape1b0;                                  /* +0x1b0 (vptr 0x16c7338) */
    u8 unknown240[0x40];                                      /* +0x240: not traced */
    Object0134b370 shape280;                                  /* +0x280 (vptr 0x16c7448) */
    u8 unknown3a0[0x10];                                      /* +0x3a0: not traced */
};

#endif
