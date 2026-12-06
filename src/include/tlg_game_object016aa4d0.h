/* src/include/tlg_game_object016aa4d0.h: the class whose vtable is at
 * 0x16aa4d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA4D0_H
#define TLG_GAME_OBJECT016AA4D0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"

/* derived names: the class whose vtable is at 0x16aa4d0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004d00b0 and its
 * destructor FUN_004d05c0), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced) and names. The destructor is the class's key function
 * (leaf_004d05c0.cpp), so that unit emits the vtable and the destructors. */
class Object016aa4d0 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa4d0(const Name &name); /* FUN_004d00b0, not written */
    virtual ~Object016aa4d0();

    /* slot 8, FUN_004d1480 (leaf_004d1480.cpp): the two nodes let go and
     * emptied, the object taken out of the game's list, then the base's
     * slot 8 */
    virtual void slot8(); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held1a0;     /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Entry016aaa40> entries1f0; /* +0x1f0 */
    Name name208;                            /* +0x208 */
    Name name20c;                            /* +0x20c */
    u8 unknown210[0x50];
    /* +0x260: emptied by the destructor's body, after FUN_00502f90 */
    AtomicRef0045c470<Object016b9108> held260;
    u8 unknown268[0xd0];
    Name name338; /* +0x338 */
    u8 unknown33c[0x4];
    Ref00503fb0<Object016b9108> held340; /* +0x340 */
    u8 unknown348[0x30];
    Array01343a80<u32> values378; /* +0x378 */
    u8 unknown390[0x20];
    Array01343a80<u32> values3b0; /* +0x3b0 */
    u8 unknown3c8[0xb0];
    /* +0x478, +0x480: two scene nodes, each handed to FUN_00c57220 and
     * emptied by compare-and-swap in slot 8 */
    Ref00503fb0<Object016b85e0> held478; /* +0x478 */
    Ref00503fb0<Object016b85e0> held480; /* +0x480 */
    u8 unknown488[0x38];
    Ref00503fb0<Object016b9108> held4c0; /* +0x4c0 */
};

#endif
