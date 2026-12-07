/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object00d25a10.h"
#include "tlg_game_object016baa48.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

/* derived names: under the game's first heap: a buffer object made under
 * "renderframe_forcebuf_" and the frame's address, kind 1 with 0x80
 * elements of 0x40 bytes, its buffer's bit 2 set, held by the frame at
 * +0x31ed0; then a block of `size` bytes at an alignment of 0x20 kept at
 * +0x5b0 (null for a size of 0), its cursor and end set and the frame handed
 * to FUN_00d26810 when it was given */
int FUN_00d273a0(Object00d25a10 *self, unsigned size)
{
    ThreadHeapScope05943280 scope(D_5943280[0]);
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "renderframe_forcebuf_%p", self);
    Object016baa48 *buffer =
        static_cast<Object016baa48 *>(objects->object(Name(text), D_5949608)); /* derived name */
    FUN_00d662a0(buffer, 1, 0x80, 0x40, 0, 0, 0, 0);
    buffer->buffer.flags |= 4;
    self->forcedBuffer.set(buffer);
    u8 *block = static_cast<u8 *>(allocateBlock(size, 0x20)); /* derived name */
    self->block = block;
    if (!block)
        return 0;
    self->cursor = block;
    self->end = block + size;
    FUN_00d26810(self);
    return 1;
}
