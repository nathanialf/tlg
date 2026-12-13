/* src/include/tlg_game_object00e82570.h: the class whose vtable is at
 * 0x16be050 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00E82570_H
#define TLG_GAME_OBJECT00E82570_H

#include "tlg_game_object016b85e0.h"

void FUN_00e81fb0(Object016b9108 *object); /* derived name (leaf_00e81fb0.cpp) */

/* derived names: the class whose vtable is at 0x16be050
 * (config/vtables.derived.base.txt), stored by its creator FUN_00e828c0
 * (leaf_00e828c0.cpp) and its destructor FUN_00e82570 (leaf_00e82570.cpp):
 * the destructor passes the object to FUN_00e82150 and runs its base's
 * destructor FUN_00c55550 as a tail call; FUN_00e825a0, slot 1, is the
 * deleting one. The destructor is the class's key function, so that file
 * emits the vtable. Its objects take their type's size (the creator). */
class Object00e82570 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name (0xc55320), the
     * vptr, then the object passed to FUN_00e81fb0 (0xe829eb) */
    Object00e82570(const Name &name) : Object016b85e0(name)
    {
        FUN_00e81fb0(this);
    }

    virtual ~Object00e82570();
};

#endif
