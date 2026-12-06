/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_types.h"

/* derived names: a buffer FUN_00c6a1a0 purges: its kind at +0x40 (1 and 2
 * keep their data), its data block at +0x50, at +0x5c whether the block is
 * someone else's (bit 0), at +0x80 whether it may be purged (bit 0) */
struct Buffer00c6a1a0 { /* derived name */
    u8 unknown0[0x40];
    int kind; /* +0x40 */
    u8 unknown44[0x50 - 0x44];
    void *data; /* +0x50 */
    u8 unknown58[0x5c - 0x58];
    u32 flags5c; /* +0x5c */
    u8 unknown60[0x80 - 0x60];
    u32 flags80; /* +0x80 */

    /* derived name: the data dropped (given back unless it is someone
     * else's) where the buffer may be purged and its kind is not 1 or 2 */
    void purge()
    {
        if (data && (flags80 & 1) && kind != 1 && kind != 2) {
            if (!(flags5c & 1))
                FUN_00ebf3f0(data);
            data = 0;
        }
    }
};

/* derived names: the object whose buffers FUN_00c6a1a0 purges: three at
 * +0x48, +0x50 and +0x58 and an array of them at +0x60; bit 1 of +0x44
 * keeps them */
struct Object00c6a1a0 { /* derived name */
    u8 unknown0[0x44];
    u32 flags44;                             /* +0x44 */
    Buffer00c6a1a0 *buffer48;                /* +0x48 */
    Buffer00c6a1a0 *buffer50;                /* +0x50 */
    Buffer00c6a1a0 *buffer58;                /* +0x58 */
    Array05943280<Buffer00c6a1a0 *> buffers; /* +0x60 */
};

/* derived name: unless bit 1 of +0x44 is set, each of the object's buffers
 * that is set purged (the three, then the array's in order) */
void FUN_00c6a1a0(Object00c6a1a0 *self)
{
    if (self->flags44 & 2)
        return;
    if (self->buffer48)
        self->buffer48->purge();
    if (self->buffer50)
        self->buffer50->purge();
    if (self->buffer58)
        self->buffer58->purge();
    for (unsigned i = 0; i < self->buffers.size(); ++i) {
        if (Buffer00c6a1a0 *buffer = self->buffers.at(i))
            buffer->purge();
    }
}
