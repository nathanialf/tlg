/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_words00c90d90.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"

extern "C" long strtol(const char *s, char **endptr, int base);

/* derived names: a colour read from a line of words (FUN_013a6f60, the
 * reader of a type's fields, passes its text and the field): red, green,
 * blue and alpha as decimal numbers and the intensity, as many of them as
 * there are words; nothing without a text */
// NONMATCHING: 435 bytes for 447, FUN_00c90d90's residual (the same split
// of the line): the word's scan tests its end and its space as one (`or cl,
// 0x20`, SimplifyCFG's fold of two branches to one block; a two-case switch
// folds the same) where the base keeps two exits, the character known after
// each (`xor eax, eax` / `mov al, 0x20` before the count's test). The rest,
// the strtol calls and the intensity, as the base. Round 1494C
void FUN_00c61930(const char *text, Color00c8abb0 *colour) /* derived name */
{
    Words00c90d90 words;
    if (!text)
        return;
    strcpy(words.line, text);
    char *p = words.line;
    char c = *p;
    while (c) {
        if (c == ' ') {
            *p = '\0';
            c = *++p;
            continue;
        }
        words.items[words.count++] = p;
        while ((c = *p) != '\0') {
            if (c == ' ')
                break;
            ++p;
        }
        if (words.count == 32)
            break;
    }
    *p = '\0';
    if (words.count < 1)
        return;
    colour->r = strtol(words.items[0], 0, 10);
    if (words.count < 2)
        return;
    colour->g = strtol(words.items[1], 0, 10);
    if (words.count < 3)
        return;
    colour->b = strtol(words.items[2], 0, 10);
    if (words.count < 4)
        return;
    colour->a = strtol(words.items[3], 0, 10);
    if (words.count < 5)
        return;
    colour->intensity = strtod(words.items[4], 0);
}
