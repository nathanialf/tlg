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
// NONMATCHING: 737 of 961 bytes, 83/232 by position, in a mini with command_buffer.cpp (round 1778D): every block
// in the base's order and form but one. The WRITE_DATA of the 48 words (0x132ec73 to 0x132ed66) stays a call of
// writeDataL2: the link's inliner prices it at 185 against 175 (-pass-remarks-analysis=inline on the probe's module,
// an earlier round's measure); written in the body, the unit's full unroller copies the 48 words one by one, where the
// base keeps the vectorized loop with its alias test (32 words in four ymm, 16 by the scalar loop: it was inlined at
// the link, as writeData is). The ACQUIRE_MEM packet is the base's since round 1778D (acquireMem(), out of line in
// command_buffer.cpp: words 0 and 1 apart, `vmovd xmm0, ecx` of 1 for words 2 to 5). Next: what makes writeDataL2
// cheaper by 10 or more at the link (two instructions of its body).
// Round 2160F, two compiles: (1) the packet's control word given as its three fields (destination, cache policy,
// confirmation: the base has 0x4100500, 0x4000500 and 0x100200), three constant arguments more: in line, 974
// bytes, 165/237 aligned: left is the vector loop of one trip, folded in the base (0x132ecf6), and with it the
// member's register (r15 in the base, rbx here). (2) writeDataL2 in line in the unit: 1362 bytes, the 48 words
// unrolled one by one. So the base vectorised the loop where an unroller still followed, and did not unroll it
// before: the graphics library's file again, whose loops are tested at the top (leaf_0132a410.cpp's functions).
void FUN_0132eb10(Member01313f00 *member)
{
    member->flagse55d = 0;
    ConstantBuffer0132eb10 *constants = static_cast<ConstantBuffer0132eb10 *>(member->constants);
    const u32 offset = member->ringEntries;
    if (constants->remaining() >= 2 || constants->reserve(constants, 2, constants->userData)) {
        u32 *packet = constants->cursor;
        packet[0] = 0xc0008800;
        packet[1] = offset >> 2;
        constants->cursor += 2;
    }
    ConstantBuffer0132eb10 kept = *static_cast<ConstantBuffer0132eb10 *>(member->constants);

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
        member->commands->writeDataL2(reinterpret_cast<u64>(member->unknowne488),
                                      member->unknowne490, 0x30);
        member->commands->acquireMem(0x88000000);
        member->unknowne550 = 0;
    }

    if (member->flagse55d & 1) {
        ConstantBuffer0132eb10 *constants2 =
            static_cast<ConstantBuffer0132eb10 *>(member->constants);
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

    if (!member->unknowne55c) {
        kept.cursor -= 2;
        if (kept.remaining() >= 2 || kept.reserve(&kept, 2, kept.userData)) {
            u32 *packet = kept.cursor;
            packet[0] = 0xc0001000;
            packet[1] = 0;
            kept.cursor = packet + 2;
        }
    }
    member->unknowne55c = false;
}
