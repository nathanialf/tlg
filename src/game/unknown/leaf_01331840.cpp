/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_string01331840.h"
#include "tlg_libc.h"
#include <stdarg.h>

/* derived name: the text (tlg_game_string01331840.h) formatted from the
 * arguments, its last byte cleared first, at most 0xfff characters, the
 * length the one vsnprintf gives or 0xfff when it fails */
void FUN_01331840(String01331840 *string, const char *format, ...)
{
    string->text[sizeof string->text - 1] = '\0';
    va_list args;
    va_start(args, format);
    int written = vsnprintf(string->text, sizeof string->text - 1, format, args);
    va_end(args);
    string->length = written < 0 ? sizeof string->text - 1 : written;
}
