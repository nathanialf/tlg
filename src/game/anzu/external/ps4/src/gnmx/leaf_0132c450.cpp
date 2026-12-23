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

/* derived names: the types of user data slot FUN_0132c860 tells apart, as bits of a word: a
 * descriptor of the shader's own (0 the shader resources, 1 the samplers, 2 the constant buffers,
 * 4 the unordered views), a word of the stage's table (6 to 8), a call's (10, 13, 24, 26, 27 and
 * 36) and a pointer to a whole table (19, 21 to 23 and 25) */
static const u64 kDescriptorSlots = 0x17;
static const u64 kWordSlots = 0x1c0;
static const u64 kCallSlots = 0x100d002400;
static const u64 kTableSlots = 0x2e80000;

/* by the slot's type, all ones where the type has none: how its slots are grouped; the places in
 * the stage's table (Stage0132a670) of its groups, of the mask of the slots bound and of the mask
 * of the slots set; its kind (userTables' index); and the place of the word it names. The rows are
 * written at build time from the user's executable (docs/DECISIONS.md D18). */
static const SlotLayout0132c860 D_1525740[64] = {
#include "gen/D_1525740.inc"
};
static const u64 D_15257c0[64] = {
#include "gen/D_15257c0.inc"
};
static const u64 D_15259c0[64] = {
#include "gen/D_15259c0.inc"
};
static const u64 D_1525bc0[64] = {
#include "gen/D_1525bc0.inc"
};
static const u32 D_1525dc0[64] = {
#include "gen/D_1525dc0.inc"
};
static const u16 D_1525ec0[64] = {
#include "gen/D_1525ec0.inc"
};

/* derived name: the bit of a table's pointer in the state's words, by the slot's type (the lookup
 * at 0x1526010) */
static inline u32 tableIndex(u32 type)
{
    switch (type) {
    case 21:
        return 1;
    case 22:
        return 2;
    case 23:
        return 4;
    case 25:
        return 3;
    default:
        return 0;
    }
}

/* derived name: the entries made of a shader's user data slots, so that FUN_0132cb90 need not read
 * the slots again: counted first, then written by kind, those in registers before those in the
 * overflow block (a place of 16 and up): descriptors, words, descriptors and words of the overflow
 * block, calls; a table's pointer keeps its register beside its bit */
void FUN_0132c860(Member0132c860 *member, const UserDataSlot0132c860 *slots, u32 count)
{
    member->tablePointers = 0;
    member->overflowTablePointers = 0;
    u32 descriptors = 0;
    u32 words = 0;
    u32 overflowDescriptors = 0;
    u32 overflowWords = 0;
    u32 calls = 0;
    for (u64 i = 0; i != count; ++i) {
        const u8 type = slots[i].type;
        const u8 startRegister = slots[i].startRegister;
        const u64 typeBit = 1ull << type;
        if (typeBit & kDescriptorSlots) {
            if (startRegister >= 16)
                ++overflowDescriptors;
            else
                ++descriptors;
        } else if (typeBit & kWordSlots) {
            if (startRegister >= 16)
                ++overflowWords;
            else
                ++words;
        } else if (typeBit & kCallSlots) {
            ++calls;
        }
    }
    member->descriptorsEnd = descriptors;
    member->wordsEnd = words + member->descriptorsEnd;
    member->overflowDescriptorsEnd = overflowDescriptors + member->wordsEnd;
    member->overflowWordsEnd = overflowWords + member->overflowDescriptorsEnd;
    member->callsEnd = calls + member->overflowWordsEnd;
    u32 descriptor = 0;
    u32 word = member->descriptorsEnd;
    u32 overflowDescriptor = member->wordsEnd;
    u32 overflowWord = member->overflowDescriptorsEnd;
    u32 call = member->overflowWordsEnd;
    for (u64 i = 0; i != count; ++i) {
        const u8 type = slots[i].type;
        const u8 startRegister = slots[i].startRegister;
        const u64 index = slots[i].index;
        const u64 typeBit = 1ull << type;
        const bool overflow = startRegister >= 16;
        if (typeBit & kDescriptorSlots) {
            const SlotLayout0132c860 &layout = D_1525740[type];
            u32 &position = overflow ? overflowDescriptor : descriptor;
            const u32 place = overflow ? startRegister - 16 : startRegister;
            Member0132c860::Entry &entry = member->entries[position++];
            const u8 groupMask = layout.groupSlots - 1;
            const u32 groupSlot = index & groupMask;
            const bool eightDwords = slots[i].sizeLessOne & 1;
            const u32 group = index / layout.groupSlots;
            entry.dwords = eightDwords ? 8 : 4;
            entry.startRegister = place;
            entry.slotMask = 1ull << (index % 64);
            entry.groupOffset = D_15257c0[type] + group * sizeof(Group0132a670);
            entry.maskOffset = D_15259c0[type] + index / 64 * sizeof(u64);
            entry.groupSlot = groupSlot * layout.descriptors;
            entry.groupBit = 1 << (15 - groupSlot);
            entry.slot = index;
            entry.unknown20 = D_1525bc0[type];
            entry.kind = D_1525dc0[type];
            entry.tableSlot = layout.descriptors * index;
        } else if (typeBit & kTableSlots) {
            const u32 table = tableIndex(type);
            u32 &pointers = overflow ? member->overflowTablePointers : member->tablePointers;
            pointers |= 1 << table;
            u8 *registers = !overflow ? member->tableRegisters : member->overflowTableRegisters;
            registers[table] = overflow ? startRegister - 16 : startRegister;
        } else if (typeBit & kWordSlots) {
            u32 &position = overflow ? overflowWord : word;
            Member0132c860::Entry &entry = member->entries[position++];
            entry.word.startRegister = overflow ? startRegister - 16 : startRegister;
            entry.word.offset = D_1525ec0[type];
        } else if (typeBit & kCallSlots) {
            Member0132c860::Entry &entry = member->entries[call++];
            entry.word.offset = type * 2 | overflow;
            entry.word.startRegister = i;
        }
    }
}

