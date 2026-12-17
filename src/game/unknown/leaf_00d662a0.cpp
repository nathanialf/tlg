/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object013baac0.h"
#include "tlg_game_object016baa48.h"

/* derived name: a block of `size` bytes for the buffer (leaf_00c24d20.cpp) */
void FUN_00c24d20(Buffer00d650e0 *self, unsigned size, unsigned alignment); /* derived name */

/* derived names: the buffer first taken out of the array of held buffers
 * (FUN_00d65170), then its kind and element size set; a buffer of its own
 * is made for the data (FUN_00c24d20, 16-byte aligned) where data is given
 * or the kind is 1 or 2, else only its byte count is set; bit 4 of the
 * data's flags from unknown5, bit 6 from unknown7, the number of elements
 * the count unless the buffer is of kind 1 or 2 with no data, the data
 * copied in, the format stored (+0x84). A buffer of kind 1 or 2 is marked
 * (bit 1 of +0x80) and, unless bit 6 of the flags is set, a reference to it
 * is appended to the array at 0x59497d0 under that array's lock (0xd66396
 * to 0xd664f9) */
int FUN_00d662a0(Object016baa48 *self, int kind, unsigned count, unsigned stride, const void *data,
                 int unknown5, int unknown6, int unknown7)
{
    FUN_00d65170(self);
    self->type = kind;
    self->stride = stride;
    const unsigned size = stride * count;
    if (data || self->isDynamic())
        FUN_00c24d20(&self->buffer, size, 16);
    else
        self->buffer.count = size;
    if (unknown5)
        self->buffer.flags |= 0x10;
    else
        self->buffer.flags &= ~0x10;
    if (unknown7)
        self->buffer.flags |= 0x40;
    else
        self->buffer.flags &= ~0x40;
    self->num = !self->isDynamic() || data ? count : 0;
    if (data)
        memcpy(self->buffer.block, data, size);
    self->dataFormat = unknown6;
    if (self->isDynamic()) {
        self->unknown80 |= 2;
        if (!(self->buffer.flags & 0x40)) {
            D_59497d0.lock.lock();
            D_59497d0.push(Ref00503fb0<Object016b9108>(self));
            D_59497d0.lock.unlock();
        }
    }
    return 1;
}
