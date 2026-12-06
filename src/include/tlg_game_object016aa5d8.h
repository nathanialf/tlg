/* src/include/tlg_game_object016aa5d8.h: the class whose vtable is at
 * 0x16aa5d8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA5D8_H
#define TLG_GAME_OBJECT016AA5D8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16aa5d8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_004e1910 and its
 * destructor FUN_004e1d20), derived from Object016aaa40. Its fields are traced
 * where the destructor tears them down (the arrays' owner indexes and locks
 * stored by the constructor at +0x10 and +0x14 of each): a counted
 * reference, arrays of names, arrays of values with no destructor (their
 * elements not traced) and names. The destructor is the class's key function
 * (leaf_004e1d20.cpp), so that unit emits the vtable and the destructors. */
class Object016aa5d8 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa5d8(const Name &name); /* FUN_004e1910, not written */
    virtual ~Object016aa5d8();
    /* slot 8 (its pointer at 0x16aa628): FUN_004e2790 (leaf_004e2790.cpp) */
    virtual void slot8(); /* derived name */
    /* slot 29 (0x16aa6d0): func_004e7580.cpp */
    virtual void FUN_004e31c0();
    /* slot 30 (0x16aa6d8): not written */
    virtual void FUN_004e32e0();

  private:
    Ref00503fb0<Object016b9108> held1a0;     /* +0x1a0 */
    Array01343a80<Name> names1a8;            /* +0x1a8 */
    Array01343a80<Name> names1c0;            /* +0x1c0 */
    Array01343a80<Name> names1d8;            /* +0x1d8 */
    Array01343a80<Name> names1f0;            /* +0x1f0 */
    Array01343a80<Entry016aaa40> entries208; /* +0x208 */
    Name name220;                            /* +0x220 */
    Name name224;                            /* +0x224 */
    u8 unknown228[0xd0];
    Array01343a80<u32> values2f8; /* +0x2f8 */
    u8 unknown310[0x58];
    Array01343a80<u32> values368; /* +0x368 */
    u8 unknown380[0x20];
    Vec4 unknown3a0; /* +0x3a0: (0, 0, 0, 1) from FUN_004e31c0 */
    Vec4 unknown3b0; /* +0x3b0: the unit's VECTOR_W from FUN_004e31c0 */
    u8 unknown3c0[0x64];
    Name name424; /* +0x424 */
    Name name428; /* +0x428 */
    Name name42c; /* +0x42c */
};

#endif
