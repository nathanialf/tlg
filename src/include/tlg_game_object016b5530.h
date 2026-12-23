/* src/include/tlg_game_object016b5530.h: the class whose vtable is at 0x16b5530, registered as
 * "CustomWaterModifierGroup" (game region; docs/TARGETS.md). The class name is derived; the
 * type's name is the registration's. */
#ifndef TLG_GAME_OBJECT016B5530_H
#define TLG_GAME_OBJECT016B5530_H

#include "tlg_game_object016cc398.h"

/* derived names: the class whose vtable is at 0x16b5530 (config/vtables.base.txt, stored by its
 * creator FUN_00b22030), over Object016cc398. Its type registers as "CustomWaterModifierGroup"
 * (FUN_00b221a0 at 0xb22462: 0x80 bytes, parent ModifierGroup, the class of Object016cc398, no
 * field registered). It declares no destructor: its own (0xb225a0, 0xb22670, in front of slot 5
 * in its file) are the base's body in line, and the base's vtable holds the same two
 * addresses; slots 5 and 6 are its own */
class Object016b5530 : public Object016cc398 /* derived name */
{
  public:
    /* inlined in the creator: the base's constructor out of line (0xca3bd0), then the vptr
     * (0xb22161); +0x78 is not stored */
    Object016b5530(const Name &name) : Object016cc398(name) {}

    virtual bool slot5(); /* FUN_00b22740 (leaf_00b22740.cpp): true */
    virtual void slot6(); /* FUN_00b22750, not written */

  private:
    u8 unknown78[0x8];
};

#endif
