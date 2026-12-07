/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member01313f00.h"

/* derived name: a stage's user data written (stage 0, the compute stage,
 * when its shader changed and has slots) */
void FUN_0132cb90(Member01313f00 *member, u32 stage);

/* derived names: the member's state written before a dispatch (JsDeviceContext's
 * slots 10 and 11, leaf_01313f00.cpp): into the constant engine's buffer the
 * packet 0xc0008800 with the word at +0x20 in dwords, the buffer then kept as
 * it stands; with the flag at +0xe588 and a compute shader set, the DMA_DATA
 * packet copying its registers into the register space (0x3022c); the
 * compute stage's user data when its shader changed; the words owed at
 * +0xe490 written to the address at +0xe488 (WRITE_DATA, 48 words) and the
 * ACQUIRE_MEM packet after them; the counter packets of the two engines
 * when +0xe55d asks; and, unless +0xe55c is set, the kept copy rewound by
 * its first packet and a nop written there. */
// NONMATCHING: 729 of 961 bytes in a probe with command_buffer.cpp (4 compiles): every block in the base's order
// and form but two. (1) The WRITE_DATA of the 48 words (0x132ec73 to 0x132ed66) stays a call of writeDataL2: the
// link's inliner prices it at 185 against 175 (-pass-remarks-analysis=inline on the probe's module); written in the
// body, the unit's full unroller copies the 48 words one by one, where the base keeps the vectorized loop with its
// alias test (so it was inlined at the link, as writeData is). (2) ACQUIRE_MEM's words 2 to 5 are one xmm store in
// the base (`vmovd xmm0, ecx` of 1) with words 0 and 1 apart; seven u32 stores give words 0 to 3 in the xmm and 4, 5
// in a qword (the same in 0x1302bb0 and 0x13032d0's drafts). Next: what makes writeDataL2 cheaper by 15 or more.
void FUN_0132eb10(Member01313f00 *member)
{
    member->flagse55d = 0;
    ConstantBuffer0132eb10 *constants = member->constants;
    const u32 offset = member->stageTables[0].unknown0;
    if (constants->remaining() >= 2 || constants->reserve(constants, 2, constants->userData)) {
        u32 *packet = constants->cursor;
        packet[0] = 0xc0008800;
        packet[1] = offset >> 2;
        constants->cursor += 2;
    }
    ConstantBuffer0132eb10 kept = *member->constants;

    if ((member->unknowne588 & 1) && (member->shadersSet & 1)) {
        CommandBuffer01496a80 *commands = member->commands;
        const u32 firstRegister = member->stageTables[0].firstRegister;
        const u32 size = member->stageTables[0].size;
        if (commands->remaining() >= 7 || commands->reserve(commands, 7, commands->userData)) {
            const u64 source = static_cast<u64>(firstRegister) << 8;
            u32 *packet = commands->cursor;
            packet[0] = 0xc0055000;
            packet[1] = 0x60000000;
            packet[2] = static_cast<u32>(source);
            packet[3] = static_cast<u32>(source >> 32);
            packet[4] = 0x3022c;
            packet[5] = 0;
            packet[6] = (size & 0x1fffff) | 0x28200000;
            commands->cursor += 7;
        }
    }
    if ((member->shadersDirty & 1) && member->stageTables[0].userDataCount != 0)
        FUN_0132cb90(member, 0);
    member->shadersSet &= ~1;
    member->shadersDirty &= ~1;

    if (member->unknowne550 & 1) {
        member->commands->writeDataL2(member->unknowne488, member->unknowne490, 0x30);
        CommandBuffer01496a80 *commands = member->commands;
        if (commands->remaining() >= 7 || commands->reserve(commands, 7, commands->userData)) {
            u32 *packet = commands->cursor;
            packet[0] = 0xc0055800;
            packet[1] = 0x88000000;
            packet[2] = 1;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0;
            packet[6] = 0xa;
            commands->cursor += 7;
        }
        member->unknowne550 = 0;
    }

    if (member->flagse55d & 1) {
        ConstantBuffer0132eb10 *constants2 = member->constants;
        if (constants2->remaining() >= 2 ||
            constants2->reserve(constants2, 2, constants2->userData)) {
            u32 *packet = constants2->cursor;
            packet[0] = 0xc0008400;
            packet[1] = 1;
            constants2->cursor += 2;
        }
        CommandBuffer01496a80 *commands = member->commands;
        if (commands->remaining() >= 2 || commands->reserve(commands, 2, commands->userData)) {
            u32 *packet = commands->cursor;
            packet[0] = 0xc0008600;
            packet[1] = 1;
            commands->cursor += 2;
        }
    }

    if (!(member->unknowne55c & 1)) {
        kept.cursor -= 2;
        if (kept.remaining() >= 2 || kept.reserve(&kept, 2, kept.userData)) {
            u32 *packet = kept.cursor;
            packet[0] = 0xc0001000;
            packet[1] = 0;
            kept.cursor = packet + 2;
        }
    }
    member->unknowne55c = 0;
}
