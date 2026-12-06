/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_libc.h"

/* derived names: the printf-like function FUN_00c83870 stores at +0x20 of
 * the state settings record it builds (leaf_00c91b30.cpp): FUN_00c831d0's
 * body with the buffer and the argument list the function's own and the
 * list started before the format is tested (the list's four stores come
 * before `je` at 0xc91bef; the buffer is the first of the two on the stack,
 * next to the guard, as the first declared): formats the message
 * into a 4 KiB buffer whose last four bytes hold "...", a failed format
 * sending the whole buffer, then writes it to the game's output on channel
 * 0; a null format writes nothing. The first argument is not read; its type
 * is not traced. */
void FUN_00c91b40(const void *, const char *format, ...) /* derived name */
{
    char text[0x1000];
    va_list args;
    va_start(args, format);
    if (format) {
        strcpy(&text[sizeof text - 4], "...");
        int length = vsnprintf(text, sizeof text - 4, format, args);
        if (length < 0) {
            length = sizeof text - 1;
        }
        debugOutput().write(0, text, length);
    }
    va_end(args);
}
