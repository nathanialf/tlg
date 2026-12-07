/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: a character between the tokens of a setting's text: a
 * space, a tab, a line's end, a comma or a semicolon */
static inline bool isSeparator(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == ',' || c == ';';
}

/* derived names: the next token of a setting's text (called by
 * FUN_00ed43a0): the separators skipped, then a quoted string (either
 * quote, the quotes dropped), an `=`, a number (a sign, digits, a point
 * and digits) or a word up to a separator or an `=`, copied into the token
 * as far as it has room, the token's last character a terminator; the
 * separators after it skipped. The token's length plus one is handed back
 * through `length`, the text after it returned */
// NONMATCHING: 657 bytes for 725 single-unit (round 1332E, 4 compiles): the separators' bit test, the
// dispatch's order ('"', '\'', '=' tested in that order: the if chain written the other way round; a
// switch tests them from '='), the quoted copies, the number's digits, point and digits and the word are
// the base's. Residual: the base tests the sign again on the digit path (`cmp '-'; cmp '+'` after the
// digit test, dead there) and the nul again on the other (r14 its word count), where this build folds both
// and keeps one more register (rbp pushed). Next: the number's sign read by its own test of the text
// inside the number reader, the digit test and the sign test as two arms
const char *FUN_00ed47f0(const char *text, char *token, size_t size, size_t *length)
{
    size_t n = 0;
    while (*text && isSeparator(*text))
        ++text;
    const unsigned char c = *text;
    if (c == '=') {
        if (n + 1 < size)
            token[n] = c;
        ++n;
        ++text;
    } else if (c == '\'') {
        ++text;
        while (*text && *text != '\'') {
            if (n + 1 < size)
                token[n] = *text;
            ++n;
            ++text;
        }
        if (*text == '\'')
            ++text;
    } else if (c == '"') {
        ++text;
        while (*text && *text != '"') {
            if (n + 1 < size)
                token[n] = *text;
            ++n;
            ++text;
        }
        if (*text == '"')
            ++text;
    } else if ((c >= '0' && c <= '9') || c == '-' || c == '+') {
        if (c == '-' || c == '+') {
            if (n + 1 < size)
                token[n] = c;
            ++n;
            ++text;
        }
        while (*text >= '0' && *text <= '9') {
            if (n + 1 < size)
                token[n] = *text;
            ++n;
            ++text;
        }
        if (*text == '.') {
            if (n + 1 < size)
                token[n] = '.';
            ++n;
            ++text;
        }
        while (*text >= '0' && *text <= '9') {
            if (n + 1 < size)
                token[n] = *text;
            ++n;
            ++text;
        }
    } else if (c) {
        while (*text && !isSeparator(*text) && *text != '=') {
            if (n + 1 < size)
                token[n] = *text;
            ++n;
            ++text;
        }
    }
    while (*text && isSeparator(*text))
        ++text;
    if (token && size)
        token[size - 1] = 0;
    if (length)
        *length = n + 1;
    return text;
}
