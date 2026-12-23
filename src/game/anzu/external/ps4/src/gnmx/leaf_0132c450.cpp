/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_group0132a670.h"
#include "tlg_game_member01313f00.h"
#include "tlg_types.h"

/* derived names: the calls of a stage's special user data slots, entries of the table of member
 * functions at 0x16c55c0 (called by FUN_0132cb90 at 0x132e0f4, the entry the slot's type times two,
 * one more when its place is in the overflow block: entries 20, 26, 27, 48, 49, 52, 53, 54 and 72).
 * Each writes one value for the slot of the record its first argument indexes: an even entry into
 * the stage's user data registers (the packets are the command buffer's, written in
 * command_buffer.cpp and inlined by the link), an odd one into the overflow block, at the slot's
 * register less 16. */

/* entry 20: the stage's own words, the slot's size of dwords */
void Member01313f00::FUN_0132c370(u32 index, Record0132c450 *record)
{
    const UserDataSlot0132c860 &slot = record->slots[index];
    commands->setUserDataRegion(record->stage, slot.startRegister, record->state->constants,
                                slot.sizeLessOne + 1);
}

/* entry 26: four times the product of the 16-bit values at +0xe560 and +0xe562 */
void Member01313f00::FUN_0132c450(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    commands->setUserData(record->stage, slot, unknowne560 * unknowne562 * 4);
}

/* entry 27: the same, in the overflow block */
void Member01313f00::FUN_0132c500(u32 index, Record0132c450 *record)
{
    u32 *target = &record->userData[record->slots[index].startRegister - 16u];
    *target = unknowne560 * unknowne562 * 4;
}

/* entry 54: the overflow block itself, when there is one; the slot is read first, as in the
 * entries around it (`mov eax, esi` at 0x132c54f stands above the test of the block) */
void Member01313f00::FUN_0132c540(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    u32 *userData = record->userData;
    if (userData)
        commands->setPointerInUserData(record->stage, slot, userData);
}

/* entry 52: the pointer at +0xe488 */
void Member01313f00::FUN_0132c5e0(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    commands->setPointerInUserData(record->stage, slot, unknowne488);
}

/* entry 53: the same, in the overflow block */
void Member01313f00::FUN_0132c680(u32 index, Record0132c450 *record)
{
    const UserDataSlot0132c860 *slot = &record->slots[index];
    u32 *words = record->userData;
    void *value = unknowne488;
    u32 position = slot->startRegister - 16u;
    *reinterpret_cast<void **>(&words[position]) = value;
}

/* entry 72: the pointer at +0xe578 */
void Member01313f00::FUN_0132c6b0(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    commands->setPointerInUserData(record->stage, slot, unknowne578);
}

/* entry 48: the group at +0xe3e8 brought forward, then its block's address */
void Member01313f00::FUN_0132c750(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    FUN_0132b6d0(&blocke3e8, 1);
    commands->setPointerInUserData(record->stage, slot, blocke3e8.current);
}

/* entry 49: the same, in the overflow block */
void Member01313f00::FUN_0132c800(u32 index, Record0132c450 *record)
{
    void **target =
        reinterpret_cast<void **>(&record->userData[record->slots[index].startRegister - 16u]);
    FUN_0132b6d0(&blocke3e8, 1);
    *target = blocke3e8.current;
    unknowne55f = true;
}

/* derived names: the calls that write the special slots, by the slot's type times two, one more for
 * a place in the overflow block; for the 64 types FUN_0132c860 tests as bits of a word (the next
 * object in the base stands at 0x16c5dc0, 128 entries on) */
typedef void (Member01313f00::*SlotWriter0132cb90)(u32 index, Record0132c450 *record);
static const SlotWriter0132cb90 D_16c55c0[2 * 64] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    &Member01313f00::FUN_0132c370,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    &Member01313f00::FUN_0132c450,
    &Member01313f00::FUN_0132c500,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    &Member01313f00::FUN_0132c750,
    &Member01313f00::FUN_0132c800,
    nullptr,
    nullptr,
    &Member01313f00::FUN_0132c5e0,
    &Member01313f00::FUN_0132c680,
    &Member01313f00::FUN_0132c540,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    &Member01313f00::FUN_0132c6b0,
};

