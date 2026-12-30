/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016ae088.h"

#include "tlg_libc.h"

/* derived names: the object's log: with the flag set the message is
 * formatted into a buffer of 256 bytes (at most 255 characters, the last
 * byte cleared when vsnprintf fails), and the buffer goes nowhere: the
 * output is not in the retail executable */
void Object016ae088::FUN_007f3190(const char *format, ...)
{
    if (dbgFlags & 8) {
        va_list args;
        char text[0x100];
        va_start(args, format);
        if (vsnprintf(text, sizeof text - 1, format, args) < 0)
            text[sizeof text - 1] = 0;
        va_end(args);
    }
}
