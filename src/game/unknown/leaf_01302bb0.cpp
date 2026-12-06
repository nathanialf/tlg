/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_gnm.h"
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"

#include "tlg_libc.h"

#include <algorithm>

/* The command buffer starts again from its start, its end at most 0xfffff
 * words on and never past the limit; the state at +0x1bd8 is cleared; with
 * the byte at +0x1c7c set, the member at +0xa0 steps to its next entry and,
 * when its own buffer has words, an ACQUIRE_MEM packet (seven words) goes
 * into it; then the default compute state, the bound resources cleared, the
 * register 0x218 set to 0x8240 and the counters cleared. */
// NONMATCHING: 598 of 676 bytes (round 996D, one compile). The base keeps
// std::min's two pointers on the stack under the guard, each behind a second
// slot holding its address, and loads through the select twice (`cmovb rdx,
// rax; mov rax, [rdx]; mov rax, [rax]`; leaf_013c99b0.cpp's class, one level
// deeper); here SROA speculates the loads and no guard is emitted. The base's
// zero loop at +0x1bf8 is unrotated (`jmp` to its test), the form of a loop
// inlined at the link from another unit; here it is a memset.
void JsComputeContext::Reset()
{
    u32 *start = commands.begin;
    commandStart = start;
    commands.cursor = start;
    commands.end = start + commandDwords;
    commands.end = std::min(start + 0xfffff, commandLimit);
    for (int i = 0; i < 16; ++i)
        unknown1bf8[i] = nullptr;
    unknown1c78 = 0;
    unknown1bd8 = commands.begin;
    unknown1be8 = 0;
    unknown1bf0 = 0;
    if (unknown1c7c) {
        Member01302150 &member = memberA0;
        member.entryIndex = (member.entryIndex + 1) % member.entryCount;
        member.unknown20 = member.entries38[member.entryIndex];
        member.unknown28 = member.entries38[member.entryIndex];
        member.unknown30 = member.entries58[member.entryIndex];
        member.unknown18b1 = false;
        member.shaderDirty18b0 = false;
        member.offsets18a8 = 0;
        member.shader1898 = 0;
        unknown1a18 = 0;
        CommandBuffer01496a80 *buffer = member.commands;
        if (buffer->end > buffer->begin &&
            (buffer->remaining() >= 7 || buffer->reserve(buffer, 7, buffer->userData))) {
            u32 *packet = buffer->cursor;
            packet[0] = 0xc0055800;
            packet[1] = 0x8c40000;
            packet[2] = 0;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0;
            packet[6] = 0xa;
            buffer->cursor += 7;
        }
    }
    if (commands.remaining() >= 0x100 || commands.reserve(&commands, 0x100, commands.userData))
        commands.cursor +=
            sceGnmDispatchInitDefaultHardwareState(commands.cursor, commands.end - commands.cursor);
    memset(unknown2278, 0, sizeof(unknown2278));
    memset(&unknown1d10, 0,
           reinterpret_cast<u8 *>(m_constantBuffers) - reinterpret_cast<u8 *>(&unknown1d10));
    if (commands.remaining() >= 3 || commands.reserve(&commands, 3, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0017602;
        packet[1] = 0x218;
        packet[2] = 0x8240;
        commands.cursor += 3;
    }
    unknown30 = 0;
    dispatches = 0;
    unknown38 = 0;
    groups = 0;
    unknown40 = 0;
    unknown48 = 1;
}