/* by kind: the first word of the kind's slots in the stage's words of the constant engine's memory,
 * and the words of a slot */
static const u16 D_1525f40[5] = {0, 1024, 1152, 1216, 1344};
static const u16 D_1525f4a[5] = {8, 8, 4, 4, 4};

/* the slots of a mask up to its highest one set */
static inline u16 slotsUsed(u64 mask)
{
    const u16 zeros = __lzcnt64(mask);
    return 64 - zeros;
}

/* the same of a two-word mask */
static inline u16 slotsUsed(const u64 *mask)
{
    const u64 high = __lzcnt64(mask[1]);
    const u64 low = __lzcnt64(mask[0]);
    const u16 zeros = high == 64 ? 64 + low : high;
    return 128 - zeros;
}

/* where a descriptor of the shader's stands: in the table given whole for its kind, or in its
 * group's block, the retired one while the slot was not set again */
static inline const u32 *descriptor(const Stage0132a670 &state, const Member0132c860::Entry &entry)
{
    const Descriptor0132a670 *table =
        static_cast<const Descriptor0132a670 *>(state.userTables[entry.kind]);
    if (table)
        return reinterpret_cast<const u32 *>(table + entry.tableSlot);
    const Group0132a670 &group = *reinterpret_cast<const Group0132a670 *>(
        reinterpret_cast<const u8 *>(&state) + entry.groupOffset);
    const Descriptor0132a670 *block = group.bits & entry.groupBit ? group.current : group.previous;
    return reinterpret_cast<const u32 *>(block + entry.groupSlot);
}

/* derived name: words of the constant engine's memory from a byte offset dumped to an address
 * (the packet 0xc0038300); a region past the 48 KiB dumps nothing */
static inline void dumpConstants(CommandBuffer01496a80 *commands, const void *target, u32 offset,
                                 u32 dwords)
{
    const u64 address = reinterpret_cast<u64>(target);
    const u64 bytes = dwords * sizeof(u32);
    if (offset >= 0xc000 || bytes > 0xc000 || offset + bytes > 0xc000)
        dwords = 0;
    if (commands->remaining() < 5 && !commands->reserve(commands, 5, commands->userData))
        return;
    u32 *packet = commands->cursor;
    packet[0] = 0xc0038300;
    packet[1] = offset;
    packet[2] = dwords & 0x7fff;
    packet[3] = static_cast<u32>(address) & 0xfffffffc;
    packet[4] = static_cast<u32>(address >> 32);
    commands->cursor += 5;
}

/* derived name: a stage's user data written to the graphics buffer: single descriptors, words and
 * the tables' addresses, the rest into the overflow block when the shader has one, then the special
 * slots through the table of calls, then the changed tables dumped from the constant engine's
 * memory into their rings */
