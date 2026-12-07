/* src/include/tlg_game_words00c90d90.h: a line of text split at its spaces
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_WORDS00C90D90_H
#define TLG_GAME_WORDS00C90D90_H

/* derived names: a line of text kept and split at its spaces into at most
 * 32 words, the spaces written over with the end of a string; the words and
 * their count cleared when it is made (0x504 bytes; FUN_00c90d90 reads a
 * matrix from one, FUN_00c61930 a colour) */
struct Words00c90d90 { /* derived name */

    Words00c90d90() : items(), count(0) {}

    char line[0x400];
    char *items[32];
    int count;
};

#endif
