/* src/include/tlg_game_emitter.h: the node class whose type registers as
 * "Emitter" (game region; docs/TARGETS.md). The class and field names in
 * quotes are the registration's strings; every other name here is derived. */
#ifndef TLG_GAME_EMITTER_H
#define TLG_GAME_EMITTER_H

#include <stddef.h>

#include "tlg_game_object016b85e0.h"

/* the class of the type D_5a8d1e8 points to: FUN_00e82e80 registers it
 * (FUN_00cbb0e0 at 0xe86bbc: the name "Emitter", the parent "Entity", the
 * size 0x330) with the field records "command" at +0x328 and
 * "runtimeFlags" at +0x32c after its particle settings from +0x248, which
 * are not read here */
struct Emitter : Object016b85e0 {
    u8 unknown238[0xf0];
    int command;           /* +0x328: "command" */
    unsigned runtimeFlags; /* +0x32c: "runtimeFlags" */
};

static_assert(offsetof(Emitter, command) == 0x328 && sizeof(Emitter) == 0x330, "Emitter");

extern Type00503fb0 *D_5a8d1e8; /* the type registered as "Emitter" */

#endif
