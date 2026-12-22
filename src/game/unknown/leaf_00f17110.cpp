/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* derived names: no direct caller. A read through a stream's functions:
 * the buffer given back through the last argument when there is one; -1
 * without functions or a read function (+0x10); otherwise the read with the
 * stream's handle (+0x20), its two pointers (+0x8, +0x18) and the position
 * (the stream's base at +0x10 plus the offset given), the buffer and the
 * size; a failure (below 0) returned as it is; when the functions have a
 * wait (+0x18), it is asked with the handle and the two pointers until it
 * stops answering 1, a millisecond's sleep between; then 0. The offset is
 * made the position before the functions are tested (0xf1712f), the base
 * added after (0xf17150). */
struct Functions00f17110 { /* derived name */
    u8 unknown0[0x10];
    int (*read)(int handle, void *first, void *second, u64 position, void *buffer,
                void *size);                            /* +0x10 */
    int (*wait)(int handle, void *first, void *second); /* +0x18 */
};

struct Stream00f17110 {           /* derived name */
    Functions00f17110 *functions; /* +0x0 */
    void *first;                  /* +0x8 */
    u64 base;                     /* +0x10 */
    void *second;                 /* +0x18 */
    int handle;                   /* +0x20 */
};

int FUN_00f17110(Stream00f17110 *stream, u32 offset, void *buffer, void *size,
                 void **bufferOut) /* derived name */
{
    if (bufferOut)
        *bufferOut = buffer;
    Functions00f17110 *functions = stream->functions;
    u64 position = offset;
    if (!functions || !functions->read)
        return -1;
    void *first = stream->first;
    void *second = stream->second;
    int handle = stream->handle;
    position += stream->base;
    const bool waits = functions->wait != 0;
    int result = functions->read(handle, first, second, position, buffer, size);
    if (waits) {
        if (result < 0)
            return result;
        while (functions->wait(handle, first, second) == 1)
            sceKernelUsleep(1000);
    } else if (result < 0) {
        return result;
    }
    return 0;
}
