/* src/include/tlg_game_pair0061a970.h: a word and a float that two files hold
 * as a static of their own (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_PAIR0061A970_H
#define TLG_GAME_PAIR0061A970_H

#include "tlg_types.h"

/* derived name: a word and a float, set by its constructor; the files' statics
 * are built by FUN_0061a970 and FUN_00b44900 (one `movabs; mov qword` store:
 * word 0xffffff00, float 1). What reads them is not traced. */
struct Pair0061a970 { /* derived name */

    Pair0061a970(u32 word_, float value_) : word(word_), value(value_) {}

    u32 word;    /* +0x0 */
    float value; /* +0x4 */
};

#endif
