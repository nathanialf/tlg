/* src/game/sndx/sndx_string.cpp: the sound runtime's string compare (game region; docs/TARGETS.md).
 * derived name: the file's name is derived. */
#include "tlg_sndx_argument.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

/* derived name: the runtime's string compare: the difference of the first
 * bytes that differ, as unsigned. It has no address of its own: the link
 * inlines it at every call, as sndx_memory.cpp's compare; out of line at the
 * compile, FUN_00ecd2a0's loop over the eleven effect types is small enough
 * to unroll there (0xecd2a0: eleven copies, each name's first byte an
 * immediate) */
int sndxStrCmp(const char *a, const char *b)
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return static_cast<u8>(*a) - static_cast<u8>(*b);
}

/* derived name: a text put behind the one in the buffer of `size` bytes, cut to
 * fit. The link inlines it, as the compare: FUN_00ec1250 holds it twice
 * (0xec12de, 0xec1358), the "." of the first an immediate with its loop kept
 * (0xec1314 to 0xec1351); FUN_00ef9ba0 holds the same body at 0xefa01e,
 * 0xefa0de, 0xefa18e, 0xefa24e, 0xefa2fe and 0xefa68e */
void appendName(char *to, const char *from, size_t size) /* derived name */
{
    const size_t length = nameLength(to);
    if (length >= size)
        return;
    to += length;
    size_t room = size - length - 1;
    to[room] = 0;
    while (*from && room != 0) {
        *to++ = *from++;
        --room;
    }
    if (room != 0)
        *to = 0;
}

/* derived name: the runtime's tokenizer (leaf_00ec3c00.cpp) */
const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);

/* derived name: the next token of the text, an empty one read as "" (0xec367a, 0xec36c5 and 0xec3824 in
 * FUN_00ec3630) */
const char *nextToken(const char *string, char *token, size_t size, const char *delimiters,
                      const char *whitespace) /* derived name */
{
    const char *rest = FUN_00ed2db0(string, token, size, delimiters, whitespace);
    if (!token[0])
        copyName(token, "", size);
    return rest;
}

/* derived name: the number the text starts with, digits and a fraction, no
 * sign (0xec05e8 to 0xec0678 in FUN_00ec0170, 0xec376d to 0xec37f8 in
 * FUN_00ec3630, 0xf0fd14 to 0xf0fda7 in FUN_00f0fbf0). The fraction is read
 * where the first character that is no digit is met */
static inline f32 sndxParseDigits(const char *text) /* derived name */
{
    f32 value = 0.0f;
    for (;; ++text) {
        if (!(*text >= '0' && *text <= '9')) {
            if (*text == '.') {
                ++text;
                f32 scale = 0.1f;
                for (; *text >= '0' && *text <= '9'; ++text) {
                    value += scale * (*text - '0');
                    scale *= 0.1f;
                }
            }
            return value;
        }
        value = value * 10.0f + (*text - '0');
    }
}

/* derived name: the number the text starts with (blanks skipped, a sign, digits and a fraction) */
f32 sndxParseFloat(const char *text) /* derived name */
{
    while (*text == ' ' || *text == '\t')
        ++text;
    f32 sign = 1.0f;
    if (*text == '-') {
        sign = -1.0f;
        ++text;
    } else if (*text == '+') {
        ++text;
    }
    return sign * sndxParseDigits(text);
}

/* derived name: the number the text starts with (blanks skipped, a sign,
 * digits and a fraction; 0 for an empty text; the sign is not read as
 * sndxParseFloat reads it) */
f32 sndxParseValue(const char *text) /* derived name */
{
    if (!*text)
        return 0.0f;
    char c;
    do
        c = *text++;
    while (c == ' ' || c == '\t');
    f32 sign;
    if (c == '-') {
        sign = -1.0f;
    } else {
        if (c != '+')
            --text;
        sign = 1.0f;
    }
    return sign * sndxParseDigits(text);
}

/* derived name: the number an argument's text starts with: blanks, a sign, digits and a fraction. The
 * link inlines it, as the parses above: FUN_00ee5d20 holds it three times (0xee5d83, 0xee5ef9,
 * 0xee6066) */
f32 parseNumber(const char *text) /* derived name */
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
