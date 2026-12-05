/* src/include/tlg_game_holder006dda90.h: an object read only for its array
 * of names at +0xf8 (game region; docs/TARGETS.md). derived names
 * throughout. FUN_006dda90 appends every holder's names to one array (`mov
 * r14d, 0xf8; add rsi, r14` at 0x6ddc0d), FUN_011e3df0 to a local one (`mov
 * r12d, 0xf8; add rsi, r12` at 0x11e3f81); the rest is not traced. */
#ifndef TLG_GAME_HOLDER006DDA90_H
#define TLG_GAME_HOLDER006DDA90_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"

struct Holder006dda90 { /* derived name */
    u8 unknown0[0xf8];
    Array05943280<Name> names; /* +0xf8 */
};

#endif
