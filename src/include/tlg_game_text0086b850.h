/* src/include/tlg_game_text0086b850.h: a text of up to 63 characters
 * formatted in place (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_TEXT0086B850_H
#define TLG_GAME_TEXT0086B850_H

#include "tlg_types.h"

/* derived names: a text of at most 63 characters in a 64-byte buffer and
 * its length at +0x40: formats into it (vsnprintf), the length the one
 * vsnprintf returns, 63 when it fails (leaf_0086b850.cpp); FUN_0085eb50
 * makes one before each of its two loops and formats into it once a turn */
struct Text0086b850 { /* derived name */

    /* empty: the first and last bytes and the length cleared (0x861455 to
     * 0x861460, 0x86437d to 0x864388), Text004a6d50's form */
    Text0086b850() : length(0)
    {
        text[0] = 0;
        text[sizeof text - 1] = 0;
    }

    void format(const char *format, ...); /* derived name */

    char text[0x40];
    int length; /* +0x40 */
};

#endif
