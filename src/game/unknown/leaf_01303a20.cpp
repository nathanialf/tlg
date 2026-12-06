/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"

/* derived names: slot 21 of JsComputeContext's vtable (its pointer at
 * 0x16c38c0; the class declares no such slot yet, so the context is a local
 * view here): a label of eight bytes embedded behind a NOP packet (its first
 * dword aligned to eight bytes, as DispatchAndWait's, leaf_01301c00.cpp) set
 * to 0x11, then an end-of-pipe packet (0xc0054902) that has the GPU write
 * 0x10 to it; the label is returned. A packet with no room is dropped. */
struct Context01303a20 { /* derived name: JsComputeContext's view */
    u8 unknown0[0x60];
    CommandBuffer01496a80 commands; /* +0x60 */
};

u64 *FUN_01303a20(Context01303a20 *self) /* derived name */
{
    CommandBuffer01496a80 &commands = self->commands;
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
        packet[5] = 0x10;
        packet[6] = 0;
        commands.cursor += 7;
    }
    return label;
}
