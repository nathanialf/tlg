/* src/include/tlg_game_object016d3dd0.h: the class whose vtable is at
 * 0x16d3dd0, a member of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016D3DD0_H
#define TLG_GAME_OBJECT016D3DD0_H

#include "tlg_game_array01343a80.h"
#include "tlg_types.h"

class Object016d3df0; /* derived name: func_00f84b30.cpp */

/* derived names: the class whose vtable is at 0x16d3dd0
 * (config/vtables.derived.base.txt; made in line by FUN_00f71bc0, twice, at
 * +0x80 and +0xa0 of an Object016bfc70: the vptr, then the array empty with
 * its owner's index and its lock, 0xf74f0d to 0xf74f90), 0x20 bytes: a list
 * that owns its entries (FUN_013d93b0 makes one and appends it). Its complete
 * destructor 0x13d8b70 (leaf_013d8b70.cpp, the key function's file) runs
 * FUN_013d8be0, then the array's own destructor. FUN_013d9060, slot 1, is the
 * deleting one. */
class Object016d3dd0 /* derived name */
{
  public:
    virtual ~Object016d3dd0();
    /* every entry deleted and its slot cleared, the array given back through
     * the owner its block's header names (func_00f84b30.cpp) */
    void FUN_013d8be0();            /* derived name */
    Object016d3df0 *FUN_013d93b0(); /* derived name */

  private:
    Array01343a80<Object016d3df0 *> entries; /* +0x8 */
};

#endif
