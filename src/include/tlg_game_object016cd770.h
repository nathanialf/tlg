/* src/include/tlg_game_object016cd770.h: the class whose vtable is at
 * 0x16cd770 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016CD770_H
#define TLG_GAME_OBJECT016CD770_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aed28.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16cd770 (config/vtables.derived.base.txt, stored by its constructor
 * FUN_009b4800): it stores the vtable, releases its Name at +0x580, then
 * tail-calls its base's destructor (0x83df00). FUN_01383f40, slot 1, is the
 * deleting one. The destructor is the class's key function, so leaf_01383ee0.cpp
 * emits the vtable. The other members are not traced.
 * Registered as "PaParamVolume" (regs.txt: 0x590 bytes, parent "Volume",
 * FUN_009c42e0 0x9dc3c9); its creator FUN_009b4800 inlines the constructor
 * after the base's 0x83dcb0. */
class Object016cd770 : public Object016aed28 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then the empty
     * Name at +0x580 */
    Object016cd770(const Name &name) : Object016aed28(name) {}

    virtual ~Object016cd770();

  private:
    Name type; /* +0x580: "type" */
};

extern Type00503fb0 *D_58223b8; /* derived name: the type of Object016cd770 */

#endif