// NONMATCHING: 6207 bytes of 6043, 1268 of 1350 instructions aligned: registers and frame slots from loop 1 on
void FUN_0132cb90(Member01313f00 *self, u32 stage)
{
    const u8 stageBit = 1 << stage;
    Stage0132a670 &state = self->stageTables[stage];
    const UserDataSlot0132c860 *slots = state.userData;
    const u32 overflowDwords = state.userDataEnd;
    u32 *overflow = 0;
    if (overflowDwords && (self->slotsSet & stageBit)) {
        state.overflow = static_cast<u32 *>(
            self->commands->allocateFromCommandBuffer(overflowDwords * sizeof(u32), 4));
        self->slotsSet &= ~(1 << stage);
        state.resourceBound[0] = 0;
        state.resourceBound[1] = 0;
        state.samplerBound = 0;
        state.constantBufferBound = 0;
        state.unorderedBound = 0;
        self->unknowne55f = 0;
        overflow = state.overflow;
    }
    const Member0132c860 &input = *state.state;
    u8 *table = reinterpret_cast<u8 *>(&state);
    u16 used[5];
    u32 dumped = 0;
    u32 i = 0;
    while (i != input.descriptorsEnd) {
        const Member0132c860::Entry &entry = input.entries[i];
        const u32 *source = descriptor(state, entry);
        self->commands->setUserDataRegion(stage, entry.startRegister, source, entry.dwords);
        ++i;
    }
    while (i != input.wordsEnd) {
        const Member0132c860::Entry &entry = input.entries[i];
        const u32 *word = reinterpret_cast<const u32 *>(table + entry.word.offset);
        self->commands->setUserData(stage, entry.word.startRegister, *word);
        ++i;
    }
    if (input.tablePointers & 1) {
        const void *userTable = state.userTables[0];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[0], userTable);
        } else {
            if (state.changes & 0x80000000)
                FUN_0132b780(state.resources, 16);
            const u32 *entry = state.rings[0].entry((state.changes & 0x80000000) != 0);
            self->commands->setPointerInUserData(stage, input.tableRegisters[0], entry);
            dumped |= 0x80000000;
            used[0] = slotsUsed(state.resourceMask);
        }
    }
    if (input.tablePointers & 2) {
        const void *userTable = state.userTables[2];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[1], userTable);
        } else {
            if (state.changes & 0x20000000)
                FUN_0132b6d0(state.samplers, 2);
            const u32 *entry = state.rings[2].entry((state.changes & 0x20000000) != 0);
            self->commands->setPointerInUserData(stage, input.tableRegisters[1], entry);
            dumped |= 0x20000000;
            used[2] = slotsUsed(state.samplerMask);
        }
    }
    if (input.tablePointers & 4) {
        const void *userTable = state.userTables[4];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[2], userTable);
        } else {
            if (state.changes & 0x08000000)
                FUN_0132b6d0(state.constantBuffers, 3);
            const u32 *entry = state.rings[4].entry((state.changes & 0x08000000) != 0);
            self->commands->setPointerInUserData(stage, input.tableRegisters[2], entry);
            dumped |= 0x08000000;
            used[4] = slotsUsed(state.constantBufferMask);
        }
    }
    if (input.tablePointers & 8) {
        const void *userTable = state.userTables[1];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[3], userTable);
        } else {
            if (state.changes & 0x40000000)
                FUN_0132b780(state.unordered, 2);
            const u32 *entry = state.rings[1].entry((state.changes & 0x40000000) != 0);
            self->commands->setPointerInUserData(stage, input.tableRegisters[3], entry);
            dumped |= 0x40000000;
            used[1] = slotsUsed(state.unorderedMask);
        }
    }
    if (input.tablePointers & 16) {
        const void *userTable = state.userTables[3];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[4], userTable);
        } else {
            used[3] = 64 - __lzcnt64(state.vertexBufferMask);
            if (used[3] <= 8) {
                if (state.changes & 0x10000000)
                    FUN_0132b6d0(state.vertexBuffers, 1);
                self->commands->setPointerInUserData(stage, input.tableRegisters[4],
                                                     state.vertexBuffers[0].current);
            } else {
                if (state.changes & 0x10000000)
                    FUN_0132b6d0(state.vertexBuffers, 4);
                const u32 *entry = state.rings[3].entry((state.changes & 0x10000000) != 0);
                self->commands->setPointerInUserData(stage, input.tableRegisters[4], entry);
                dumped |= 0x10000000;
            }
        }
    }
    if (overflow) {
        while (i != input.overflowDescriptorsEnd) {
            const Member0132c860::Entry &entry = input.entries[i];
            const Descriptor0132a670 *source =
                reinterpret_cast<const Descriptor0132a670 *>(descriptor(state, entry));
            Descriptor0132a670 *target =
                reinterpret_cast<Descriptor0132a670 *>(overflow + entry.startRegister);
            target[0] = source[0];
            if (entry.dwords == 8)
                target[1] = source[1];
            *reinterpret_cast<u64 *>(table + entry.maskOffset) |= entry.slotMask;
            ++i;
        }
        while (i != input.overflowWordsEnd) {
            const Member0132c860::Entry &entry = input.entries[i];
            overflow[entry.word.startRegister] =
                *reinterpret_cast<const u32 *>(table + entry.word.offset);
            ++i;
        }
        if (input.overflowTablePointers & 1) {
            const void *userTable = state.userTables[0];
            if (userTable) {
                *reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[0]]) =
                    userTable;
            } else {
                if (state.changes & 0x80000000)
                    FUN_0132b780(state.resources, 16);
                state.resourceBound[0] = state.resourceMask[0];
                state.resourceBound[1] = state.resourceMask[1];
                const void **target =
                    reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[0]]);
                *target = state.rings[0].entry((state.changes & 0x80000000) != 0);
                dumped |= 0x80000000;
                used[0] = slotsUsed(state.resourceMask);
            }
        }
        if (input.overflowTablePointers & 2) {
            const void *userTable = state.userTables[2];
            if (userTable) {
                *reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[1]]) =
                    userTable;
            } else {
                if (state.changes & 0x20000000)
                    FUN_0132b6d0(state.samplers, 2);
                state.samplerBound = state.samplerMask;
                const void **target =
                    reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[1]]);
                *target = state.rings[2].entry((state.changes & 0x20000000) != 0);
                dumped |= 0x20000000;
                used[2] = slotsUsed(state.samplerMask);
            }
        }
        if (input.overflowTablePointers & 4) {
            const void *userTable = state.userTables[4];
            if (userTable) {
                *reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[2]]) =
                    userTable;
            } else {
                if (state.changes & 0x08000000)
                    FUN_0132b6d0(state.constantBuffers, 3);
                state.constantBufferBound = state.constantBufferMask;
                const void **target =
                    reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[2]]);
                *target = state.rings[4].entry((state.changes & 0x08000000) != 0);
                dumped |= 0x08000000;
                used[4] = slotsUsed(state.constantBufferMask);
            }
        }
        if (input.overflowTablePointers & 8) {
            const void *userTable = state.userTables[1];
            if (userTable) {
                *reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[3]]) =
                    userTable;
            } else {
                if (state.changes & 0x40000000)
                    FUN_0132b780(state.unordered, 2);
                state.unorderedBound = state.unorderedMask;
                const void **target =
                    reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[3]]);
                *target = state.rings[1].entry((state.changes & 0x40000000) != 0);
                dumped |= 0x40000000;
                used[1] = slotsUsed(state.unorderedMask);
            }
        }
        if (input.overflowTablePointers & 16) {
            const void *userTable = state.userTables[3];
            if (userTable) {
                *reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[4]]) =
                    userTable;
            } else {
                const void **target =
                    reinterpret_cast<const void **>(&overflow[input.overflowTableRegisters[4]]);
                used[3] = 64 - __lzcnt64(state.vertexBufferMask);
                const u32 changed = state.changes & 0x10000000;
                if (used[3] <= 8) {
                    if (changed)
                        FUN_0132b6d0(state.vertexBuffers, 1);
                    *target = state.vertexBuffers[0].current;
                } else {
                    if (changed)
                        FUN_0132b6d0(state.vertexBuffers, 4);
                    *target = state.rings[3].entry((state.changes & 0x10000000) != 0);
                    dumped |= 0x10000000;
                }
            }
        }
    } else {
        i = input.overflowWordsEnd;
    }
    Record0132c450 record;
    record.slots = slots;
    record.stage = stage;
    record.state = &state;
    record.userData = overflow;
    while (i != input.callsEnd) {
        const Member0132c860::Entry &entry = input.entries[i];
        (self->*D_16c55c0[entry.word.offset])(entry.word.startRegister, &record);
        ++i;
    }
    dumped &= state.changes;
    if (dumped) {
        const u16 stageWords = stage * kStageWords0132a670;
        while (dumped) {
            const u32 kind = __lzcnt32(dumped);
            const u32 others = ~(1 << (31 - kind));
            Ring0130c660 &ring = state.rings[kind];
            const u16 offset = (D_1525f40[kind] + stageWords) * 4;
            const u16 dwords = D_1525f4a[kind] * used[kind];
            dumpConstants(self->constants, ring.entry(true), offset, dwords);
            ring.last = (ring.last + 1) % ring.count;
            self->unknowne55c |= ring.last == ring.unknown18 || ring.last == ring.halfBehind;
            dumped &= others;
            state.changes &= others;
        }
        self->flagse55d = 1;
    }
}