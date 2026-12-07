/* src/include/tlg_game_object00fe9c50.h: the objects FUN_00fe9c50 and
 * FUN_01256320 give up (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00FE9C50_H
#define TLG_GAME_OBJECT00FE9C50_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016d4b78.h"

/* derived names: what FUN_00fe9c50 is given: the class whose vtable is at
 * 0x16d4de8 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_00fe2710 and its destructor 0x13eb8e0, leaf_013eb8d0.cpp), whose
 * references at +0x1d0 and +0x1d8 FUN_00fe9c50 empties and whose objects at
 * +0x1e8 and +0x228 and block at +0x220 it deletes. The holder at +0x2c8 of
 * the class whose destructor is 0xfe2200 deletes it through slot 1 after the
 * call. The destructor deletes the three, calls FUN_00fe9c50, then destroys
 * the members last first: the Object016d4b78 at +0x238 (its destructor in
 * line) and the references at +0x230, +0x1f8, +0x1f0, +0x1d8, +0x1d0 and +0x8.
 * The classes are not traced. */
class Target00fe9c50 : public Object016b9108 /* derived name */
{
};

/* deleted through slot 1 of its vtable */
class Part00fe9c50 /* derived name */
{
  public:
    virtual ~Part00fe9c50();
};

struct Block00fe9c50 { /* derived name */
};

class Object016d4de8 /* derived name */
{
  public:
    virtual ~Object016d4de8();

    AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    u8 unknown10[0x1c0];
    AtomicRef0045c470<Target00fe9c50> first;  /* +0x1d0 */
    AtomicRef0045c470<Target00fe9c50> second; /* +0x1d8 */
    u8 unknown1e0[0x8];
    Part00fe9c50 *part1e8;                     /* +0x1e8 */
    AtomicRef0045c470<Object016b9108> held1f0; /* +0x1f0 */
    AtomicRef0045c470<Object016b9108> held1f8; /* +0x1f8 */
    u8 unknown200[0x20];
    Block00fe9c50 *block220;                   /* +0x220 */
    Part00fe9c50 *part228;                     /* +0x228 */
    AtomicRef0045c470<Object016b9108> held230; /* +0x230 */
    Object016d4b78 unknown238;                 /* +0x238 */
};

void FUN_00fe9c50(Object016d4de8 *self); /* derived name */

/* derived names: what FUN_01256320 is given: the class whose vtable is at
 * 0x16d74e8 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_0124f080 and its destructor 0x1481660, leaf_01481650.cpp), the same
 * shape as Object016d4de8 above: the holder at +0x2c8 of the class whose
 * destructor is 0x124eb70 deletes it through slot 1 after the call, and its
 * destructor is Object016d4de8's with FUN_01256320 for FUN_00fe9c50. The
 * classes are not traced. */
class Target01256320 : public Object016b9108 /* derived name */
{
};

/* deleted through slot 1 of its vtable */
class Part01256320 /* derived name */
{
  public:
    virtual ~Part01256320();
};

struct Block01256320 { /* derived name */
};

class Object016d74e8 /* derived name */
{
  public:
    virtual ~Object016d74e8();

    AtomicRef0045c470<Object016b9108> held8; /* +0x8 */
    u8 unknown10[0x1c0];
    AtomicRef0045c470<Target01256320> first;  /* +0x1d0 */
    AtomicRef0045c470<Target01256320> second; /* +0x1d8 */
    u8 unknown1e0[0x8];
    Part01256320 *part1e8;                     /* +0x1e8 */
    AtomicRef0045c470<Object016b9108> held1f0; /* +0x1f0 */
    AtomicRef0045c470<Object016b9108> held1f8; /* +0x1f8 */
    u8 unknown200[0x20];
    Block01256320 *block220;                   /* +0x220 */
    Part01256320 *part228;                     /* +0x228 */
    AtomicRef0045c470<Object016b9108> held230; /* +0x230 */
    Object016d4b78 unknown238;                 /* +0x238 */
};

void FUN_01256320(Object016d74e8 *self); /* derived name */

#endif
