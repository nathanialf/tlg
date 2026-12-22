/* src/include/tlg_game_object016d27b8.h: the class whose vtable is at
 * 0x16d27b8, registered "SwingCommonParam" (game region; docs/TARGETS.md).
 * Names are derived but where the registration gives them. */
#ifndef TLG_GAME_OBJECT016D27B8_H
#define TLG_GAME_OBJECT016D27B8_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01388080.h"

class Object016d27b8;

/* derived name: hands a new SwingCommonParam to the game's world
 * (FUN_00d881a0 at 0xd882d0); not traced */
void FUN_013bbee0(World05938c40 *world, Object016d27b8 *param);

/* derived names: the class whose vtable is at 0x16d27b8
 * (config/vtables.derived.base.txt, stored by FUN_00d881a0): its slots 2 to
 * 4 are the base's. Registered as "SwingCommonParam" (regs.txt: type record
 * 0x598a628, 0x28 bytes, the field "flags" at +0x24). Its constructor is
 * inlined in its creator FUN_00d881a0 after the root's (0xcb6310): the
 * vptr, flags 0, then the object handed to the world (0xd882be..0xd882d0). */
class Object016d27b8 : public Object016b9108 /* derived name */
{
  public:
    Object016d27b8(const Name &name) : Object016b9108(name), flags(0)
    {
        FUN_013bbee0(D_5938c40->world.get(), this);
    }

    virtual ~Object016d27b8() {}

  private:
    unsigned flags; /* +0x24: "flags" */
};

#endif
