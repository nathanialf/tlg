/* src/include/tlg_game_commandbuffer.h: the command buffer of 32-bit words
 * at +0x60 of the objects that write packets into it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_COMMANDBUFFER_H
#define TLG_GAME_COMMANDBUFFER_H

#include "tlg_types.h"

/* derived names: the start at +0x0, the end at +0x8 and the write position
 * at +0x10, and a callback at +0x18 (with its data at +0x20) asked for room
 * when fewer words are left than a packet needs; a false answer drops the
 * packet
 * (FUN_01496a80, FUN_01496a00, FUN_01303ce0) */
struct CommandBuffer01496a80; /* derived name */

/* whether the console runs in its Neo mode (leaf_012fcfd0.cpp) */
int FUN_012fcfd0(); /* derived name */

typedef bool (*Reserve01496a80)(CommandBuffer01496a80 *buffer, u32 dwords,
                                void *userData); /* derived name */

struct CommandBuffer01496a80 /* derived name */
{
    u32 *begin;
    u32 *end;                /* +0x8 */
    u32 *cursor;             /* +0x10 */
    Reserve01496a80 reserve; /* +0x18 */
    void *userData;          /* +0x20 */

    u32 remaining() const
    {
        return static_cast<u32>(end - cursor);
    }

    /* derived name: two four-dword packets (the type-3 header 0xc0024600)
     * for the registers 0x138, a size by the console's mode, and 0x139, the
     * address of the counter at the index aligned to eight bytes and its
     * bits 32 to 39, when there is room for them (JsDeviceContext's slots
     * 29 and 30) */
    void writeCounterAddress(const u64 *counters, u32 index)
    {
        if (remaining() < 8 && !reserve(this, 8, userData))
            return;
        u32 size = FUN_012fcfd0() == 1 ? 0x7fffc00 : 0x7fc00;
        const u64 address = reinterpret_cast<u64>(&counters[index]);
        u32 low = static_cast<u32>(address & 0xfffffff8);
        u32 high = static_cast<u32>((address >> 32) & 0xff);
        u32 *packet = cursor;
        packet[0] = 0xc0024600;
        packet[1] = 0x138;
        packet[2] = size;
        packet[3] = 0;
        cursor += 4;
        packet = cursor;
        packet[0] = 0xc0024600;
        packet[1] = 0x139;
        packet[2] = low;
        packet[3] = high;
        cursor += 4;
    }

    /* derived name: the WRITE_DATA packet (0xc0003700 with its count) that
     * has the GPU write the words given to memory at the address aligned to
     * four bytes, when there is room for it; out of line in its own unit
     * (command_buffer.cpp), inlined by the link: its copy loop stays a loop
     * at FUN_01302700 (0x1302b50) */
    void writeData(u64 address, const u32 *data, u32 dwords);
    /* derived name: the same packet with the destination selector 2 and the
     * confirmation bit (0x100200) where writeData has 0x4100500; out of line
     * likewise: its 48-word copy stays a loop, vectorized, in FUN_0132eb10
     * (0x132ecdc) */
    void writeDataL2(u64 address, const u32 *data, u32 dwords);
    /* derived name: the DMA_DATA packet (0xc0055000, seven words) copying
     * the bytes (at most 0x1fffff) from the source address to the
     * destination's under the control word, when there is room for it; out
     * of line likewise. FUN_01302700's packets (0x13029fe..0x1302ace) are not
     * these: the copy there is a function of its own (leaf_0132f390.cpp) */
    void dmaData(u64 dstAddress, u64 srcAddress, u32 bytes, u32 control);
    /* derived name: the seven-word ACQUIRE_MEM packet (0xc0055800) with the
     * control word given (0x80400000 after a dispatch's wait, 0x131425e;
     * 0xc40000 at 0x131c8d7; 0x88000000 at 0x132e9a6), then the words 1, 0,
     * 0, 0 and 0xa, when there is room for it; out of line likewise: with
     * the control word a parameter when the unit is compiled, only the four
     * constant words after it become one vector store (`mov ecx, 1; vmovd
     * xmm0, ecx; vmovups [rax + 8], xmm0` between two scalar stores, at the
     * eleven sites of the base with that sequence; the four with the control
     * word 0x8c40000, 0x12fff0d, 0x1300f32, 0x1302d23 and 0x1303497, have
     * four zero words there, `vxorps`: acquireMemZeroed's) */
    void acquireMem(u32 control);
    /* derived name: the same packet with the four words after the control
     * word all 0 (read at 0x12fff0d, 0x1300f32, 0x1302d23 and 0x1303497,
     * each with 0x8c40000, `vxorps xmm0` stored at +8, 0xa at +0x18) */
    void acquireMemZeroed(u32 control);

