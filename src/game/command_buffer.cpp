/* src/game/command_buffer.cpp: the command buffer's packet writers that have
 * no address of their own in the base: the link inlines them at each caller
 * (tlg_game_commandbuffer.h). */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

void CommandBuffer01496a80::writeData(u64 address, const u32 *data, u32 dwords)
{
    if (remaining() < dwords + 4 && !reserve(this, dwords + 4, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0003700 | (dwords + 2) << 16;
    packet[1] = 0x4100500;
    packet[2] = static_cast<u32>(address) & 0xfffffffc;
    packet[3] = static_cast<u32>(address >> 32);
    cursor += 4;
    u32 *payload = cursor;
    for (u32 i = 0; i < dwords; ++i)
        payload[i] = data[i];
    cursor = payload + dwords;
}

void CommandBuffer01496a80::dmaData(u64 dstAddress, u64 srcAddress, u32 bytes, u32 control)
{
    if (remaining() < 7 && !reserve(this, 7, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0055000;
    packet[1] = control;
    packet[2] = static_cast<u32>(srcAddress);
    packet[3] = static_cast<u32>(srcAddress >> 32);
    packet[4] = static_cast<u32>(dstAddress);
    packet[5] = static_cast<u32>(dstAddress >> 32);
    packet[6] = bytes & 0x1fffff;
    cursor += 7;
}
