/* src/game/sndx/sndx_string.cpp: the sound runtime's string compare (game region; docs/TARGETS.md).
 * derived name: the file's name is derived. */
#include "tlg_types.h"

/* derived name: the runtime's string compare: the difference of the first
 * bytes that differ, as unsigned. It has no address of its own: the link
 * inlines it at every call, as sndx_memory.cpp's compare; out of line at the
 * compile, FUN_00ecd2a0's loop over the eleven effect types is small enough
 * to unroll there (0xecd2a0: eleven copies, each name's first byte an
 * immediate) */
int sndxStrCmp(const char *a, const char *b)
{
    while (*a && *a == *b && *b) {
        ++a;
        ++b;
    }
    return static_cast<u8>(*a) - static_cast<u8>(*b);
}
