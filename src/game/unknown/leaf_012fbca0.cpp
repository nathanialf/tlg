/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gnm.h"
#include "tlg_libc.h"

/* derived name: the graphics library's error report (tlg_game_gnm.h): the
 * message formatted into a 256-byte buffer, its last byte cleared, then
 * printed after the header's file, line and function */
void FUN_012fbca0(const char *file, int line, const char *function, const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    char message[256];
    vsnprintf(message, 0xff, format, arguments);
    va_end(arguments);
    message[255] = 0;
    printf("%s(%u): error in %s(): %s\n", file, line, function, message);
}
