/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013baac0.h"
#include "tlg_game_object016baa48.h"

/* derived name: a stream buffer of 32 KB or more whose data is its own
 * (a kind other than 1 and 2), not marked by bit 3 of the data's flags and
 * not already held: marked as held (bit 2 of +0x80, set under the lock,
 * 0xd6662c) and a reference to it appended to the array at 0x5949800 under
 * that array's lock (0xd6661d to 0xd6678e). Its callers hand it the
 * buffers they keep (FUN_00b89eb0, FUN_00b8a230, FUN_00bc2d20, FUN_00cb29e0) */
void FUN_00d665c0(Object016baa48 *buffer)
{
    if (buffer->buffer.count < 0x8000u)
        return;
    if (buffer->type == 1 || buffer->type == 2)
        return;
    if (buffer->buffer.flags & 8)
        return;
    if (buffer->unknown80 & 4)
        return;
    D_5949800.lock.lock();
    buffer->unknown80 |= 4;
    D_5949800.push(Ref00503fb0<Object016b9108>(buffer));
    D_5949800.lock.unlock();
}
