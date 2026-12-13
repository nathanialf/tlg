/* src/include/tlg_game_object016b6ac8.h: the class whose vtable is at
 * 0x16b6ac8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6AC8_H
#define TLG_GAME_OBJECT016B6AC8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object01343880.h"

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b6ac8 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class of the references in the array at +0xd8 of
 * the class below (their array's destructor inlined there, not 0x134f620);
 * nothing of it is traced but its base */
class Item016b6ac8 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b6ac8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b56280,
 * which allocates 0x150 bytes and builds it in place, and by its destructor
 * FUN_00b5b3f0), derived from Object01343880 (the creator clears +0x28 and
 * +0x30 after the root's constructor; slots 5 and 6 are that class's, 0x58a0
 * and 0x1343880), and the link Base016d2068 at +0x38, as Object016ba7f8
 * (the creator clears +0x38 to +0x48 before the vptr store, 0xb563b5;
 * FUN_00a50a90 puts the object in its list through it). Slots 7 to 10 are its own (FUN_00b5bc40, FUN_00b5bc80,
 * FUN_00b5db20, FUN_00b5db10; the matched ones written as free functions on
 * views of their own) and are not declared here. The fields are typed from
 * the destructor. */
class Object016b6ac8 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    virtual ~Object016b6ac8(); /* FUN_00b5b3f0 */

    /* the node's "_snd_buss" records replaced by a new one */
    void FUN_00b5bc90();

  private:
    PoolRef01343090<Pool016b6ac8> pool48; /* +0x48 */
    u8 unknown50[0xc];
    Name name5c; /* +0x5c */
    Name name60; /* +0x60 */
    u8 unknown64[0xc];
    Name name70; /* +0x70 */
    u8 unknown74[0x4];
    Name name78; /* +0x78 */
    Name name7c; /* +0x7c */
    Name name80; /* +0x80 */
    u8 unknown84[0x3c];
    /* +0xc0: a component the destructor takes out of the node that holds
     * it (at its +0x28) when bit 0 of the node's +0x24 is set */
    AtomicRef0045c470<Object01343880> childc0;
    Name namec8; /* +0xc8 */
    u8 unknowncc[0x4];
    Ref00503fb0<Object016b9108> heldd0;              /* +0xd0 */
    Array01343a80<Ref00503fb0<Item016b6ac8>> refsd8; /* +0xd8 */
    u8 unknownf0[0x4];
    Name namef4; /* +0xf4 */
    Name namef8; /* +0xf8 */
    Name namefc; /* +0xfc */
    u8 unknown100[0x20];
    Name name120; /* +0x120 */
    Name name124; /* +0x124 */
    u8 unknown128[0x28];
};

#endif
