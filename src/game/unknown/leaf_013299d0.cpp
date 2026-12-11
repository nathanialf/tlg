/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_drawcontext.h"

/* derived names: the draw commands made ready: the packet 0xc0002a00 with
 * 0x410, the index buffer kept at +0xe0, the register 0x242 set to 4, the
 * packet 0xc0002f00 with 1, the vertex grouper's control; then a label of
 * eight bytes in the buffer, cleared, that the GPU writes 0xddc0ddc0 to,
 * and on the second buffer the packet 0xc0013900 with the label's address
 * and a one-word packet 0x80000000; the bits of +0x11e reset. */
void FUN_013299d0(DrawCommands01330140 *self) /* derived name */
{
    self->writePacket2a(0x410);
    self->setIndexBuffer(self->indexAddressHigh, self->indexAddressLow);
    self->setRegister242(4);
    self->writePacket2f(1);
    self->setVgtControl(0x80);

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
    *label = 0;
    const u64 address = reinterpret_cast<u64>(label);
    const u32 marker = 0xddc0ddc0;
    self->writeDataUnconfirmed(address, &marker, 1);

    self->writeConstantPacket39(address);
    self->writeConstantNop();
    self->unknown11e = (self->unknown11e & 0xf80e) | 1;
}
