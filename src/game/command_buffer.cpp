/* src/game/command_buffer.cpp: the command buffer's packet writers that have
 * no address of their own in the base: the link inlines them at each caller
 * (tlg_game_commandbuffer.h). */
#include "tlg_libc.h"
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

/* the first user-data register of each of the seven shader stages (the
 * compute shader's, then the graphics stages'), indexed by the stage;
 * read only: nothing in the executable writes it */
static const u16 D_15cf6f0[7] = {0x2e40, 0x2c0c, 0x2c4c, 0x2c8c, 0x2ccc, 0x2d0c, 0x2d4c};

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
    /* the payload copied through two stepped pointers, the count a 32-bit
     * counter of its own: at the link, with the count a constant, the test
     * stays on the counter (`inc rcx; cmp ecx, 2` at 0x1302b5e); indexed
     * copies widen it and the link's IndVarSimplify compares 64 bits */
    u32 *payload = cursor;
    for (u32 i = 0; i < dwords; ++i)
        *payload++ = *data++;
    cursor = payload;
}

void CommandBuffer01496a80::writeDataL2(u64 address, const u32 *data, u32 dwords)
{
    if (remaining() < dwords + 4 && !reserve(this, dwords + 4, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0003700 | (dwords + 2) << 16;
    packet[1] = 0x100200;
    packet[2] = static_cast<u32>(address) & 0xfffffffc;
    packet[3] = static_cast<u32>(address >> 32);
    cursor += 4;
    u32 *payload = cursor;
    for (u32 i = 0; i < dwords; ++i)
        *payload++ = *data++;
    cursor = payload;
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

void CommandBuffer01496a80::acquireMem(u32 control)
{
    if (remaining() < 7 && !reserve(this, 7, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0055800;
    packet[1] = control;
    packet[2] = 1;
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = 0;
    packet[6] = 0xa;
    cursor += 7;
}

void CommandBuffer01496a80::acquireMemZeroed(u32 control)
{
    if (remaining() < 7 && !reserve(this, 7, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0055800;
    packet[1] = control;
    packet[2] = 0;
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = 0;
    packet[6] = 0xa;
    cursor += 7;
}

void CommandBuffer01496a80::setUserData(u32 stage, u32 slot, u32 value)
{
    if (remaining() < 3 && !reserve(this, 3, userData))
        return;
    u32 *packet = cursor;
    u32 header = 0xc0017600 | (stage == 0) << 1;
    u32 reg = D_15cf6f0[stage] + slot - 0x2c00;
    packet[0] = header;
    packet[1] = reg;
    packet[2] = value;
    cursor = packet + 3;
}

void CommandBuffer01496a80::setPointerInUserData(u32 stage, u32 slot, const void *address)
{
    if (remaining() < 4 && !reserve(this, 4, userData))
        return;
    /* as in setUserDataRegion below: the stage tested, the table read; the header is made behind the
     * address's high half (0x132cfd9, 0x132cfdd) */
    const bool compute = stage == 0;
    u32 first = D_15cf6f0[stage];
    u32 *packet = cursor;
    u64 bits = reinterpret_cast<u64>(address);
    u32 low = static_cast<u32>(bits);
    u32 high = static_cast<u32>(bits >> 32);
    u32 header = 0xc0027600 | compute << 1;
    u32 reg = first + slot - 0x2c00;
    packet[0] = header;
    packet[1] = reg;
    packet[2] = low;
    packet[3] = high;
    cursor += 4;
}

void CommandBuffer01496a80::setUserDataRegion(u32 stage, u32 slot, const u32 *values, u32 dwords)
{
    if (remaining() < dwords + 4 && !reserve(this, dwords + 4, userData))
        return;
    /* tested before the table is read, shifted into the header where that is written
     * (0x132c3d7, 0x132c402) */
    const bool compute = stage == 0;
    u32 first = D_15cf6f0[stage];
    u32 *packet = cursor;
    packet[0] = 0xc0001000;
    packet[1] = 0x6875000d;
    cursor = packet + 2;
    packet = cursor;
    packet[0] = 0xc0007600 | dwords << 16 | compute << 1;
    packet[1] = slot + first - 0x2c00;
    /* the register packet's words, made before the copy (`lea ebx, [r14 + 2]` at 0x132ce1f, the
     * copy's call at 0x132ce67) */
    const u32 packetDwords = dwords + 2;
    memcpy(packet + 2, values, dwords * sizeof(u32));
    cursor += packetDwords;
}

void CommandBuffer01496a80::dumpConstants(const void *target, u32 offset, u32 dwords)
{
    const u64 address = reinterpret_cast<u64>(target);
    if (offset >= 0xc000 || dwords * sizeof(u32) > 0xc000 || offset + dwords * sizeof(u32) > 0xc000)
        dwords = 0;
    if (remaining() < 5 && !reserve(this, 5, userData))
        return;
    u32 *packet = cursor;
    /* the packet's values made first, as in setPointerInUserData, then stored (0x132e287 to
     * 0x132e2aa) */
    u32 count = dwords & 0x7fff;
    u32 low = static_cast<u32>(address) & 0xfffffffc;
    u32 high = static_cast<u32>(address >> 32);
    packet[0] = 0xc0038300;
    packet[1] = offset;
    packet[2] = count;
    packet[3] = low;
    packet[4] = high;
    cursor += 5;
}

void CommandBuffer01496a80::setViewport(float zMin, float zMax, float xScale, float xOffset,
                                        float yScale, float yOffset, float zScale,
                                        float zOffset) /* derived name */
{
    if (remaining() < 12 && !reserve(this, 12, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0026900;
    packet[1] = 0xb4;
    float *values = reinterpret_cast<float *>(packet + 2);
    values[0] = zMin;
    values[1] = zMax;
    cursor += 4;
    packet = cursor;
    packet[0] = 0xc0066900;
    packet[1] = 0x10f;
    values = reinterpret_cast<float *>(packet + 2);
    values[0] = xScale;
    values[1] = xOffset;
    values[2] = yScale;
    values[3] = yOffset;
    values[4] = zScale;
    values[5] = zOffset;
    cursor += 8;
}

void CommandBuffer01496a80::setViewportTransformControl(u32 control) /* derived name */
{
    if (remaining() < 3 && !reserve(this, 3, userData))
        return;
    u32 *packet = cursor;
    packet[0] = 0xc0016900;
    packet[1] = 0x206;
    packet[2] = control;
    cursor = packet + 3;
}

void CommandBuffer01496a80::setScissor(u32 left, u32 top, u32 right, u32 bottom) /* derived name */
{
    if (remaining() < 4 && !reserve(this, 4, userData))
        return;
    const u32 topLeft = (left & 0xffff) | top << 16;
    const u32 bottomRight = (right & 0xffff) | bottom << 16;
    u32 *packet = cursor;
    packet[0] = 0xc0026900;
    packet[1] = 0xc;
    packet[2] = topLeft;
    packet[3] = bottomRight;
    cursor += 4;
}
