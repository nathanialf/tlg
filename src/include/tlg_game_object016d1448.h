/* src/include/tlg_game_object016d1448.h: the class whose vtable is at 0x16d1448 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D1448_H
#define TLG_GAME_OBJECT016D1448_H

#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16d1448
 * (config/vtables.derived.base.txt, stored by FUN_00c5a000), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own
 * fields are not traced. */
class Object016d1448 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c5a000: EntityExt's constructor and the
     * vptr */
    Object016d1448(const Name &name) : Object01343880(name) {}

    virtual ~Object016d1448() {}
};

#endif
