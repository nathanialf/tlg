/* src/include/tlg_game_text01342f30.h: a text of up to 511 characters
 * formatted in place (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_TEXT01342F30_H
#define TLG_GAME_TEXT01342F30_H

#include <stdarg.h>

#include "tlg_libc.h"

/* derived names: a text of at most 511 characters in a 512-byte buffer
 * and its length at +0x200: formats into it (vsnprintf), its last byte
 * cleared first, the length the one vsnprintf returns, 511 when it
 * fails (leaf_01342f30.cpp) */
struct Text01342f30 {                     /* derived name */
    void format(const char *format, ...); /* derived name */

    /* derived name: the arguments formatted after the text while it has
     * room, at most 0x1ff characters in all: the length grows by what
     * vsnprintf gives, or becomes 0x1ff when it fails (FUN_013cba10). In the
     * class: the base's body holds its one caller's format as a constant
     * (`lea rdx` at 0x13cbaa1, the register not saved) and that caller hands
     * none (0xe6f904, 0xe6fb1f), which the link does to a local function
     * only; a function of variable arguments is never taken in line */
    void append(const char *format, ...)
    {
        if (unsigned(length) >= 0x1ff)
            return;
        va_list arguments;
        va_start(arguments, format);
        const unsigned used = length;
        const int added = vsnprintf(text + used, 0x1ff - used, format, arguments);
        int total = 0x1ff;
        if (added >= 0)
            total = length + added;
        length = total;
        va_end(arguments);
    }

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
