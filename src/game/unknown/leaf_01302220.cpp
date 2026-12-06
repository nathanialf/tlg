/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscomputecontext.h"

/* derived names: CopyStructureCount's work (slot 16, leaf_01302210.cpp),
 * as JsDeviceContext's (leaf_01319760.cpp) with the stamp first and the
 * view's own count for a view with no slot; the copy packet's label is the
 * eight bytes behind a NOP as slot 21's (leaf_01303a20.cpp), set to 1 and
 * cleared by the WRITE_DATA of a zero after the copy. */
void JsComputeContext::FUN_01302220(JsBuffer *pDstBuffer, JsUnorderedAccessView *pSrcView)
{
    pDstBuffer->unknown2c = unknown22fc;
    if (pSrcView->counterSlot == ~0u) {
        u32 *counter = reinterpret_cast<u32 *>(pDstBuffer->baseAddress());
        *counter = pSrcView->initialCount != ~0u ? pSrcView->initialCount : 0;
        return;
    }
    const u32 count = m_initialCounts[pSrcView->counterSlot];
    if (count != ~0u) {
        *reinterpret_cast<u32 *>(pDstBuffer->baseAddress()) = count;
        return;
    }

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
    const u64 cleared = 0;
    commands.dmaData(pDstBuffer->baseAddress(), counterBase + pSrcView->counterSlot * sizeof(u32),
                     4, 0xa4004000);
    commands.writeData(reinterpret_cast<u64>(label), reinterpret_cast<const u32 *>(&cleared), 2);
}
