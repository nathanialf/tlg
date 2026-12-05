/* src/include/tlg_game_record01372af0.h: the records FUN_01372af0 and
 * FUN_01372c50 reset and their polymorphic 48-byte elements, members of
 * Object016af2d8 (+0xe0 and +0x110) and of the classes FUN_00881ef0 and
 * FUN_00882c10 work on (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_RECORD01372AF0_H
#define TLG_GAME_RECORD01372AF0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the 48-byte elements of the array at +0x18 below, each
 * destroyed through its vtable's slot 0 (`call [rax]`); nothing else of
 * them is traced */
class Element01372af0 /* derived name */
{
  public:
    virtual ~Element01372af0();

  private:
    u8 unknown8[0x28];
};

/* derived names: a record that FUN_00881ef0, FUN_00882c10 and the
 * constructor of Object016af2d8 empty through FUN_01372af0: a pointer and
 * two ints, a counted reference another thread may replace at +0x10 and an
 * array of polymorphic elements at +0x18. Their meaning is not traced. */
struct Record01372af0 /* derived name */
{
    /* 0x1372af0: the pointer and the int at +0x8 cleared, the array
     * emptied and its block given back, the reference emptied, then the int
     * at +0xc cleared */
    void reset(); /* derived name */

    void *unknown0;                           /* +0x0 */
    int unknown8;                             /* +0x8 */
    int unknownC;                             /* +0xc */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    Array05943280<Element01372af0> elements;  /* +0x18 */
};

/* derived names: a 48-byte element with a virtual destructor (slot 0, called
 * for each element: `call qword ptr [rax]`); not traced further */
class Element01372c50 /* derived name */
{
  public:
    virtual ~Element01372c50();

  private:
    u8 unknown8[0x28];
};

/* derived names: FUN_01372c50 resets a record that FUN_0087fe50,
 * FUN_00881ef0 and FUN_00882c10 hold: the int at +0x14 cleared, then its
 * first two words, the int at +0x10 made -1 (in that order: the base stores
 * +0x14 first and does not merge it with +0x10), the elements at +0x38 destroyed
 * and their block given back (tlg_game_array.h's clear()), the counted
 * references at +0x50 emptied (clear(0), the out-of-line FUN_0138c8d0),
 * then the 32 bytes from +0x18 cleared. What the fields hold is not
 * traced. */
struct Record01372c50 { /* derived name */
    void reset();       /* derived name */

    void *unknown0;                                        /* +0x0 */
    void *unknown8;                                        /* +0x8 */
    int unknown10;                                         /* +0x10 */
    int unknown14;                                         /* +0x14 */
    void *unknown18[4];                                    /* +0x18 */
    Array05943280<Element01372c50> elements;               /* +0x38 */
    Array05943280<Ref00503fb0<Object016b9108>> references; /* +0x50 */
};

#endif
