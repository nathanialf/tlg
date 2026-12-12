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

    /* derived name: the arguments formatted after the text
     * (leaf_013cba10.cpp) */
    void append(const char *format, ...);

    /* derived name: whether the text's last occurrence of `suffix` is its
     * end (FUN_00e6f430: strstr from one past each occurrence until none
     * is left, 0xe6f840, then the last one's strlen against the suffix's,
     * `cmp rcx, 4`) */
    bool endsWith(const char *suffix) const
    {
        const char *from = text;
        const char *last = 0;
        while (const char *found = strstr(from, suffix)) {
            last = found;
            from = found + 1;
        }
        return last && strlen(last) == strlen(suffix);
    }

    /* derived name: the index of the last `character`, -1 without one
     * (FUN_00e6f430: strrchr, `cmp rax, 1; sbb eax, eax; or eax, ecx` at
     * 0xe6f8cf) */
    int findLast(char character) const
    {
        const char *found = strrchr(text, character);
        return found ? int(found - text) : -1;
    }

    /* derived name: the last `count` characters dropped, all of them when
     * the text has no more (FUN_00e6f430: `cmp ecx, edx; cmovbe eax, ecx`
     * at 0xe6f8ea, the terminator stored through the new length widened
     * unsigned) */
    void removeLast(unsigned count)
    {
        const unsigned kept = count < unsigned(length) ? length - count : 0;
        length = kept;
        text[kept] = 0;
    }

    char text[0x200];
    int length; /* +0x200 */
};

#endif
