/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_group0132a670.h"
#include "tlg_game_member01313f00.h"
#include "tlg_types.h"

/* derived names throughout: the setters of the shader resources the constant
 * engine keeps, per stage (the record of FUN_0132c450 and FUN_0132b5d0, its
 * stage tables 0x450 bytes apart in Member01313f00). A table is kept in groups of eight slots; each
 * group's words live in a block of the constant engine's command buffer
 * (CommandBuffer01496a80::allocateConstants) tagged with the group's place in
 * the engine's memory, from the stage's 0x590 words. A group written again
 * after its words were handed out (its bit set and no previous block) is
 * retired to `previous` with its bits and starts a new block (FUN_0132b6d0
 * copies the retired slots forward); a group whose slot is cleared while
 * retired slots remain gets a new block too. The masks say which slots are
 * set; a slot set or cleared that the bound mask holds marks the stage. */

// NONMATCHING: 15/200, 830 of 805 bytes. InstCombine makes 15 - (x & 7) an xor (visitSub, the known
// bits), which the base does not have; with the subtraction put back by hand the entry's order and the
// allocation after it are left: the base makes the stage's bit, the slot and its bit, then the stage's
// table and the group (0x132a699 to 0x132a6cd).
void FUN_0132a670(Member01313f00 *self, u32 stage, u32 index, const u32 *texture) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->shadersDirty |= stageBit;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[stage];
    Group0132a670<Resource0132a670> &block = state.resources[group];
    const u16 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (texture) {
        if (!block.current)
            block.current = self->allocateResources(stage, group);
        block.current[slot].first = reinterpret_cast<const Resource0132a670 *>(texture)->first;
        block.current[slot].second = reinterpret_cast<const Resource0132a670 *>(texture)->second;
        setSlot(state.resources, group, bit);
    } else {
        if (keepSlots(state.resources, group, ~bit) && !block.current)
            block.current = self->allocateResources(stage, group);
    }
    u64 low = index < 64 ? 1ull << index : 0;
    u64 high = index < 64 ? 0 : 1ull << (index - 64);
    if ((state.resourceBound[0] & low) || (state.resourceBound[1] & high))
        self->slotsSet |= stageBit;
    if (texture) {
        state.resourceMask[0] |= low;
        state.resourceMask[1] |= high;
        state.changes |= 0x80000000;
    } else {
        state.resourceMask[0] &= ~low;
        state.resourceMask[1] &= ~high;
    }
}

// NONMATCHING: 15/197, 805 of 808 bytes: as FUN_0132a670
void FUN_0132a9a0(Member01313f00 *self, u32 stage, u32 index, const u32 *buffer) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->shadersDirty |= stageBit;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[stage];
    Group0132a670<Resource0132a670> &block = state.resources[group];
    const u16 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (buffer) {
        if (!block.current)
            block.current = self->allocateResources(stage, group);
        block.current[slot].first = *reinterpret_cast<const Descriptor0132a670 *>(buffer);
        block.current[slot].second = 0;
        setSlot(state.resources, group, bit);
    } else {
        if (keepSlots(state.resources, group, ~bit) && !block.current)
            block.current = self->allocateResources(stage, group);
    }
    u64 low = index < 64 ? 1ull << index : 0;
    u64 high = index < 64 ? 0 : 1ull << (index - 64);
    if ((state.resourceBound[0] & low) || (state.resourceBound[1] & high))
        self->slotsSet |= stageBit;
    if (buffer) {
        state.resourceMask[0] |= low;
        state.resourceMask[1] |= high;
        state.changes |= 0x80000000;
    } else {
        state.resourceMask[0] &= ~low;
        state.resourceMask[1] &= ~high;
    }
}

// NONMATCHING: 78/218, 861 of 889 bytes: as FUN_0132a670; and the stage's bit is set at 0x132b006 by
// a load, an or and a store where this has one instruction
void FUN_0132acd0(Member01313f00 *self, u32 stage, u32 index, const u32 *buffer) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->shadersDirty |= stageBit;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[stage];
    Group0132a670<Descriptor0132a670> &block = state.constantBuffers[group];
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (buffer) {
        if (!block.current)
            block.current = self->allocateConstantBuffers(stage, group);
        block.current[slot] = *reinterpret_cast<const Descriptor0132a670 *>(buffer);
        setSlot(state.constantBuffers, group, bit);
    } else {
        if (keepSlots(state.constantBuffers, group, ~bit) && !block.current)
            block.current = self->allocateConstantBuffers(stage, group);
    }
    u32 mask = 1 << index;
    if (state.constantBufferBound & mask)
        self->slotsSet |= stageBit;
    if (buffer) {
        state.constantBufferMask |= mask;
        state.changes |= 0x8000000;
    } else {
        state.constantBufferMask &= ~mask;
    }
}

// NONMATCHING: 155/164, 689 of 691 bytes: only the entry's 15 - slot, which InstCombine makes an xor
// (visitSub, the known bits; 0x132b069, 0x132b086): with the subtraction put back in the optimised
// module by hand every byte is the base's
void FUN_0132b050(Member01313f00 *self, u32 index, const u32 *view) /* derived name */
{
    self->shadersDirty |= 1;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[0];
    Group0132a670<Descriptor0132a670> &block = state.unordered[group];
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (view) {
        if (!block.current)
            block.current = self->allocateUnordered(group);
        block.current[2 * slot] = reinterpret_cast<const Descriptor0132a670 *>(view)[0];
        block.current[2 * slot + 1] = reinterpret_cast<const Descriptor0132a670 *>(view)[1];
        setSlot(state.unordered, group, bit);
    } else {
        if (keepSlots(state.unordered, group, ~bit) && !block.current)
            block.current = self->allocateUnordered(group);
    }
    u16 mask = 1 << index;
    if (state.unorderedBound & mask)
        self->slotsSet |= 1;
    if (view) {
        state.unorderedMask |= mask;
        state.changes |= 0x40000000;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}

// NONMATCHING: 153/162, 689 of 691 bytes: as FUN_0132b050, equal likewise with the subtraction
void FUN_0132b310(Member01313f00 *self, u32 index, const u32 *view) /* derived name */
{
    self->shadersDirty |= 1;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[0];
    Group0132a670<Descriptor0132a670> &block = state.unordered[group];
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (view) {
        if (!block.current)
            block.current = self->allocateUnordered(group);
        block.current[2 * slot] = *reinterpret_cast<const Descriptor0132a670 *>(view);
        block.current[2 * slot + 1] = 0;
        setSlot(state.unordered, group, bit);
    } else {
        if (keepSlots(state.unordered, group, ~bit) && !block.current)
            block.current = self->allocateUnordered(group);
    }
    u16 mask = 1 << index;
    if (state.unorderedBound & mask)
        self->slotsSet |= 1;
    if (view) {
        state.unorderedMask |= mask;
        state.changes |= 0x40000000;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}
