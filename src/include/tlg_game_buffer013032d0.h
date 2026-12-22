/* src/include/tlg_game_buffer013032d0.h: the graphics library's buffer, four
 * descriptor words: the base address's low 32 bits; its bits 32 to 43 in bits
 * 0 to 11 with the memory type in 12 to 15 and the stride in 16 to 29; the
 * count of elements; the channels' selects, the channel type and the surface
 * format in bits 0 to 18 with the memory type's rest in 27 to 29. The
 * initialisers are the library header's inlines, expanded in both of the
 * view makers (0x1325054 to 0x1325126 and 0x1321e04 to 0x1321ed2, 0x1325153
 * and 0x1321f02, 0x13251b2 and 0x1322269). Every name here is derived. */
#ifndef TLG_GAME_BUFFER013032D0_H
#define TLG_GAME_BUFFER013032D0_H

#include "tlg_types.h"

#include "tlg_game_format012fd300.h"

struct Buffer013032d0 { /* derived name */
    u32 regs[4];

    u64 baseAddress() const
    {
        return (static_cast<u64>(regs[1]) & 0xfff) << 32 | regs[0];
    }

    void setBaseAddress(u64 address)
    {
        regs[0] = static_cast<u32>(address);
        regs[1] = (regs[1] & ~0xfffu) | (static_cast<u32>(address >> 32) & 0xfff);
    }

    /* the memory type of a buffer the GPU only reads: word 3's bits 27 to 29
     * at 4, word 1's bits 12 to 15 at 0 */
    void setMemoryTypeReadOnly()
    {
        regs[3] = (regs[3] & ~0x38000000u) | 0x20000000;
        regs[1] = regs[1] & ~0xf000u;
    }

    /* a descriptor's start: the two words made of fields cleared (word 3
     * first, 0x1325163), the memory type of a buffer the GPU only reads
     * (0x1325054, 0x1321e04, and FUN_013032d0's 0x13032fd), then the address */
    void initAddress(u64 address)
    {
        regs[3] = 0;
        regs[1] = 0;
        setMemoryTypeReadOnly();
        setBaseAddress(address);
    }

    void setStride(u32 stride)
    {
        regs[1] = (regs[1] & ~0x3fff0000u) | (stride << 16 & 0x3fff0000);
    }

    /* a buffer of `count` elements in a data format, its stride the format's
     * bytes per element */
    void initAsDataBuffer(u64 address, Format012fd300 format, u32 count)
    {
        initAddress(address);
        setStride(FUN_012fd390(&format));
        const u32 surfaceFormat = bufferSurfaceFormat(format);
        regs[3] = (regs[3] & ~0x7ffffu) | (format.channelType & 7) << 12 |
                  (format.asInt >> 12 & 0xfff) | (surfaceFormat & 0xf) << 15;
        regs[2] = count;
    }

    /* a structured buffer of `count` elements of `stride` bytes */
    void initAsRegularBuffer(u64 address, u32 stride, u32 count)
    {
        initAddress(address);
        setStride(stride);
        regs[3] = (regs[3] & ~0x7ffffu) | 0x27204;
        regs[2] = count;
    }

    /* a buffer of bytes */
    void initAsByteBuffer(u64 address, u32 size)
    {
        initAddress(address);
        regs[3] = (regs[3] & ~0x7ffffu) | 0xc004;
        regs[2] = size;
    }

    /* the memory type of another buffer: word 1's bits 14 and 15 and its
     * bits 12 and 13, a mask each and both read ahead of the changes, and
     * word 3's bits 27 to 29, changed between the two (0x13251ef to
     * 0x1325217, 0x13222ab to 0x13222d4) */
    void setMemoryType(const Buffer013032d0 &source)
    {
        const u32 type14 = source.regs[1] & 0xc000;
        const u32 type12 = source.regs[1] & 0x3000;
        regs[1] = (regs[1] & ~0xc000u) | type14;
        regs[3] = (regs[3] & ~0x38000000u) | (source.regs[3] & 0x38000000);
        regs[1] = (regs[1] & ~0x3000u) | type12;
    }

    /* whether a buffer takes the format's channel type; a function of its own:
     * the maker tests the type twice on the unshifted word (0x13250ae and
     * 0x13250d3), folded apart */
    static bool isBufferChannelType(Format012fd300 format)
    {
        return format.channelType <= 7;
    }

    /* a data format's surface format as a buffer takes it, 0 for one it
     * cannot: the channel types from 8 on, the kinds but 1 to 14, and the
     * kinds 6 and 7 of a channel type but 7 (0x13250a5 to 0x13250f0) */
    static u32 bufferSurfaceFormat(Format012fd300 format)
    {
        if (!isBufferChannelType(format))
            return 0;
        if (format.kind < 1 || format.kind > 14)
            return 0;
        if ((format.kind == 6 || format.kind == 7) && format.channelType != 7)
            return 0;
        return format.kind;
    }
};

#endif
