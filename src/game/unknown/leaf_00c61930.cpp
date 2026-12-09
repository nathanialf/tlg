/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_words00c90d90.h"
#include "tlg_libc.h"
#include "tlg_lua_bindings.h"

/* derived names: a colour read from a line of words (FUN_013a6f60, the
 * reader of a type's fields, passes its text and the field): red, green,
 * blue and alpha as decimal numbers and the intensity, as many of them as
 * there are words; nothing without a text */
void FUN_00c61930(const char *text, Color00c8abb0 *colour) /* derived name */
{
    Words00c90d90 words;
    if (!text)
        return;
    words.split(text);
    if (words.count < 1)
        return;
    colour->r = _Stoul(words.items[0], 0, 10);
    if (words.count < 2)
        return;
    colour->g = _Stoul(words.items[1], 0, 10);
    if (words.count < 3)
        return;
    colour->b = _Stoul(words.items[2], 0, 10);
    if (words.count < 4)
        return;
    colour->a = _Stoul(words.items[3], 0, 10);
    if (words.count < 5)
        return;
    colour->intensity = strtod(words.items[4], 0);
}
