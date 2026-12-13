/* src/include/tlg_game_object016b0658.h: the class whose vtable is at 0x016b0658, derived
 * from Object016ae7e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0658_H
#define TLG_GAME_OBJECT016B0658_H

#include "tlg_game_object016ae7e0.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x818d10, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16b0658 (stored by
 * FUN_008eeb00), slot 1 (0x8eed10) the deleting destructor calling 0x818d10
 * before operator delete. The class form: Object016b0658 derives from
 * Object016ae7e0, whose destructor is the one at 0x818d10 (its row named for
 * it, D15), and its own destructor is defined empty out of line. */
class Object016b0658 : public Object016ae7e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_008eeb00 (TreasureGOExt, regs FUN_008c25c0 0x8d1055: 0xa0
     * bytes, no field of its own): the base built from the name, then the
     * vptr */
    Object016b0658(const Name &name) : Object016ae7e0(name) {}

    virtual ~Object016b0658();
};

#endif
