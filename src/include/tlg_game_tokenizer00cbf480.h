/* src/include/tlg_game_tokenizer00cbf480.h: a reader of words out of a
 * string (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TOKENIZER00CBF480_H
#define TLG_GAME_TOKENIZER00CBF480_H

#include "tlg_types.h"

/* derived names: the string and its length, the position read up to, the
 * word read last as a C string at +0x19, and the reader's state; 0x448
 * bytes on its users' stacks (FUN_007f2e90 builds one over a name's string).
 * FUN_00cbf480 reads the next word up to the separator it is given (or,
 * given none, any of the separators at +0x419 counted at +0x43c) and returns
 * 1 for a word, 2 for a separator met after an empty word (in the word),
 * 5 for a quoted string and 0 at the end of the string. */
struct Tokenizer00cbf480 { /* derived name */

    /* the state set in its own order (0x7f2edb to 0x7f2f04: +0xc, +0x10,
     * +0x18, +0x14, +0x440, +0x43c) */
    Tokenizer00cbf480(const char *string, unsigned length) : string(string), length(length)
    {
        position = 0;
        wordLength = 0;
        found18 = 0;
        line14 = 1;
        mode = 1;
        pending = 0;
        newLine = 0;
        inComment = 0;
        inQuote = 0;
        inString = 0;
        separatorCount = 0;
    }

    const char *string;      /* +0x0 */
    unsigned length;         /* +0x8 */
    unsigned position;       /* +0xc */
    unsigned wordLength;     /* +0x10 (`mov eax, [rdi+0x10]; cmp rax, 0x3ff`) */
    int line14;              /* +0x14 */
    char found18;            /* +0x18: the separator met */
    char word[0x400];        /* +0x19 */
    char separators[0x23];   /* +0x419 */
    unsigned separatorCount; /* +0x43c (`cmp ecx, eax; jb`) */
    /* +0x440: the reader's state, one byte of bits (FUN_00cbf480 tests the
     * mode `and 3; cmp 1` and the rest one bit each: `test cl, 4/8/0x10/0x20/0x40`) */
    u8 mode : 2;      /* 1: only the separators end a word */
    u8 pending : 1;   /* the next read returns 1 at once */
    u8 newLine : 1;   /* a line feed read: +0x14 counts it at the next character */
    u8 inComment : 1; /* inside a block comment */
    u8 inQuote : 1;   /* inside '' */
    u8 inString : 1;  /* inside "" */
};

int FUN_00cbf480(Tokenizer00cbf480 *tokenizer, char separator); /* derived name */

#endif
