/* src/include/tlg_game_element013abee0.h: the element of the array
 * FUN_013abee0 empties (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_ELEMENT013ABEE0_H
#define TLG_GAME_ELEMENT013ABEE0_H

#include "tlg_game_array.h"

/* derived names: a 32-byte element whose array at +0x8 gives its block back
 * when it goes; the word at +0x0 and the inner elements are not traced */
struct Element013abee0 {         /* derived name */
    u64 unknown0;                /* +0x0 */
    Array05943280<u32> unknown8; /* +0x8 */
};

#endif
