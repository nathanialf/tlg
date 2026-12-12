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
        const u32 high = static_cast<u32>(address >> 32);
        packet[0] = 0xc0027602;
        packet[1] = reg + 0x240;
        packet[2] = static_cast<u32>(address);
        packet[3] = high;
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
// NONMATCHING: 1328 bytes for 1333 (round 1766C, single unit, 3 compiles and one machine dump): every
// instruction and register is the base's but for two at the block's dwords (takeSpace). The base
// ends the new block's path with `jmp 0x132faf6`, has a block of its own on the quick edge (`mov
// rax, r14`, 0x132faf3) and advances from rax (`lea rax, [rax + r15*4]`); here both paths meet at
// `lea rax, [r14 + r15*4]`. In the base the advance's pointer is joined with the new block (rax) and
// kept apart from the answer (r14); here the coalescer joins the advance's phi with the old
// cursor first (BB#12's `vreg10 = COPY vreg11`, the one copy of the entry block, taken before
// .thread.i's copies) and both phis share r14. Lead: the base's entry block must hold the old
// cursor as a value apart from both phi inputs (two copies used only by the phis: the machine
// sinking pass then splits the quick edge, isWorthBreakingCriticalEdge), which is the room test
// reading the cursor by itself (an inline of its own, loaded as an integer) before the answer is
// read. Landed this round: the address's high word made before the packet's stores (the register
// C's copy, cookbook 1766C-1), the answer and the callback's block as void *, the out value
// declared at the method's top (the two `xor r14d, r14d`), the count a 16-bit parameter (`cmp
// r15d, eax`).
// Round 1770C, 2 compiles on that lead, both refuted: the room read by an inline of its own into
// a local before the answer is read (1328 bytes, the same two instructions: the order of the two
// reads of the cursor leaves the entry block's values as they were); the room tested first and
// the answer read on the quick path only (`else space = unknown20`: 1316 bytes, the cursor in
// rax and the answer no longer r14 from the entry: further off). Not tried: the old cursor read
// again on the slow path (live out past the phis).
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
        u32 *table = static_cast<u32 *>(member->takeSpace(offsets->dwords));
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
