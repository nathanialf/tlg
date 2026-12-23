/* src/include/tlg_game_text0136fd80.h: a short text formatted in place
 * (leaf_0136fd80.cpp; game region, docs/TARGETS.md). */
#ifndef TLG_GAME_TEXT0136FD80_H
#define TLG_GAME_TEXT0136FD80_H

/* derived names: a text of at most 63 characters in a 64-byte buffer
 * and its length at +0x40: formats into it (vsnprintf), its last byte
 * cleared first, the length the one vsnprintf returns, 63 when it
 * fails */
struct Text0136fd80 {                     /* derived name */
    void format(const char *format, ...); /* derived name */

    char text[0x40];
    int length; /* +0x40 */
};

#endif
