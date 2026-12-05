/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived name: one character of a bounded print at `at`: stored while
 * there is room for it and the terminator, the terminator stored in the
 * last byte when it reaches the end; the next position either way */
static inline unsigned long putChar(char *buffer, unsigned long at, unsigned long size,
                                    char c) /* derived name */
{
    if (at + 1 < size)
        buffer[at] = c;
    else if (size != 0 && at + 1 == size)
        buffer[at] = 0;
    return at + 1;
}

/* derived name: the characters of a string put in turn */
static inline unsigned long putString(char *buffer, unsigned long at, unsigned long size,
                                      const char *string) /* derived name */
{
    for (; *string; ++string)
        at = putChar(buffer, at, size, *string);
    return at;
}

/* derived name: a string put at `at` in a bounded print (FUN_00ed3e50's
 * formatter), "(null)" for none; returns the position after it */
unsigned long FUN_00ed4ad0(char *buffer, unsigned long at, unsigned long size,
                           const char *string) /* derived name */
{
    if (!string)
        return putString(buffer, at, size, "(null)");
    return putString(buffer, at, size, string);
}
