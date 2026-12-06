/* src/include/tlg_game_object016d05f8.h: the class whose vtable is at
 * 0x16d05f8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D05F8_H
#define TLG_GAME_OBJECT016D05F8_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16d05f8
 * (config/vtables.derived.base.txt, stored by its destructor FUN_013a1e00,
 * leaf_013a1df0.cpp): two slots, the destructors. 0x28 bytes: two Names at
 * +0x8 and +0xc, two counted references at +0x10 and +0x18 that the
 * destructor empties by an atomic exchange, and a block at +0x20 given back
 * with the object. The constructor is inline and clears the 0x20 bytes
 * after the vtable pointer (FUN_00c03260). The base of Object00c03260
 * (leaf_00c03260.cpp). What the fields hold is not traced. */
class Object016d05f8 /* derived name */
{
  public:
    Object016d05f8() : name8(), namec(), held10(), held18(), block20() {}

    virtual ~Object016d05f8();

  private:
    Name name8;                               /* +0x8 */
    Name namec;                               /* +0xc */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    OwnedBlock05943280 block20;               /* +0x20 */
};

#endif
