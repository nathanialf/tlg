/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived name: one character of a bounded print at `at`: stored while
 * there is room for it and the terminator, the terminator stored in the
 * last byte when it reaches the end; the next position either way */
static inline unsigned long putChar(char *buffer, unsigned long at, unsigned long size,
                                    char c) /* derived name */
{
    if (at + 1 < size)
        buffer[at] = c;
    else if (size != 0 && at + 1 == size)
        buffer[at] = 0;
    return at + 1;
}

/* derived name: the characters of a string put in turn */
static inline unsigned long putString(char *buffer, unsigned long at, unsigned long size,
                                      const char *string) /* derived name */
{
    for (; *string; ++string)
        at = putChar(buffer, at, size, *string);
    return at;
}

/* derived name: a string put at `at` in a bounded print (FUN_00ed3e50's
 * formatter), "(null)" for none; returns the position after it */
unsigned long FUN_00ed4ad0(char *buffer, unsigned long at, unsigned long size,
                           const char *string) /* derived name */
{
    if (!string)
        return putString(buffer, at, size, "(null)");
    return putString(buffer, at, size, string);
}

/* derived name: a string put at `at` in a bounded print, padded to `width`
 * on the right (flag 1), with zeros on the left (flag 2) or with spaces on
 * the left; "(null)" for none, never padded; returns the position after it */
// NONMATCHING: 91/183, 601 bytes for 575: the length loop. The base guards
// the first character and loops from index 1 (`cmp [r9], 0; je; loop: cmp
// [r9+rbx+1], 0; lea rbx, [rbx+1]`), the pad then `width - length` in each
// arm; the build has one unguarded loop and length - 1, and IndVarSimplify
// folds width - length into the pad loops' counters. The pad loops, written
// `for (unsigned int i = 0; i < pad; ++i)`, are the base's (`inc r13d; jne`).
// A pointer walk (`while (*end) ++end`) is further off (10/187). Lead: the
// length taken by an inline helper shared with another caller.
unsigned long FUN_00ed3e50(char *buffer, unsigned long at, unsigned long size, int flags,
                           unsigned long width, const char *string) /* derived name */
{
    if (!string)
        return putString(buffer, at, size, "(null)");
    unsigned long length = 0;
    while (string[length])
        ++length;
    if (length >= width)
        return FUN_00ed4ad0(buffer, at, size, string);
    unsigned int pad = width - length;
    if (flags & 1) {
        at = FUN_00ed4ad0(buffer, at, size, string);
        for (unsigned int i = 0; i < pad; ++i)
            at = putChar(buffer, at, size, ' ');
        return at;
    }
    if (flags & 2) {
        for (unsigned int i = 0; i < pad; ++i)
            at = putChar(buffer, at, size, '0');
    } else {
        for (unsigned int i = 0; i < pad; ++i)
            at = putChar(buffer, at, size, ' ');
    }
    return FUN_00ed4ad0(buffer, at, size, string);
}

/* derived name: `value` written in hexadecimal at `out` and terminated:
 * signed (flag 8) with '-' or, with flag 4, '+'; upper-case letters with
 * flag 0x10; "0" for zero */
// NONMATCHING: 99/104, 421 bytes for 422: registers in the digit loop only.
// The base defines letter + nibble before '0' + nibble and commutes the cmov
// (`cmp eax, 0xa; cmovae ebx, ecx`), and the pointer's increment is the
// three-address `lea r9, [r9+1]`; the build has `cmp eax, 9; cmova` (written
// `nibble < 10 ? ...` it is `cmovb` with the operands the other way) and
// `inc r9`. Everything else, the sixteen unrolled nibble tests included, is
// the base's.
void FUN_00ed4090(char *out, int flags, long value) /* derived name */
{
    char *p = out;
    if (flags & 8) {
        if (value < 0) {
            *p++ = '-';
            value = -value;
        } else if (flags & 4) {
            *p++ = '+';
        }
    }
    const unsigned long bits = value;
    int digit = 15;
    while (digit >= 0 && ((bits >> (digit * 4)) & 0xf) == 0)
        --digit;
    const char letter = (flags & 0x10) ? 'A' : 'a';
    for (; digit >= 0; --digit) {
        const int nibble = (bits >> (digit * 4)) & 0xf;
        *p++ = nibble >= 10 ? letter + nibble - 10 : '0' + nibble;
    }
    if (p == out)
        *p++ = '0';
    *p = 0;
}
