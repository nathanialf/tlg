/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived names: the runtime's own formatter (0xba5 bytes): writes at most
 * size bytes of the formatted text to the buffer, its last byte cleared
 * first when both are given. */
int FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */

/* derived name: the formatter over the arguments after the format (an
 * snprintf); the result is not returned (rax is overwritten by the stack
 * check's reload before the return) */
// NONMATCHING: the va_list's two address computations scheduled after the guard's load (the base
// forms both, in r8 and rcx, before it): the list-ilp class of the sndx reporters (0xeeadf0)
void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...) /* derived name */
{
    va_list args;
    va_start(args, format);
    FUN_00ed2060(buffer, size, format, args);
    va_end(args);
}
