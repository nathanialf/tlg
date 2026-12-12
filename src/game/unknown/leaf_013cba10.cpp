/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_text01342f30.h"
#include <stdarg.h>

/* FUN_013cba10. derived name: the arguments formatted after the text while it has room,
 * at most 0x1ff characters in all: the length grows by what vsnprintf gives,
 * or becomes 0x1ff when it fails (FUN_013709f0's body) */
// NONMATCHING: module only: the base has the format as a constant in the body (`lea rdx,
// [rip + ...]`: ".tex") where the build reads the parameter (`mov rdx, rsi`): the link
// propagates the only caller's constant (FUN_00e6f430, leaf_00e6f430.cpp: one call, two loop
// copies); the row comes with that caller in the module (docs/NOTES.md: "format propagated
// from callers by the link"). Round 1666E; a member of Text01342f30 since round 1770D (the
// caller formats the same text through FUN_01342f30): 6/57 in a mini with the caller, the
// parameter's copy first.
void Text01342f30::append(const char *format, ...) /* derived name */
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
