/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object016baa48.h"

/* derived name: a buffer's data dropped (given back unless it is someone
 * else's, bit 0 of its flags) where the buffer may be purged (bit 0 of
 * +0x80) and does not keep its data in a buffer of its own */
static inline void purge(Object016baa48 *buffer)
{
    if (buffer->buffer.block && (buffer->unknown80 & 1) && buffer->type != 1 && buffer->type != 2) {
        if (!(buffer->buffer.flags & 1))
            FUN_00ebf3f0(buffer->buffer.block);
        buffer->buffer.block = 0;
    }
}

/* derived name: unless bit 1 of +0x44 is set, each of the object's buffers
 * that is set purged (the three, then the array's in order) */
void FUN_00c6a1a0(Object00b8a230 *self)
{
    if (self->flags44 & 2)
        return;
    if (self->unknown48)
        purge(self->unknown48);
    if (self->unknown50)
        purge(self->unknown50);
    if (self->unknown58)
        purge(self->unknown58);
    for (unsigned i = 0; i < self->unknown60.size(); ++i) {
        if (Object016baa48 *buffer = self->unknown60.at(i))
            purge(buffer);
    }
}
