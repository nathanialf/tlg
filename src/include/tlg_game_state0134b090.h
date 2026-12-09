/* src/include/tlg_game_state0134b090.h: a state built by its constructor
 * FUN_0134b090 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_STATE0134B090_H
#define TLG_GAME_STATE0134B090_H

#include <stddef.h>

#include "tlg_game_part0134af20.h"

/* derived names: a state built by its five callers (0x41b241, 0x5028a3 and
 * on) and by Object016cb318's constructor at its +0x10 (0x61569e): an int
 * at +0x0, a pointer at +0x8 and the part at +0x10
 * (tlg_game_part0134af20.h). 0x90 bytes. Not traced further. */
class State0134b090 /* derived name */
{
  public:
    State0134b090(); /* FUN_0134b090 */

    const Part0134af20 &part() const /* derived name */
    {
        return part10;
    }

    int unknown0;        /* +0x0: 2 for FUN_00502860's query */
    void *unknown8;      /* +0x8: a pointer FUN_00502860 is handed by reference */
    Part0134af20 part10; /* +0x10 */
};

static_assert(sizeof(State0134b090) == 0x90, "State0134b090");

#endif
