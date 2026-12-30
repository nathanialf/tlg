/* src/include/tlg_sndx_text.h: the sound runtime's copy and compare of short texts (game region; docs/TARGETS.md).
 * The base holds each in line at its users. Every name here is derived. */
#ifndef TLG_SNDX_TEXT_H
#define TLG_SNDX_TEXT_H

#include <stddef.h>

#include "tlg_types.h"

/* derived name: at most `most` characters of a text copied, and a zero behind
 * them when the text is shorter */
static inline void copyCharacters(char *to, const char *from, size_t most) /* derived name */
{
    while (*from && most != 0) {
        *to++ = *from++;
        --most;
    }
    if (most != 0)
        *to = 0;
}

/* derived name: a text copied into `size` bytes, cut to fit, the last byte
 * always cleared. The test of `to` stands in the base where the place may be
 * null (0xed3402 in FUN_00ed3380) */
static inline void copyName(char *to, const char *from, size_t size) /* derived name */
{
    if (to)
        to[size - 1] = 0;
    copyCharacters(to, from, size - 1);
}

/* derived name: whether two strings are the same */
static inline bool sameString(const char *a, const char *b) /* derived name */
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

/* derived name: how many characters a text has (0xec12de and 0xec1358 in
 * FUN_00ec1250, 0xec1836 in FUN_00ec15d0) */
static inline size_t nameLength(const char *text) /* derived name */
{
    size_t length = 0;
    if (*text) {
        do
            ++length;
        while (text[length]);
    }
    return length;
}

/* derived name: a text put behind the one in the buffer of `size` bytes, cut to
 * fit (sndx_string.cpp) */
void appendName(char *to, const char *from, size_t size); /* derived name */

/* derived names: the number a text starts with (sndx_string.cpp); the second
 * answers 0 for an empty text */
f32 sndxParseFloat(const char *text); /* derived name */
f32 sndxParseValue(const char *text); /* derived name */

#endif
