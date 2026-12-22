/* src/include/tlg_game_objectlist_add.h: the body of the object lists' add()
 * by reference (tlg_game_objectlist.h), for the units that hold its
 * instances (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECTLIST_ADD_H
#define TLG_GAME_OBJECTLIST_ADD_H

#include "tlg_game_objectlist.h"

/* the list's own reference first, then the object put in under the lock
 * (0xca3ed7 to 0xca3ff3, 0xe979ec to 0xe97b1d); the reference read once:
 * FUN_013b0db0, an instance, is handed the pointer (0xce271a) */
template <class T> void ObjectList00ce2900<T>::add(const AtomicRef0045c470<T> &reference)
{
    T *object = reference.get();
    addReference(object);
    add(object);
}

#endif
