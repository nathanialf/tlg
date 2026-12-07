/* src/include/tlg_game_text01342f30.h: a text of up to 511 characters
 * formatted in place (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_TEXT01342F30_H
#define TLG_GAME_TEXT01342F30_H

#include "tlg_libc.h"

/* derived names: a text of at most 511 characters in a 512-byte buffer
 * and its length at +0x200: formats into it (vsnprintf), its last byte
 * cleared first, the length the one vsnprintf returns, 511 when it
 * fails (leaf_01342f30.cpp) */
struct Text01342f30 {                     /* derived name */
    void format(const char *format, ...); /* derived name */

    char text[0x200];
    int length; /* +0x200 */
};

#endif
