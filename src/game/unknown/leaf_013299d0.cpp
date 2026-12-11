/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_drawcontext.h"

/* derived names: the draw commands made ready: the packet 0xc0002a00 with
 * 0x410, the index buffer kept at +0xe0, the register 0x242 set to 4, the
 * packet 0xc0002f00 with 1, the vertex grouper's control; then a label of
 * eight bytes in the buffer, cleared, that the GPU writes 0xddc0ddc0 to,
 * and on the second buffer the packet 0xc0013900 with the label's address
 * and a one-word packet 0x80000000; the bits of +0x11e reset. */
// NONMATCHING: 186/236 at 868 of 870 in a module with leaf_012fcfd0.cpp (the mode's query in line). LEFT, in order: (1) the index address's halves: the base keeps +0xe4 in r15d and +0xe0 in r14d (0x1329a2b), swapped here; (2) the label's high word at 0x1329c55: the base copies the label first (`mov rdx, r14` before the packet's first stores, `shr rdx, 0x20` after them), here the copy stands at the shift; (3) at 0x1329cb1 the base copies the label again (`mov rcx, r14; ...; shr rcx, 0x20; movzx ecx, cx`) where this build shifts r14 in place (the two bytes). Settled by compiles: the second buffer's two packets are inline functions of their own (written flat, one `lea r14, [rbx + 0x40]` is kept for both reserve calls; the base has `lea rdi` at each); the mode's compare stands before the packet's first store (setRegister242).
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
