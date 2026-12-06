/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jscomputecontext.h"

/* derived names: slot 15, the wait DispatchAndWait writes after its
 * dispatch (leaf_01301c00.cpp): an eight-byte label in the command buffer
 * set to 0x11, the end-of-shader RELEASE_MEM (0xc0054902) that has the GPU
 * write 0x10 to it, the WAIT_REG_MEM (0xc0053c00) for that value, then
 * the WRITE_DATA of 0x10 to it again, each packet when there is room. */
// NONMATCHING: 155 instructions each in a probe with command_buffer.cpp (round 1106S), DispatchAndWait's residual
// (leaf_01301c00.cpp): the release packet's header store is scheduled before the high word's shift, and the wait's
// mask is selected into esi from 0xffff where the base selects into edx and makes 0xfffffffc from the 0xffffffff
// kept in r13d (`add r13d, -3`). Written with allocateFromCommandBuffer the reserve's failure path (the label
// stored through null) is folded away; the label written out here keeps it as the base does.
void JsComputeContext::waitForCompute()
{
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
        u32 *packet = commands.cursor;
        packet[0] = 0xc0054902;
        packet[1] = 0x3862f;
        packet[2] = 0x43000000;
        packet[3] = u32(address);
        packet[4] = u32(address >> 32);
        packet[5] = 1;
        packet[6] = 0;
        commands.cursor += 7;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const bool memory = address > 0xffff;
        const u32 mask = memory ? 0xfffffffc : 0xffff;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0053c00;
        packet[1] = u32(memory) << 4 | 3;
        packet[2] = u32(address) & mask;
        packet[3] = u16(address >> 32);
        packet[4] = 1;
        packet[5] = 0xffffffff;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    commands.writeData(address, reinterpret_cast<const u32 *>(&signaled), 2);
}
