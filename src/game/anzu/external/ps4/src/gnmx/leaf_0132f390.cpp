/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_copypackets0132f390.h"

/* derived name: the most bytes one packet copies, a multiple of four */
static const u32 kMaxDmaBytes = 0x1ffffc;

/* derived names: the packet CommandBuffer01496a80::dmaData writes, as the library's copy loops
 * write it: both addresses are split, and the count is masked, before the first word is stored
 * (0x132f400, 0x132f4aa, and 0x1302a38, 0x1302a99 in FUN_01302700; dmaData's sites split each
 * at its store, 0x13023cd) */
static inline void writeCopyPacket(CommandBuffer01496a80 *buffer, u64 dst, u64 src, u32 bytes,
                                   u32 control)
{
    if (buffer->remaining() < 7 && !buffer->reserve(buffer, 7, buffer->userData))
        return;
    const u32 srcLow = static_cast<u32>(src);
    const u32 srcHigh = static_cast<u32>(src >> 32);
    const u32 dstLow = static_cast<u32>(dst);
    const u32 dstHigh = static_cast<u32>(dst >> 32);
    const u32 count = bytes & 0x1fffff;
    u32 *packet = buffer->cursor;
    packet[0] = 0xc0055000;
    packet[1] = control;
    packet[2] = srcLow;
    packet[3] = srcHigh;
    packet[4] = dstLow;
    packet[5] = dstHigh;
    packet[6] = count;
    buffer->cursor += 7;
}

/* derived names: bytes copied by the GPU from one address to another: whole packets with the
 * control word 0x04004000, the last one, with the rest (a whole packet's bytes when nothing is
 * left over), with 0x84004000; nothing for no bytes. A packet with no room is dropped, the
 * addresses still advanced. */
void FUN_0132f390(CommandBuffer01496a80 *buffer, u64 dst, u64 src, u32 bytes) /* derived name */
{
    if (bytes == 0)
        return;
    const u32 whole = bytes / kMaxDmaBytes;
    const u32 rest = bytes - whole * kMaxDmaBytes;
    const u32 packets = whole - (rest == 0 ? 1 : 0);
    const u32 last = rest == 0 ? kMaxDmaBytes : rest;
    for (u32 i = 0; i < packets; ++i) {
        writeCopyPacket(buffer, dst, src, kMaxDmaBytes, 0x04004000);
        src += kMaxDmaBytes;
        dst += kMaxDmaBytes;
    }
    writeCopyPacket(buffer, dst, src, last, 0x84004000);
}

/* As FUN_0132f390 for a compute queue's commands, but not the same text: it has no test for no
 * bytes, and where nothing is left over the last packet is given the number of packets for its
 * size (0x13029d1 to 0x13029db). The base holds it at no address: its one caller,
 * AsyncCopyResource (0x1302700), has it in line, the loop tested in its header alone as this
 * file's are. The addresses are pointers here: each is stepped at the end of the loop's body, dst
 * first (0x13029f0), where FUN_0132f390's integers are stepped above the packet (0x132f455). */
void copyData01302700(CommandBuffer01496a80 *buffer, void *dst, const void *src,
                      u32 bytes) /* derived name */
{
    const u32 whole = bytes / kMaxDmaBytes;
    const u32 rest = bytes - whole * kMaxDmaBytes;
    const u32 packets = whole - (rest == 0 ? 1 : 0);
    const u32 last = rest == 0 ? whole : rest;
    for (u32 i = 0; i < packets; ++i) {
        writeCopyPacket(buffer, reinterpret_cast<u64>(dst), reinterpret_cast<u64>(src),
                        kMaxDmaBytes, 0x04004000);
        dst = static_cast<u8 *>(dst) + kMaxDmaBytes;
        src = static_cast<const u8 *>(src) + kMaxDmaBytes;
    }
    writeCopyPacket(buffer, reinterpret_cast<u64>(dst), reinterpret_cast<u64>(src), last,
                    0x84004000);
}
