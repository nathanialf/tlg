/* src/include/tlg_game_tokenizer00cbf480.h: a reader of words out of a
 * string (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TOKENIZER00CBF480_H
#define TLG_GAME_TOKENIZER00CBF480_H

#include "tlg_types.h"

/* derived names: the string and its length, the position read up to, the
 * word read last as a C string at +0x19, and the reader's state; 0x448
 * bytes on its users' stacks (FUN_007f2e90 builds one over a name's string).
 * FUN_00cbf480 reads the next word up to the separator it is given and
 * returns 0 when there is none (bit 2 of the flags at +0x440 ends it at
 * once; the bytes at +0x419 counted at +0x43c are tested there). */
struct Tokenizer00cbf480 { /* derived name */

    /* the state set in its own order (0x7f2edb to 0x7f2f04: +0xc, +0x10,
     * +0x18, +0x14, +0x440, +0x43c) */
    Tokenizer00cbf480(const char *string, unsigned length) : string(string), length(length)
    {
        position = 0;
        unknown10 = 0;
        found18 = 0;
        line14 = 1;
        flags440 = 1;
        unknown43c = 0;
    }

    const char *string;  /* +0x0 */
    unsigned length;     /* +0x8 */
    unsigned position;   /* +0xc */
    int unknown10;       /* +0x10 */
    int line14;          /* +0x14 */
    u8 found18;          /* +0x18: the separator met */
    char word[0x400];    /* +0x19 */
    u8 unknown419[0x23]; /* +0x419 */
    int unknown43c;      /* +0x43c */
    u8 flags440;         /* +0x440 */
};

int FUN_00cbf480(Tokenizer00cbf480 *tokenizer, char separator); /* derived name */

#endif
