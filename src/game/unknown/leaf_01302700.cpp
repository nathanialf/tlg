/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_copypackets0132f390.h"
#include "tlg_game_gnm.h"
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_object016c3be0.h"

/* The checks name the function and its parameters (JsComputeContext.cpp:444
 * and 445). The label is eight bytes the command buffer embeds behind a NOP
 * packet (its first dword aligned to eight bytes), set to 1 here; the copy
 * is the graphics library's (copyData01302700, in line here), the source's
 * size rounded up to four bytes (a buffer's stride, 1 when 0, times its
 * count; a texture's pitch times its height); then a WRITE_DATA packet
 * (0xc0043700) writes zero to the label. Both resources then take the
 * context's stamp. */
void JsComputeContext::AsyncCopyResource(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource)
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

    void *dst;
    if (pDstResource->state124 == JS_RESOURCE_DIMENSION_BUFFER)
        dst = reinterpret_cast<void *>((static_cast<u64>(pDstResource->descriptor.regs[1]) & 0xfff)
                                           << 32 |
                                       pDstResource->descriptor.regs[0]);
    else
        dst = reinterpret_cast<void *>(static_cast<u64>(FUN_012fcd90(&pDstResource->textureRegs70))
                                       << 8);
    const void *src;
    u32 size;
    if (pSrcResource->state124 == JS_RESOURCE_DIMENSION_BUFFER) {
        const u32 *regs = pSrcResource->descriptor.regs;
        src = reinterpret_cast<const void *>((static_cast<u64>(regs[1]) & 0xfff) << 32 | regs[0]);
        u32 stride = (regs[1] >> 16) & 0x3fff;
        size = (stride ? stride : 1) * regs[2];
    } else {
        const Texture01499fa0 *texture = &pSrcResource->textureRegs70;
        src = reinterpret_cast<const void *>(static_cast<u64>(FUN_012fcd90(texture)) << 8);
        u32 pitch = ((texture->word10 >> 13) & 0x3fff) + 1;
        u32 height = ((texture->word8 >> 14) & 0x3fff) + 1;
        size = pitch * height;
    }

    copyData01302700(&commands, dst, src, (size + 3) & ~3u);

    commands.writeData(reinterpret_cast<u64>(label), reinterpret_cast<const u32 *>(&zero), 2);

    pDstResource->unknown2c = unknown22fc;
    pSrcResource->unknown2c = unknown22fc;
}
