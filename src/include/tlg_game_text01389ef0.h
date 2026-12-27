/* src/include/tlg_game_text01389ef0.h: a text of up to 31 characters
 * formatted in place (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_TEXT01389EF0_H
#define TLG_GAME_TEXT01389EF0_H

/* derived names: a text of at most 31 characters in a 32-byte buffer
 * and its length at +0x20: formats into it (vsnprintf), its last byte
 * cleared first, the length the one vsnprintf returns, 31 when it
 * fails */
struct Text01389ef0 {                     /* derived name */
    void format(const char *format, ...); /* derived name */

    char text[0x20];
    int length; /* +0x20 */
};

#endif
