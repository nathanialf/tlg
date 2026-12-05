/* src/include/tlg_game_object016b1c50.h: the class whose vtable is at
 * 0x16b1c50, the treasure system's object (its constructor registers the
 * "Treasure_" script functions; game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016B1C50_H
#define TLG_GAME_OBJECT016B1C50_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0138bfe0.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b1c50
 * (config/vtables.derived.base.txt, stored by FUN_00a27090 FUN_00a27cd0),
 * derived from Object016b9108: its destructor FUN_00a27cd0 ends with that
 * class's (the vtable 0x16b9108 stored, the Names at +0x10 and +0xc
 * released). Its constructor FUN_00a27090 (leaf_00a27090.cpp) clears the
 * reference, the two arrays (each with its lock made free after the owner's
 * index, the locked array's form) and the three Names in member order, then
 * the int at +0x30 in its body. The rest is traced only where the destructor
 * releases it: the array of 0x58-byte elements at +0x38, the array of Names
 * at +0x50. */
class Object016b1c50 : public Object016b9108 /* derived name */
{
  public:
    Object016b1c50(const Name &name);
    virtual ~Object016b1c50();

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28: a counted reference */
    int unknown30;                            /* +0x30: zero from the constructor's body */
    u8 unknown34[0x4];
    Array01343a80<Object0138bfe0> array38; /* +0x38 */
    Array01343a80<Name> names50;           /* +0x50 */
    Name name68;                           /* +0x68 */
    Name name6c;                           /* +0x6c */
    Name name70;                           /* +0x70 */
};

#endif
