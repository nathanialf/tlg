/* src/include/tlg_game_object016cb240.h: the class whose vtable is at 0x16cb240
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB240_H
#define TLG_GAME_OBJECT016CB240_H

#include "tlg_game_lists0135e0d0.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16cb240
 * (config/vtables.derived.base.txt, stored by FUN_0135de10 and its
 * destructor FUN_0135c520), whose only virtual is the destructor (the
 * vtable holds two slots). Two sets of five lists of owned items at +0x60
 * and +0xd8, cleared by the destructor's body; the fields before them and
 * the class's size are not traced. The destructor is the class's key
 * function (leaf_0135c520.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016cb240 /* derived name */
{
  public:
    virtual ~Object016cb240();

  private:
    u8 unknown8[0x58];
    Lists0135e0d0 lists60; /* +0x60 */
    Lists0135e0d0 listsD8; /* +0xd8 */
};

#endif
