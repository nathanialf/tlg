/* src/include/tlg_game_object016aa3c8.h: the class whose vtable is at
 * 0x16aa3c8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA3C8_H
#define TLG_GAME_OBJECT016AA3C8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"

/* derived names: the class whose vtable is at 0x16aa3c8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004bf730 and its
 * destructor FUN_004bfb50), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced) and names. The destructor is the class's key function
 * (leaf_004bfb50.cpp), so that unit emits the vtable and the destructors. */
class Object016aa3c8 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa3c8(const Name &name); /* FUN_004bf730, not written */
    virtual ~Object016aa3c8();
    /* slot 8 (its pointer at 0x16aa418): FUN_004c0560 (leaf_004c0560.cpp) */
    virtual void slot8(); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held1a0;     /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Name> names1f0;            /* +0x1f0 */
    Array01343a80<Entry016aaa40> entries208; /* +0x208 */
    Name name220;                            /* +0x220 */
    Name name224;                            /* +0x224 */
    u8 unknown228[0xb8];
    Name name2e0; /* +0x2e0 */
    Name name2e4; /* +0x2e4 */
    u8 unknown2e8[0x10];
    Array01343a80<u32> values2f8; /* +0x2f8 */
    u8 unknown310[0x144];
    Name name454; /* +0x454 */
    Name name458; /* +0x458 */
};

#endif
