/* src/include/tlg_game_object016b2298.h: the class whose vtable is at
 * 0x16b2298 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2298_H
#define TLG_GAME_OBJECT016B2298_H

#include "tlg_game_node.h"
#include "tlg_game_object016b6b30.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class whose vtable is at 0x16b2298 (registered
 * "SpellSystemTask"), over Object016c81c0, with the spells' object at +0x98;
 * its constructor is FUN_00a5d530, its destructor (the class's key function)
 * in leaf_00a5e250.cpp, where it is described */
class Object016b2298 : public Object016c81c0 /* derived name */
{
  public:
    Object016b2298(const Name &name); /* FUN_00a5d530, not written */
    virtual ~Object016b2298();

  private:
    Object016b6b30 spells; /* +0x98 */
};

#endif
