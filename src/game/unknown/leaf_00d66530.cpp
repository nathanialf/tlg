/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016baa48.h"

/* derived name: room for `n` more elements of the buffer object
 * (tlg_game_object016baa48.h), null when its buffer is full and may not
 * grow; a buffer of kind 2 is grown to hold the new ones, and the object at
 * +0x38 handed to FUN_0139d9f0 and forgotten when it is */
char *FUN_00d66530(Object016baa48 *self, unsigned n)
{
    const unsigned capacity = self->buffer.count / self->stride;
    if (self->count + n <= capacity)
        return self->take(n);
    if (self->kind == 2) {
        FUN_00c24e60(&self->buffer, (capacity + n) * self->stride);
        if (self->object() && D_5938c40->unknown48)
            FUN_0139d9f0(D_5938c40->unknown48, self->object());
        self->setObject(0);
        return self->take(n);
    }
    return 0;
}
