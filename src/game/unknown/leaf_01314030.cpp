/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsdevicecontext.h"

/* derived name: slot 15: a label of eight bytes embedded behind a NOP packet
 * (its first dword aligned to eight bytes, as DispatchAndWait's,
 * leaf_01301c00.cpp) set to 0; an end-of-shader packet (0xc0034802, event
 * 0x2f) has the GPU write 1 to it when the compute shaders are done, a
 * WAIT_REG_MEM packet (0xc0053c00) waits for it to read 1, and an
 * ACQUIRE_MEM packet (0xc0055800) follows. The end-of-shader packet's five
 * words are written twice, the second time from the cursor read again, as
 * at every site of that packet in the base (0x1313790, 0x131a010,
 * 0x131b8b0, ...). A packet with no room is dropped. */
// NONMATCHING: 605 bytes against 604 (round 1063S, single unit): all but one instruction equal; the
// ACQUIRE_MEM packet's size and base as two u64 stores give the base's split (the header's two dwords and the
// last apart, one 16-byte store at +8, cookbook 23020) but SLP makes it <2 x i64> (`vmovq xmm0, rcx`) where the
// base has <4 x i32> (`vmovd xmm0, ecx`); as six u32 stores SLP takes words 0 to 3 instead.
void JsDeviceContext::waitForCompute()
{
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
    *label = 0;
    const u64 address = reinterpret_cast<u64>(label);

    if (commands.remaining() >= 5 || commands.reserve(&commands, 5, commands.userData)) {
        const u32 low = u32(address) & 0xfffffffc;
        const u32 high = u32(u8(address >> 32)) | 0x40000000;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0034802;
        packet[1] = 0x62f;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        packet = commands.cursor;
        packet[0] = 0xc0034802;
        packet[1] = 0x62f;
        packet[2] = low;
        packet[3] = high;
        packet[4] = 1;
        commands.cursor += 5;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        const bool memory = address > 0xffff;
        const u64 mask = memory ? 0xfffffffc : 0xffff;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0053c00;
        packet[1] = u32(memory) << 4 | 3;
        packet[2] = u32(address & mask);
        packet[3] = u16(address >> 32);
        packet[4] = 1;
        packet[5] = 0xffffffff;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0055800;
        packet[1] = 0x80400000;
        /* the coherence size and base, 64 bits each */
        u64 *range = reinterpret_cast<u64 *>(packet + 2);
        range[0] = 1;
        range[1] = 0;
        packet[6] = 0xa;
        commands.cursor += 7;
    }
}
