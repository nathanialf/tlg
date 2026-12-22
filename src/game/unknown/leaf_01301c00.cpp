/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_gnm.h"
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jscomputecontext.h"

void FUN_01300e30(JsComputeContext *self); /* derived name */
void FUN_0132f9a0(Member01302150 *member); /* derived name */

/* derived name: Dispatch's packet (leaf_01302150.cpp), then a label of eight
 * bytes embedded behind a NOP packet (its first dword aligned to eight
 * bytes) set to 0x11; an end-of-pipe packet (0xc0054902) has the GPU write 1
 * to it after the dispatch, a WAIT_REG_MEM packet (0xc0053c00, slot 22's
 * with the reference 1 for its 0x10) waits for it to read 1, and a
 * WRITE_DATA packet writes 0x10 into it; then the dispatch counted as
 * Dispatch counts it. A packet with no room is dropped. */
void JsComputeContext::DispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ)
{
    FUN_01300e30(this);
    u32 modifier = 0;
    if (unknown1c7c) {
        FUN_0132f9a0(&memberA0);
        modifier = unknown1a18 << 3;
    }
    CommandBuffer01496a80 &commands = this->commands;
    if (commands.remaining() >= 9 || commands.reserve(&commands, 9, commands.userData)) {
        if (sceGnmDispatchDirect(commands.cursor, 9, groupsX, groupsY, groupsZ,
                                 (unknown88 & 1) | modifier) == 0)
            commands.cursor += 9;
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
    *label = 0x11;
    const u64 signaled = 0x10;
    const u64 address = reinterpret_cast<u64>(label);

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const u32 low = u32(address);
        const u32 high = u32(address >> 32);
        u32 *packet = commands.cursor;
        packet[0] = 0xc0054902;
        packet[1] = 0x3862f;
        packet[2] = 0x43000000;
        packet[3] = low;
        packet[4] = high;
        packet[5] = 1;
        packet[6] = 0;
        commands.cursor += 7;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const bool memory = address > 0xffff;
        const u64 mask = memory ? 0xfffffffc : 0xffff;
        const u32 low = u32(address & mask);
        const u32 high = u16(address >> 32);
        u32 *packet = commands.cursor;
        packet[0] = 0xc0053c00;
        packet[1] = u32(memory) << 4 | 3;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        packet[5] = 0xffffffff;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    commands.writeData(address, reinterpret_cast<const u32 *>(&signaled), 2);

    ++dispatches;
    groups += groupsX * groupsY * groupsZ;
}
