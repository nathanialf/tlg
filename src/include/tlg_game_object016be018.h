/* src/include/tlg_game_object016be018.h: the class whose vtable is at
 * 0x16be018 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BE018_H
#define TLG_GAME_OBJECT016BE018_H

#include "tlg_game_object016b9108.h"

void FUN_00e81fb0(Object016b9108 *object); /* derived name (leaf_00e81fb0.cpp) */

/* derived names: the class whose vtable is at 0x16be018
 * (config/vtables.derived.base.txt), stored by its creator FUN_00e82750
 * (leaf_00e82750.cpp) and its destructor FUN_00e82450 (leaf_00e82450.cpp): the
 * destructor passes the object to FUN_00e82150 and runs the root class's
 * destructor, inlined (the root's vtable stored, its two names dropped);
 * FUN_00e824e0, slot 1, is the deleting one. The destructor is the class's
 * key function, so that file emits the vtable. Its objects take their
 * type's size (the creator). */
class Object016be018 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the root built from the name (0xcb6310), the
     * vptr, then the object passed to FUN_00e81fb0 */
    Object016be018(const Name &name) : Object016b9108(name)
    {
        FUN_00e81fb0(this);
    }

    virtual ~Object016be018();
};

#endif
