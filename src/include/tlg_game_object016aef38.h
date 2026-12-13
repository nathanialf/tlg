/* src/include/tlg_game_object016aef38.h: the class whose vtable is at 0x016aef38, derived
 * from Object016ae7e0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEF38_H
#define TLG_GAME_OBJECT016AEF38_H

#include "tlg_game_object016ae7e0.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x818d10, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16aef38 (stored by
 * FUN_00845fb0), slot 1 (0x846b10) the deleting destructor calling 0x818d10
 * before operator delete. The class form: Object016aef38 derives from
 * Object016ae7e0, whose destructor is the one at 0x818d10 (its row named for
 * it, D15), and its own destructor is defined empty out of line. */
class Object016aef38 : public Object016ae7e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00845fb0 (WatchGameObjectExt, regs FUN_001bd010 0x1c2172: 0xa0
     * bytes, no field of its own): the base built from the name, then the
     * vptr */
    Object016aef38(const Name &name) : Object016ae7e0(name) {}

    virtual ~Object016aef38();
};

#endif
