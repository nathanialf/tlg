/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"

// NONMATCHING: FUN_01496920 32/69, 219 B for 222: the base loads the cursor (+0x70) before the end (+0x68) for the room check and keeps it in rcx; it adds 2 to the data's words in 64 bits apart from the padding (`mov rdx, r13; add rdx, 2`) where this build folds both into one lea.
/* derived name: slot 27 of JsComputeContext's vtable: the data's words and
 * the alignment's words and a two-word NOP packet reserved; the NOP's body
 * pads the data to its alignment (the marker 0x6875 with the alignment in
 * bits 12 to 15, as FUN_01303a20's label) and the data's address is returned */
void *JsComputeContext::allocateEmbedded(u32 sizeInBytes, u32 alignment)
{
    const u64 dwords = (sizeInBytes + 3ul) / 4;
    const int alignBytes = 1 << alignment;
    CommandBuffer01496a80 &commands = this->commands;
    const u32 needed = dwords + alignBytes / 4 + 3;
    if (commands.remaining() < needed && !commands.reserve(&commands, needed, commands.userData))
        return nullptr;
    u32 *packet = commands.cursor;
    u32 *data = reinterpret_cast<u32 *>((reinterpret_cast<u64>(packet + 2) + (alignBytes - 1)) &
                                        ~static_cast<u64>(alignBytes - 1));
    const u32 padding = static_cast<u32>(data - (packet + 2));
    packet[0] = 0xc0001000 | static_cast<u32>(dwords + padding) << 16;
    packet[1] = 0x68750000 | alignment << 12;
    commands.cursor = packet + static_cast<u32>(dwords + 2 + padding);
    return packet + 2 + padding;
}
