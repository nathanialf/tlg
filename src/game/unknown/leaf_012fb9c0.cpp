/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_gnm.h"

/* derived name: the three-dword packet 0xc0016900 that sets one context
 * register, the words after it returned */
inline u32 *setContextRegister(u32 *packet, u32 reg, u32 value)
{
    packet[0] = 0xc0016900;
    packet[1] = reg;
    packet[2] = value;
    return packet + 3;
}

/* derived name: the packets that set a depth target's eight registers from
 * 0x10 (0xc0086900), then the registers 0xf, 0x2, 0x5 and 0x2af one by one
 * (0xc0016900) and the last word in a nop packet (0xc0001000); or, for no
 * target or one with neither a depth nor a stencil address, the registers
 * 0x10 and 0x11 cleared; when there is room for them (FUN_012fb8d0's
 * sibling for a render target) */
void FUN_012fb9c0(CommandBuffer01496a80 *buffer, const DepthRenderTarget01499280 *target)
{
    u32 dwords = target && (FUN_012fd8a0(target) || FUN_012fdcc0(target)) ? 24 : 6;
    if (buffer->remaining() < dwords && !buffer->reserve(buffer, dwords, buffer->userData))
        return;
    if (target && (FUN_012fd8a0(target) || FUN_012fdcc0(target))) {
        u32 *packet = buffer->cursor;
        packet[0] = 0xc0086900;
        packet[1] = 0x10;
        memcpy(&packet[2], target, 8 * sizeof(u32));
        packet = buffer->cursor + 10;
        packet = setContextRegister(packet, 0xf, target->word2c);
        packet = setContextRegister(packet, 0x2, target->sliceView);
        packet = setContextRegister(packet, 0x5, target->word24);
        packet = setContextRegister(packet, 0x2af, target->word28);
        packet[0] = 0xc0001000;
        packet[1] = target->word30;
        buffer->cursor = packet + 2;
        return;
    }
    u32 *packet = setContextRegister(buffer->cursor, 0x10, 0);
    buffer->cursor = setContextRegister(packet, 0x11, 0);
}
