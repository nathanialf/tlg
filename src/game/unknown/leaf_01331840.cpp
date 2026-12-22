/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_string01331840.h"
#include "tlg_libc.h"
#include <stdarg.h>

/* derived name: the text (tlg_game_string01331840.h; FUN_01331840) formatted
 * from the arguments, its last byte cleared first, at most 0xfff characters, the
 * length the one vsnprintf gives or 0xfff when it fails */
String01331840::String01331840(const char *format, ...)
{
    text[sizeof text - 1] = '\0';
    va_list args;
    va_start(args, format);
    int written = vsnprintf(text, sizeof text - 1, format, args);
    va_end(args);
    length = written < 0 ? sizeof text - 1 : written;
}
