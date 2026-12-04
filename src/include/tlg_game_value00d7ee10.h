/* src/include/tlg_game_value00d7ee10.h: the object slots 8 and 13 of the
 * vtable at 0x16baba8 make (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_VALUE00D7EE10_H
#define TLG_GAME_VALUE00D7EE10_H

#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object slots 8 and 13 make (`mov rsi,
 * [0x598a048]`) */
extern Type00503fb0 *D_598a048;

/* derived name: the made object's class, one over the reference's (the new
 * pointer compared first after the exchange), with the making as its own
 * inline function: the name's temporary ends inside it, so its release is
 * gone once the call is known not to change it (as Value00d48670's,
 * tlg_game_object016ba510.h); not traced otherwise */
struct Value00d7ee10 : Object016b9108 {
    static Value00d7ee10 *make()
    {
        return static_cast<Value00d7ee10 *>(FUN_00cbc5a0(D_5945a38, D_598a048, Name(), 0));
    }
};

#endif
