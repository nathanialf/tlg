/* src/include/tlg_game_object016b4dc0.h: the class whose vtable is at 0x016b4dc0, derived
 * from Object016ae7e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4DC0_H
#define TLG_GAME_OBJECT016B4DC0_H

#include "tlg_game_object016ae7e0.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x818d10, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16b4dc0 (stored by
 * FUN_00b1b370), slot 1 (0xb1b580) the deleting destructor calling 0x818d10
 * before operator delete. The class form: Object016b4dc0 derives from
 * Object016ae7e0, whose destructor is the one at 0x818d10 (its row named for
 * it, D15), and its own destructor is defined empty out of line. */
class Object016b4dc0 : public Object016ae7e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b1b370 (BarrelNameGOExt, regs FUN_008c25c0 0x8d1895: 0xa0
     * bytes, no field of its own): the base built from the name, then the
     * vptr */
    Object016b4dc0(const Name &name) : Object016ae7e0(name) {}

    virtual ~Object016b4dc0();
};

#endif
