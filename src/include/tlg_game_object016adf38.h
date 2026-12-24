/* src/include/tlg_game_object016adf38.h: the counted object at +0x20 of the game's
 * record (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ADF38_H
#define TLG_GAME_OBJECT016ADF38_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: the class of the vtable at 0x016adf38
 * (config/vtables.derived.base.txt), 0x40 bytes, made in line by the game's
 * start (FUN_001bd010, from 0x1d7144): two locked arrays, each with its heap's
 * index and its lock set there. The destructor empties both, then their
 * blocks go, the last first; it is the class's key function
 * (leaf_007b1f10.cpp). The elements are not traced: that they need no destructor
 * is what the destructor shows, their type is inferred. */
class Object016adf38 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016adf38() {}

    virtual ~Object016adf38();

  private:
    Array01343a80<void *> unknown10; /* +0x10 */
    Array01343a80<void *> unknown28; /* +0x28 */
};

#endif
