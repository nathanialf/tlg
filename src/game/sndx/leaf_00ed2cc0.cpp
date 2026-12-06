/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"

size_t FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */

/* derived name: appends the formatted text to a 256-byte buffer (the length
 * counted inline); with the buffer full (256 bytes or more of text) the
 * formatter is called with no buffer. The second parameter is not read. */
void FUN_00ed2cc0(char *buffer, size_t, const char *format, ...) /* derived name */
{
    va_list args;
    va_start(args, format);
    size_t length = 0;
    if (buffer && *buffer) {
        do
            ++length;
        while (buffer[length]);
    }
    if (length < 0x100)
        FUN_00ed2060(buffer + length, 0x100 - length, format, args);
    else
        FUN_00ed2060(0, 0, format, args);
    va_end(args);
}
