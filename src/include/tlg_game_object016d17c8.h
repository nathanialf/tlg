/* src/include/tlg_game_object016d17c8.h: the class whose vtable is at
 * 0x16d17c8, the registered ObjectArray (game region; docs/TARGETS.md).
 * The registered names are facts; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016D17C8_H
#define TLG_GAME_OBJECT016D17C8_H

#include "tlg_game_object016cb168.h"

/* derived names: the class whose vtable is at 0x16d17c8
 * (config/vtables.derived.base.txt, stored only by its creator
 * FUN_00cb7520), ObjectArray by its registration (0x59459e8: 0x40 bytes,
 * parent ObjectArrayBase, FUN_00e10cd0 0xe15568): Object016cb168's
 * registered objects at +0x28, no fields of its own. */
class Object016d17c8 : public Object016cb168 /* derived name */
{
  public:
    /* inlined in the creator: the base's array, then this vptr (0xcb767b) */
    Object016d17c8(const Name &name) : Object016cb168(name) {}

    virtual ~Object016d17c8();
};

extern Type00503fb0 *D_59459e8;

#endif
