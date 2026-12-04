/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_commandbuffer.h"

/* derived name: for a user-data slot in use (bit 15 of its word), the
 * two-dword nop packet 0xc0001000 with the marker 0x6875000d, then the
 * packet 0xc0007602 setting the slot's registers (its low 14 bits from
 * 0x240) to the data's dwords, when there is room for them. The flag is
 * the word's sign (`test bx, bx; jns`). Nothing in the executable refers
 * to the function (NOTES, round 318 census). */
void FUN_013302b0(CommandBuffer01496a80 *buffer, u16 slot, const void *data, int bytes)
{
    if (static_cast<s16>(slot) >= 0)
        return;
    const u32 dwords = bytes / sizeof(u32);
    if (buffer->remaining() < dwords + 4 && !buffer->reserve(buffer, dwords + 4, buffer->userData))
        return;
    u32 *packet = buffer->cursor;
    packet[0] = 0xc0001000;
    packet[1] = 0x6875000d;
    buffer->cursor = packet + 2;
    packet[2] = 0xc0007602 | dwords << 16;
    packet[3] = (slot & 0x3fff) + 0x240;
    const u32 length = dwords + 2; /* the register packet: its header, the register, the data */
    memcpy(&packet[4], data, dwords * sizeof(u32));
    buffer->cursor += length;
}
