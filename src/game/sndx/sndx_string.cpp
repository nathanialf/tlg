/* src/game/sndx/sndx_string.cpp: the sound runtime's string compare (game region; docs/TARGETS.md).
 * derived name: the file's name is derived. */
#include "tlg_sndx_text.h"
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

/* derived name: a text put behind the one in the buffer of `size` bytes, cut to
 * fit. The link inlines it, as the compare: FUN_00ec1250 holds it twice
 * (0xec12de, 0xec1358), the "." of the first an immediate with its loop kept
 * (0xec1314 to 0xec1351); FUN_00ef9ba0 holds the same body at 0xefa01e,
 * 0xefa0de, 0xefa18e, 0xefa24e, 0xefa2fe and 0xefa68e */
void appendName(char *to, const char *from, size_t size) /* derived name */
{
    const size_t length = nameLength(to);
    if (length >= size)
        return;
    to += length;
    size_t room = size - length - 1;
    to[room] = 0;
    while (*from && room != 0) {
        *to++ = *from++;
        --room;
    }
    if (room != 0)
        *to = 0;
}