/* the calls that write the special slots, by the slot's type times two, one more for a place in the
 * overflow block; 128 entries for the 64 types FUN_0132c860 tests as bits of a word (the next object
 * in the base stands at 0x16c5dc0). The rows are written at build time from the user's executable
 * (docs/DECISIONS.md D18, config/data_schema.base.txt). */
static const SlotWriter0132cb90 D_16c55c0[2 * 64] = {
#include "gen/D_16c55c0.inc"
};

/* by kind: the first word of the kind's slots in the stage's words of the constant engine's memory,
 * and the words of a slot */
static const u16 D_1525f40[5] = {
#include "gen/D_1525f40.inc"
};
static const u16 D_1525f4a[5] = {
#include "gen/D_1525f4a.inc"
};

/* the slots of a mask up to its highest one set, counted in 32 bits (0x132dfa9; the counts that
 * are only stored are cut to 16 bits there, 0x132d381) */
static inline u32 slotsUsed(u64 mask)
{
    const u32 zeros = __lzcnt64(mask);
    return 64 - zeros;
}

/* the same of a two-word mask */
static inline u16 slotsUsed(u64 lowMask, u64 highMask)
{
    const u64 high = __lzcnt64(highMask);
    const u64 low = __lzcnt64(lowMask);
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

/* derived name: a stage's user data written to the graphics buffer: single descriptors, words and
 * the tables' addresses, the rest into the overflow block when the shader has one, then the special
 * slots through the table of calls, then the changed tables dumped from the constant engine's
 * memory into their rings */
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
        const u32 word = *reinterpret_cast<const u32 *>(table + entry.word.offset);
        self->commands->setUserData(stage, entry.word.startRegister, word);
        ++i;
    }
    if (input.tablePointers & 1) {
        const void *userTable = state.userTables[0];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[0], userTable);
        } else {
            if (state.changes & 0x80000000)
                FUN_0132b780(state.resources, 16);
            const u32 *entry = state.rings[0].entry((state.changes & 0x80000000) == 0);
            self->commands->setPointerInUserData(stage, input.tableRegisters[0], entry);
            dumped |= 0x80000000;
            used[0] = slotsUsed(state.resourceMask[0], state.resourceMask[1]);
        }
    }
    if (input.tablePointers & 2) {
        const void *userTable = state.userTables[2];
        if (userTable) {
            self->commands->setPointerInUserData(stage, input.tableRegisters[1], userTable);
        } else {
            if (state.changes & 0x20000000)
                FUN_0132b6d0(state.samplers, 2);
            const u32 *entry = state.rings[2].entry((state.changes & 0x20000000) == 0);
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
            const u32 *entry = state.rings[4].entry((state.changes & 0x08000000) == 0);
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
            const u32 *entry = state.rings[1].entry((state.changes & 0x40000000) == 0);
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
                const u32 *entry = state.rings[3].entry((state.changes & 0x10000000) == 0);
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
            u64 *bound = reinterpret_cast<u64 *>(table + entry.maskOffset);
            *bound |= entry.slotMask;
            ++i;
        }
        while (i != input.overflowWordsEnd) {
            const Member0132c860::Entry &entry = input.entries[i];
            u32 *target = overflow + entry.word.startRegister;
            *target = *reinterpret_cast<const u32 *>(table + entry.word.offset);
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
                *target = state.rings[0].entry((state.changes & 0x80000000) == 0);
                dumped |= 0x80000000;
                used[0] = slotsUsed(state.resourceMask[0], state.resourceMask[1]);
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
                *target = state.rings[2].entry((state.changes & 0x20000000) == 0);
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
                *target = state.rings[4].entry((state.changes & 0x08000000) == 0);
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
                *target = state.rings[1].entry((state.changes & 0x40000000) == 0);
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
                used[3] = slotsUsed(state.vertexBufferMask);
                if (used[3] <= 8) {
                    if (state.changes & 0x10000000)
                        FUN_0132b6d0(state.vertexBuffers, 1);
                    *target = state.vertexBuffers[0].current;
                } else {
                    if (state.changes & 0x10000000)
                        FUN_0132b6d0(state.vertexBuffers, 4);
                    *target = state.rings[3].entry((state.changes & 0x10000000) == 0);
                    dumped |= 0x10000000;
                }
            }
        }
    } else {
        i = input.overflowWordsEnd;
    }
    Record0132c450 record;
    record.stage = stage;
    record.slots = slots;
    record.userData = overflow;
    record.state = &state;
    while (i != input.callsEnd) {
        const Member0132c860::Entry &entry = input.entries[i];
        (self->*D_16c55c0[entry.word.offset])(entry.word.startRegister, &record);
        ++i;
    }
    const u16 stageWords = stage * kStageWords0132a670;
    dumped &= state.changes;
    if (dumped) {
        while (dumped) {
            const u32 kind = __lzcnt32(dumped);
            const u32 others = ~(1 << (31 - kind));
            Ring0130c660 &ring = state.rings[kind];
            const u16 offset = (D_1525f40[kind] + stageWords) * 4;
            const u16 dwords = D_1525f4a[kind] * used[kind];
            const u32 *entry = ring.entry(false);
            self->constants->dumpConstants(entry, offset, dwords);
            ring.last = (ring.last + 1) % ring.count;
            self->unknowne55c |= ring.last == ring.unknown18 || ring.last == ring.halfBehind;
            dumped &= others;
            state.changes &= others;
        }
        self->flagse55d = 1;
    }
}