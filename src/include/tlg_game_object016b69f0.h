/* src/include/tlg_game_object016b69f0.h: the class whose vtable is at 0x016b69f0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B69F0_H
#define TLG_GAME_OBJECT016B69F0_H

#include "tlg_game_object016b9108.h"

/* derived names: a class derived from the root with no members of its own
 * and no slots of its own (its vtable, constructed by FUN_00b550b0, holds
 * the root's slots 2 to 4): its destructor, the class's key function, is
 * empty, so the root's destructor is all of it (the root's vptr store,
 * then the two names), and the deleting one (0xb552a0, slot 1) inlines it.
 * This file emits the vtable. */
class Object016b69f0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b550b0: the vptr alone (SoundTag_Param, 0x28
     * bytes) */
    Object016b69f0(const Name &name) : Object016b9108(name) {}

    virtual ~Object016b69f0();
};

/* derived name: the type of Object016b69f0 (SoundTag_Param) */
extern Type00503fb0 *D_58340a0;

#endif
