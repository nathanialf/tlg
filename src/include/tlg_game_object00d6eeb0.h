/* src/include/tlg_game_object00d6eeb0.h: the class whose vtable is at
 * 0x16baac8, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00D6EEB0_H
#define TLG_GAME_OBJECT00D6EEB0_H

#include "tlg_game_object00d30550.h"

/* derived names: the class whose vtable is at 0x16baac8
 * (config/vtables.derived.base.txt; stored also by FUN_00d6de50, FUN_00e980d0
 * and FUN_00e98140). Its destructor (leaf_00d6eeb0.cpp, the key function)
 * passes the object to FUN_00d6e9b0 and runs its base's; the destructors of
 * the classes over it hold it in line. The other slots and the fields are
 * not traced. */
class Object00d6eeb0 : public Object016ba268 /* derived name */
{
  public:
    virtual ~Object00d6eeb0();
};

#endif
