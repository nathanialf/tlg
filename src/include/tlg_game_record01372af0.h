/* src/include/tlg_game_record01372af0.h: the records FUN_01372af0,
 * FUN_01372c50 and FUN_01372d20 reset and their polymorphic 48-byte elements, members of
 * Object016af2d8 (+0xe0 and +0x110) and of the classes FUN_00881ef0 and
 * FUN_00882c10 work on (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_RECORD01372AF0_H
#define TLG_GAME_RECORD01372AF0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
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
    /* made empty, then reset (0x87fe50: the reference and the array's
     * fields stored, then the call to 0x1372af0) */
    Record01372af0()
    {
        reset();
    }

    /* 0x1372af0: the pointer and the int at +0x8 cleared, the array
     * emptied and its block given back, the reference emptied, then the int
     * at +0xc cleared */
    void reset(); /* derived name */

    void *unknown0;                           /* +0x0 */
    int unknown8;                             /* +0x8 */
    int unknownC;                             /* +0xc */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    /* +0x18: its lock word at +0x2c made free by the maker (0x87fe9f) */
    Array01343a80<Element01372af0> elements;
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

    /* the arrays made empty, then reset (0x87ff52 to 0x88003e) */
    Record01372c50()
    {
        reset();
    }

    void reset(); /* derived name */

    void *unknown0;     /* +0x0 */
    void *unknown8;     /* +0x8 */
    int unknown10;      /* +0x10 */
    int unknown14;      /* +0x14 */
    void *unknown18[4]; /* +0x18 */
    /* +0x38, +0x50: their lock words at +0x4c and +0x64 made free by the
     * maker (0x87ffe6, 0x880032) */
    Array01343a80<Element01372c50> elements;
    Array01343a80<Ref00503fb0<Object016b9108>> references;
};

/* derived names: a record put back to empty by FUN_01372d20: the name at
 * +0x0 released, the counted reference at +0x8 emptied by compare-and-swap,
 * the name at +0x10 released and the two ints at +0x14 and +0x18 cleared
 * (one 8-byte store). Made by Object016af2d8's constructor at its +0x1c8:
 * the names and the reference empty, then reset (0x8801a9 to 0x8801d9). What
 * the fields hold is not traced. */
struct Record01372d20 { /* derived name */

    Record01372d20()
    {
        reset();
    }

    void reset(); /* derived name; 0x1372d20 */

    Name unknown0;                              /* +0x0 */
    AtomicRef0045c470<Object016b9108> unknown8; /* +0x8 */
    Name unknown10;                             /* +0x10 */
    int unknown14;                              /* +0x14 */
    int unknown18;                              /* +0x18 */
};

#endif
