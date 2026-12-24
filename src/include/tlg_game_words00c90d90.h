/* src/include/tlg_game_words00c90d90.h: a line of text split at its spaces
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_WORDS00C90D90_H
#define TLG_GAME_WORDS00C90D90_H

#include "tlg_libc.h"

/* derived name: whether a character parts two words (a space does); its
 * body is char_00c90d90.cpp. A call at the including unit's stage: the 33
 * splits of the base (29 functions, 0x13a2f80 one of them) keep the end's
 * test and the space's test apart in both loops, the character known at
 * each way out of the word's scan (`xor eax, eax` / `mov al, 0x20`,
 * 0x13a2fd0 to 0x13a2fe0) and the end tested at the foot of the run of
 * spaces (`test al, al; jne` at 0x13a2f92); with the test in line at the
 * unit's stage the two become one switch (`or cl, 0x20`, round 1693E). */
bool isSpace00c90d90(char c); /* derived name */

/* derived names: a line of text kept and split at its spaces into at most
 * 32 words, the spaces written over with the end of a string; the words and
 * their count cleared when it is made (0x504 bytes; FUN_00c90d90 reads a
 * matrix from one, FUN_00c61930 a colour) */
struct Words00c90d90 { /* derived name */

    /* derived name: made from a text: its words, none without a text
     * (the words cleared before the text's test at every site, and in
     * FUN_00e6cea0 once on each way to it: 0xe6cf6e and 0xe6d0f8). Its body
     * is words_00c90d90.cpp, a call until the link: in FUN_013b0f00 the way
     * without a text goes past the count's test (`je 0x13b1049` at
     * 0x13b0f6d) and still loads the second word there, which the link's
     * GVN would know to be null had the unit's stage threaded that way. */
    Words00c90d90(const char *text);

    void split(const char *text); /* derived name */

    /* derived name: the count of words as the engine's arrays give
     * theirs, unsigned (`cmp eax, 2; jb` at 0xd4821a) */
    unsigned size() const
    {
        return count;
    }

    /* derived name: a word by an int index (`lea ecx, [rax-1]; movsxd
     * rcx, ecx` at 0xd48196: the unsigned count less one, then widened) */
    char *operator[](int index) const
    {
        return items[index];
    }

    char line[0x400];
    char *items[32];
    int count;
};

#endif