    /* derived names: the packets of a viewport, out of line likewise, in line in FUN_0132f5c0
     * alone: that library function is built without optimisation, and there the cursor would be
     * read once for a packet and the test behind it; both reads are kept (0x132f66d and 0x132f6fa,
     * 0x132f735 and 0x132f761), as a unit's own pipeline leaves them. The depth range (0xc0026900
     * at the register 0xb4) and the scale and offset of each axis (0xc0066900 at 0x10f) under one
     * reservation: */
    void setViewport(float zMin, float zMax, float xScale, float xOffset, float yScale,
                     float yOffset, float zScale, float zOffset);
    /* the register 0x206: */
    void setViewportTransformControl(u32 control);
    /* two corners of 16-bit coordinates (0xc0026900 at the register 0xc): */
    void setScissor(u32 left, u32 top, u32 right, u32 bottom);

    /* derived names: the type-3 set-shader-register packets (0xc0007600
     * with the count of data dwords less one in bits 16 to 29, bit 1 set for
     * the stage 0, the compute shader's) that write a shader stage's user
     * data, the register's offset from 0x2c00 being the stage's first
     * user-data register (the table at 0x15cf6f0, command_buffer.cpp) plus
     * the slot; when there is room for them. Out of line likewise: inlined
     * by the link, the register's sum keeps the order the unit's own
     * pipeline gave it (`lea edx, [slot + first - 0x2c00]`, FUN_0132c450,
     * FUN_0132c750), which the callers' pipelines would have turned. One
     * dword: */
    void setUserData(u32 stage, u32 slot, u32 value);
    /* an address, its low word then its high word: */
    void setPointerInUserData(u32 stage, u32 slot, const void *address);
    /* a run of dwords from memory, behind a two-word NOP hint (0xc0001000,
     * the marker 0x6875000d): */
    void setUserDataRegion(u32 stage, u32 slot, const u32 *values, u32 dwords);

    /* derived name: words of the constant engine's memory from a byte offset
     * dumped to an address (the packet 0xc0038300); a region past its 48 KiB
     * dumps nothing. Out of line likewise (FUN_0132cb90): the region's bytes
     * are made once, behind the offset's test (0x132e1eb), and still compared
     * as bytes (0x132e1f7), which the unit's own pipeline does */
    void dumpConstants(const void *target, u32 offset, u32 dwords);

    /* derived name: the six-word packet 0xc0044700 for a register, with an
     * address aligned to eight bytes (its low word, then bits 32 to 39 of
     * it with bit 31 set) and two zero words, when there is room for it
     * (JsDeviceContext's slot 28) */
    void writeEvent(u32 reg, u64 address)
    {
        if (remaining() < 6 && !reserve(this, 6, userData))
            return;
        const u64 aligned = address & 0xfffffffff8ULL;
        const u32 low = u32(aligned);
        const u32 high = u32(aligned >> 32) | 0x80000000;
        u32 *packet = cursor;
        packet[0] = 0xc0044700;
        packet[1] = reg;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 0;
        packet[5] = 0;
        cursor += 6;
    }

    /* derived name: the three-dword packet 0xc0016900 setting the register
     * 1, when there is room for it */
    void setRegister1(u32 value)
    {
        if (remaining() < 3 && !reserve(this, 3, userData))
            return;
        u32 *packet = cursor;
        packet[0] = 0xc0016900;
        packet[1] = 1;
        packet[2] = value;
        cursor = packet + 3;
    }

    /* derived name: the three-dword packet 0xc0016900 setting the context
     * register `reg`, when there is room for it (FUN_00bb2640: 0x20d and
     * 0x2a6) */
    void setContextRegister(u32 reg, u32 value)
    {
        if (remaining() < 3 && !reserve(this, 3, userData))
            return;
        u32 *packet = cursor;
        packet[0] = 0xc0016900;
        packet[1] = reg;
        packet[2] = value;
        cursor = packet + 3;
    }

    /* derived name: room for data in the buffer behind a two-word NOP
     * packet (0xc0001000 with the words it skips), aligned to 1 <<
     * alignment bytes; the NOP's second word is the marker 0x6875 with the
     * alignment in bits 12 to 15. Null when there is no room
     * (JsComputeContext's slot 27 and UpdateSubresource) */
    void *allocateFromCommandBuffer(u32 sizeInBytes, u32 alignment)
    {
        const u32 dwords = (sizeInBytes + 3ul) / 4;
        /* the data and the NOP's two words */
        const u64 packetDwords = dwords + 2;
        const int alignBytes = 1 << alignment;
        const u32 needed = dwords + alignBytes / 4 + 3;
        if (remaining() < needed && !reserve(this, needed, userData))
            return nullptr;
        u32 *packet = cursor;
        const u64 alignMask = alignBytes - 1; /* derived name */
        u32 *data =
            reinterpret_cast<u32 *>((reinterpret_cast<u64>(packet + 2) + alignMask) & ~alignMask);
        const u32 padding = static_cast<u32>(data - (packet + 2));
        const u32 total = static_cast<u32>(packetDwords) + padding; /* derived name */
        packet[0] = 0xc0001000 | (dwords + padding) << 16;
        packet[1] = 0x68750000 | alignment << 12;
        u32 *room = packet + 2 + padding; /* derived name */
        cursor = packet + total;
        return room;
    }

