/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_jscomputecontext.h"
#include "tlg_sce_gnm.h"

/* derived name: a pointer written to a user-data register (the type-3 packet 0xc0027602:
 * the register from 0x240, the pointer's two halves) when there is room for its four dwords */
static inline void setPointer(CommandBuffer01496a80 *commands, u32 reg, const void *pointer)
{
    if (commands->remaining() >= 4 || commands->reserve(commands, 4, commands->userData)) {
        u32 *packet = commands->cursor;
        const u64 address = reinterpret_cast<u64>(pointer);
        packet[0] = 0xc0027602;
        packet[1] = reg + 0x240;
        packet[2] = static_cast<u32>(address);
        packet[3] = static_cast<u32>(address >> 32);
        commands->cursor += 4;
    }
}

/* derived name: a word written to a user-data register (the packet 0xc0017602) behind a
 * two-dword marker (0xc0001000, 0x6875000d), under one reservation of five dwords */
static inline void setWord(CommandBuffer01496a80 *commands, u32 reg, const u32 *word)
{
    if (commands->remaining() >= 5 || commands->reserve(commands, 5, commands->userData)) {
        u32 *packet = commands->cursor;
        packet[0] = 0xc0001000;
        packet[1] = 0x6875000d;
        packet += 2;
        commands->cursor = packet;
        packet[0] = 0xc0017602;
        packet[1] = reg + 0x240;
        packet[2] = *word;
        commands->cursor += 3;
    }
}

/* derived names: what the compute context writes before a dispatch (FUN_01302150 calls it
 * for the member at +0xa0). When another shader was set: the shader's 25 dwords, then a
 * seven-dword packet 0xc0051000 when the byte at +0x88 is set. When a shader was set at
 * all: the member's table copied into the shader's dwords of the current block, and each
 * user-data register the shader's offsets name given its part of the copy, the pointer at
 * +0x78 or one of the words at +0x18a0 and +0x18a4. Both marks are cleared. */
// NONMATCHING: 1315 bytes for 1333 (round 1764C, single unit, 3 compiles): every block, packet and
// test is the base's but for two places. (1) The block's dwords (takeSpace): the base keeps the new
// block in rax and the answer in r14 (`xor r14d, r14d` before each of the two null tests, `mov r14,
// rax` after the two stores, the quick path `mov rax, r14` joining at `lea rax, [rax + r15*4]`,
// 0x132fab3 to 0x132fafa); here the block is in r14 itself, the null answer made on a split edge and
// the advance in the slow path duplicated. Two spellings of the method (the cursor read again after
// the block, or kept in a local) give the same code. (2) The register C's pointer (+0x78): the base
// shifts a copy (`mov rcx, r13 ... shr rcx, 0x20` at 0x132fd91, the low half stored after), here the
// low half is stored first and the pointer shifted in place: in the base the low half's use is a
// copy, which the two-address pass does not move the shift below. With these the base's frame is
// 0x18 where this is 0x28 and the registers differ throughout (the member in r12, here r15).
void FUN_0132f9a0(Member01302150 *member) /* derived name */
{
    if (member->shaderDirty18b0 & 1) {
        CommandBuffer01496a80 *commands = member->commands;
        const CsShader013032d0 *shader = member->shader1898;
        if (commands->remaining() >= 25 || commands->reserve(commands, 25, commands->userData)) {
            if (sceGnmSetCsShaderWithModifier(commands->cursor, 25, shader->registers, 0) == 0)
                commands->cursor += 25;
        }
        if (member->unknown88 & 1) {
            commands = member->commands;
            if (commands->remaining() >= 7 || commands->reserve(commands, 7, commands->userData)) {
                u32 *packet = commands->cursor;
                packet[0] = 0xc0051000;
                packet[1] = 0;
                commands->cursor = packet + 7;
            }
        }
    }
    if (member->unknown18b1 & 1) {
        const ResourceOffsets013032d0 *offsets = member->offsets18a8;
        u32 *table = member->takeSpace(offsets->dwords);
        memcpy(table, member->table98, offsets->dwords * sizeof(u32));
        offsets = member->offsets18a8;
        if (offsets->register7 != 0xff)
            setPointer(member->commands, offsets->register7, table);
        if (offsets->register8 != 0xff)
            setPointer(member->commands, offsets->register8, table + offsets->offset16);
        if (offsets->register9 != 0xff)
            setPointer(member->commands, offsets->register9, table + offsets->offset1a);
        if (offsets->registerA != 0xff)
            setPointer(member->commands, offsets->registerA, table + offsets->offset1c);
        if (offsets->registerB != 0xff)
            setPointer(member->commands, offsets->registerB, table + offsets->offset1e);
        if (offsets->registerC != 0xff)
            setPointer(member->commands, offsets->registerC, member->unknown78);
        if (offsets->registerD != 0xff)
            setWord(member->commands, offsets->registerD, &member->unknown18a0);
        if (offsets->registerE != 0xff)
            setWord(member->commands, offsets->registerE, &member->unknown18a4);
    }
    member->shaderDirty18b0 = 0;
    member->unknown18b1 = 0;
}
