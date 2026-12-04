/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_gnm.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_object016c3be0.h"

/* The checks name the function and its parameters (JsComputeContext.cpp:444
 * and 445). The label is eight bytes the command buffer embeds behind a NOP
 * packet (its first dword aligned to eight bytes), set to 1 here; the copy
 * goes in DMA packets (the type-3 header 0xc0055000) of 0x1ffffc bytes, the
 * last one with the rest and the sync bit, the source's size rounded up to
 * four bytes (a buffer's stride, 1 when 0, times its count; a texture's
 * pitch times its height); then a WRITE_DATA packet (0xc0043700) writes
 * zero to the label. A packet with no room is dropped, the addresses still
 * advanced. Both resources then take the context's stamp. */
// NONMATCHING: 0.82 in a module of its units (mini642): the chunk loop is rotated with a guard here; the base
// keeps one header holding the room's test for both the loop's packet and the last one (`r12d` from -1, jmp to
// the header) and stores the rest at -0x254 before it; the texture's size multiplied into eax in the base
void JsComputeContext::FUN_01302700(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource)
{
    ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 444, pDstResource != nullptr);
    ANZU_ASSERT(JS_COMPUTE_CONTEXT_CPP, 445, pSrcResource != nullptr);

    CommandBuffer01496a80 &commands = this->commands;
    u64 *label = nullptr;
    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        u32 *packet = commands.cursor;
        u32 *aligned = reinterpret_cast<u32 *>((reinterpret_cast<u64>(packet + 2) + 7) & ~7ul);
        const u32 padding = static_cast<u32>(aligned - (packet + 2));
        const u32 dwords = padding + 4;
        packet[0] = 0xc0001000 | (dwords - 2) << 16;
        packet[1] = 0x68753000;
        label = reinterpret_cast<u64 *>(packet + 2 + padding);
        commands.cursor = packet + dwords;
    }
    *label = 1;
    const u64 zero = 0;

    u64 dst;
    if (pDstResource->state124 == JS_RESOURCE_DIMENSION_BUFFER)
        dst = (static_cast<u64>(pDstResource->descriptor[1]) & 0xfff) << 32 |
              pDstResource->descriptor[0];
    else
        dst = static_cast<u64>(FUN_012fcd90(
                  reinterpret_cast<const Texture01499fa0 *>(pDstResource->textureRegs70)))
              << 8;
    u64 src;
    u32 size;
    if (pSrcResource->state124 == JS_RESOURCE_DIMENSION_BUFFER) {
        const u32 *regs = pSrcResource->descriptor;
        src = (static_cast<u64>(regs[1]) & 0xfff) << 32 | regs[0];
        u32 stride = (regs[1] >> 16) & 0x3fff;
        size = (stride ? stride : 1) * regs[2];
    } else {
        const u32 *texture = pSrcResource->textureRegs70;
        src = static_cast<u64>(FUN_012fcd90(reinterpret_cast<const Texture01499fa0 *>(texture)))
              << 8;
        u32 pitch = ((texture[4] >> 13) & 0x3fff) + 1;
        u32 height = ((texture[2] >> 14) & 0x3fff) + 1;
        size = pitch * height;
    }

    const u32 bytes = (size + 3) & ~3u;
    u32 packets = bytes / 0x1ffffc;
    u32 last = bytes % 0x1ffffc;
    if (last == 0) {
        last = packets;
        --packets;
    }
    for (u32 i = 0; i < packets; ++i) {
        commands.dmaData(dst, src, 0x1ffffc, 0x04004000);
        src += 0x1ffffc;
        dst += 0x1ffffc;
    }
    commands.dmaData(dst, src, last, 0x84004000);

    commands.writeData(reinterpret_cast<u64>(label), reinterpret_cast<const u32 *>(&zero), 2);

    pDstResource->unknown2c = unknown22fc;
    pSrcResource->unknown2c = unknown22fc;
}
