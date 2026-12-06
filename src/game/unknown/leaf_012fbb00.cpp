/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"

/* derived name: the packet that sets up to 32 context registers from 0x191
 * (the header 0xc0006900 with the count at bit 16), the table's words
 * stored from the last down by a switch on the count that falls through;
 * for a count of 0 an empty nop packet (0xc0001000, 0) in its two words;
 * when there is room for the count's words and two */
void FUN_012fbb00(CommandBuffer01496a80 *buffer, const u32 *table, u32 count)
{
    const u32 dwords = count + 2;
    if (buffer->remaining() < dwords && !buffer->reserve(buffer, dwords, buffer->userData))
        return;
    u32 *packet = buffer->cursor;
    packet[0] = 0xc0006900 | (count << 16);
    packet[1] = 0x191;
    switch (count) {
    case 0:
        packet[0] = 0xc0001000;
        packet[1] = 0;
        break;
    case 32:
        packet[33] = table[31];
    case 31:
        packet[32] = table[30];
    case 30:
        packet[31] = table[29];
    case 29:
        packet[30] = table[28];
    case 28:
        packet[29] = table[27];
    case 27:
        packet[28] = table[26];
    case 26:
        packet[27] = table[25];
    case 25:
        packet[26] = table[24];
    case 24:
        packet[25] = table[23];
    case 23:
        packet[24] = table[22];
    case 22:
        packet[23] = table[21];
    case 21:
        packet[22] = table[20];
    case 20:
        packet[21] = table[19];
    case 19:
        packet[20] = table[18];
    case 18:
        packet[19] = table[17];
    case 17:
        packet[18] = table[16];
    case 16:
        packet[17] = table[15];
    case 15:
        packet[16] = table[14];
    case 14:
        packet[15] = table[13];
    case 13:
        packet[14] = table[12];
    case 12:
        packet[13] = table[11];
    case 11:
        packet[12] = table[10];
    case 10:
        packet[11] = table[9];
    case 9:
        packet[10] = table[8];
    case 8:
        packet[9] = table[7];
    case 7:
        packet[8] = table[6];
    case 6:
        packet[7] = table[5];
    case 5:
        packet[6] = table[4];
    case 4:
        packet[5] = table[3];
    case 3:
        packet[4] = table[2];
    case 2:
        packet[3] = table[1];
    case 1:
        packet[2] = table[0];
        break;
    }
    buffer->cursor = packet + dwords;
}
