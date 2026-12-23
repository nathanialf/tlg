/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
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
void FUN_0132eb10(Member01313f00 *member) /* derived name */
{
    member->flagse55d = 0;
    CommandBuffer01496a80 *constants = member->constants;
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
        CommandBuffer01496a80 *constants2 = member->constants;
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
