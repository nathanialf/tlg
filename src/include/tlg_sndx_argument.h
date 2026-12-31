/* src/include/tlg_sndx_argument.h: the arguments of what a text of the sndx runtime evaluates
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md) and how each is read,
 * as a number or as a text: in line in the evaluator's own functions (leaf_00f0f040.cpp) and in the
 * function a track's text calls (FUN_00ee5d20, leaf_00ee21e0.cpp). Every name here is derived. */
#ifndef TLG_SNDX_ARGUMENT_H
#define TLG_SNDX_ARGUMENT_H

#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: one argument of a parsed command, 40 bytes: its kind at
 * +0x4 (2 and 3 are text, read as a number where one is wanted), its value
 * at +0x8 (a number, or a pair of them when the kind is 1) and its text at
 * +0x10 */
struct Pair00f0f040 { /* derived name */
    f32 low;
    f32 high;
};

/* derived name: two 16-bit numbers, passed and stored as one word */
struct Shorts00f0f040 { /* derived name */
    s16 low;
    s16 high;
};

struct Argument00f0f040 { /* derived name */
    u32 unknown0;
    u32 kind; /* +0x4 */

    union {
        f32 number;
        Pair00f0f040 pair;
    }; /* +0x8 */

    const char *text; /* +0x10 */
    char buffer[16];  /* +0x18: its text when it is a number asked for as one */

    bool isText() const
    {
        return kind == 2 || kind == 3;
    }
};

/* derived names: a list of arguments, the last one first */
struct ArgumentList00f0f040 { /* derived name */
    u32 count;
    Argument00f0f040 *arguments; /* +0x8 */
};

/* derived name: whether a character is a decimal digit */
static inline bool isDigit(char c) /* derived name */
{
    return c >= '0' && c <= '9';
}

/* derived name: the number a text starts with: blanks, a sign, digits and a
 * fraction */
static inline f32 parseNumber(const char *text) /* derived name */
{
    f32 sign = 1.0f;
    while (*text == ' ' || *text == '\t')
        ++text;
    if (*text == '+') {
        ++text;
    } else if (*text == '-') {
        sign = -1.0f;
        ++text;
    }
    f32 value = 0.0f;
    for (;;) {
        if (!isDigit(*text)) {
            if (*text == '.') {
                ++text;
                f32 scale = 0.1f;
                while (isDigit(*text)) {
                    value += scale * (*text - '0');
                    scale *= 0.1f;
                    ++text;
                }
            }
            break;
        }
        value = value * 10.0f + (*text - '0');
        ++text;
    }
    return sign * value;
}

/* derived name: an argument as a number, a text read as one */
static inline f32 argumentNumber(const Argument00f0f040 *argument) /* derived name */
{
    return argument->isText() ? parseNumber(argument->text) : argument->number;
}

/* derived names: the argument at `index` from the end as a whole number (leaf_00f0f040.cpp) */
void argumentUnsigned(const ArgumentList00f0f040 *list, u32 index, u32 fallback, u32 *out);
void argumentSigned(const ArgumentList00f0f040 *list, u32 index, s32 fallback, s32 *out);

/* derived name: the runtime's snprintf (leaf_00ed2c10.cpp) */
void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...);

/* derived name: an argument as a text: its own, or its number (or pair of
 * numbers) printed into its buffer */
static inline const char *argumentText(Argument00f0f040 *argument) /* derived name */
{
    switch (argument->kind) {
    case 2:
    case 3:
        return argument->text;
    case 1:
        FUN_00ed2c10(argument->buffer, sizeof(argument->buffer), "%d~%d", (u32)argument->pair.low,
                     (u32)argument->pair.high);
        return argument->buffer;
    default:
        FUN_00ed2c10(argument->buffer, sizeof(argument->buffer), "%d", (u32)argument->number);
        return argument->buffer;
    }
}

#endif