    /* derived name: an embedded-data packet (the type-3 NOP 0xc0008100, the
     * word count at bits 16 to 29) of `dwords` words tagged with a byte offset
     * in the constant engine's 48 KiB, its words returned; null when they
     * would not fit there or there is no room for the packet. The offset is
     * 16 bits: the first check is made on it (0x131d144, 0x1318fc4), the rest
     * on its word (0x131d152, 0x1318fd2) */
    inline u32 *allocateConstants(u16 offset, u32 dwords)
    {
        const u32 begin = offset;
        if (begin >= 0xc000 || begin + dwords * sizeof(u32) > 0xc000)
            return 0;
        if (remaining() < dwords + 2 && !reserve(this, dwords + 2, userData))
            return 0;
        u32 *packet = cursor;
        packet[0] = 0xc0008100 | dwords << 16;
        packet[1] = begin;
        cursor += dwords + 2;
        return cursor - dwords;
    }
};

/* derived name: the wait for the compute shaders as JsDeviceContext's slot
 * 15 writes it and the functions that end a dispatch with it inline it
 * (0x1313790, 0x131a010, 0x131b8b0, 0x131c450, 0x131d690, 0xbc3110): see
 * leaf_01314030.cpp. The control word of its last packet is the caller's
 * (0x80400000 in slot 15, 0xc40000 at 0x131d9b0). A macro: the base has the sequence whole in slot 15 and
 * at every one of those sites, and as an inline member function of the
 * buffer (round 1081S) the -O2 inliner leaves it out of line in slot 15 (a
 * tail jump to it) */
#define COMMAND_BUFFER_WAIT_FOR_COMPUTE(commands, control)                                         \
    {                                                                                              \
        u64 *label = nullptr;                                                                      \
        if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {      \
            u32 *packet = commands.cursor;                                                         \
            u32 *aligned =                                                                         \
                reinterpret_cast<u32 *>((reinterpret_cast<u64>(packet + 2) + 7) & ~7ul);           \
            const u32 padding = static_cast<u32>(aligned - (packet + 2));                          \
            const u32 dwords = padding + 4;                                                        \
            packet[0] = 0xc0001000 | (dwords - 2) << 16;                                           \
            packet[1] = 0x68753000;                                                                \
            label = reinterpret_cast<u64 *>(packet + 2 + padding);                                 \
            commands.cursor = packet + dwords;                                                     \
        }                                                                                          \
        *label = 0;                                                                                \
        const u64 address = reinterpret_cast<u64>(label);                                          \
                                                                                                   \
        if (commands.remaining() >= 5 || commands.reserve(&commands, 5, commands.userData)) {      \
            const u32 low = u32(address) & 0xfffffffc;                                             \
            const u32 high = u32(u8(address >> 32)) | 0x40000000;                                  \
            u32 *packet = commands.cursor;                                                         \
            packet[0] = 0xc0034802;                                                                \
            packet[1] = 0x62f;                                                                     \
            packet[2] = low;                                                                       \
            packet[3] = high;                                                                      \
            packet[4] = 1;                                                                         \
            packet = commands.cursor;                                                              \
            packet[0] = 0xc0034802;                                                                \
            packet[1] = 0x62f;                                                                     \
            packet[2] = low;                                                                       \
            packet[3] = high;                                                                      \
            packet[4] = 1;                                                                         \
            commands.cursor += 5;                                                                  \
        }                                                                                          \
                                                                                                   \
        if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {      \
            const bool memory = address > 0xffff;                                                  \
            const u64 mask = memory ? 0xfffffffc : 0xffff;                                         \
            u32 *packet = commands.cursor;                                                         \
            packet[0] = 0xc0053c00;                                                                \
            packet[1] = u32(memory) << 4 | 3;                                                      \
            packet[2] = u32(address & mask);                                                       \
            packet[3] = u16(address >> 32);                                                        \
            packet[4] = 1;                                                                         \
            packet[5] = 0xffffffff;                                                                \
            packet[6] = 0xa;                                                                       \
            commands.cursor += 7;                                                                  \
        }                                                                                          \
                                                                                                   \
        commands.acquireMem(control);                                                              \
    }

#endif
