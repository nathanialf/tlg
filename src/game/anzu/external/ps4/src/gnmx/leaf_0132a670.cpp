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

void FUN_0132a670(Member01313f00 *self, u32 stage, u32 index, const u32 *texture) /* derived name */
{
    const Descriptor0132a670 *source = reinterpret_cast<const Descriptor0132a670 *>(texture);
    const u32 stageBit = 1 << stage;
    const u16 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    Stage0132a670 &state = self->stageTables[stage];
    self->shadersDirty |= stageBit;
    const u32 group = index >> 3;
    if (!state.resources[group].previous && (state.resources[group].bits & bit)) {
        state.resources[group].previousBits = state.resources[group].bits;
        state.resources[group].previous = state.resources[group].current;
        state.resources[group].current = 0;
        state.resources[group].bits = 0;
    }
    Group0132a670 &block = state.resources[group];
    if (source) {
        if (!block.current)
            block.current = self->allocateResources(stage, group);
        block.current[2 * slot] = source[0];
        block.current[2 * slot + 1] = source[1];
        setSlot(state.resources, group, bit);
    } else {
        if (keepSlots(state.resources, group, ~bit) && !block.current)
            block.current = self->allocateResources(stage, group);
    }
    u64 high = 0;
    u64 low = 0;
    if (index < 64)
        low = 1ull << index;
    else
        high = 1ull << (index - 64);
    if ((state.resourceBound[0] & low) || (state.resourceBound[1] & high))
        self->slotsSet |= stageBit;
    if (source) {
        state.resourceMask[0] |= low;
        state.resourceMask[1] |= high;
        state.changes |= 0x80000000;
    } else {
        state.resourceMask[0] &= ~low;
        state.resourceMask[1] &= ~high;
    }
}

void FUN_0132a9a0(Member01313f00 *self, u32 stage, u32 index, const u32 *buffer) /* derived name */
{
    const Descriptor0132a670 *source = reinterpret_cast<const Descriptor0132a670 *>(buffer);
    const u32 stageBit = 1 << stage;
    const u16 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    Stage0132a670 &state = self->stageTables[stage];
    self->shadersDirty |= stageBit;
    const u32 group = index >> 3;
    if (!state.resources[group].previous && (state.resources[group].bits & bit)) {
        state.resources[group].previousBits = state.resources[group].bits;
        state.resources[group].previous = state.resources[group].current;
        state.resources[group].current = 0;
        state.resources[group].bits = 0;
    }
    Group0132a670 &block = state.resources[group];
    if (source) {
        if (!block.current)
            block.current = self->allocateResources(stage, group);
        block.current[2 * slot] = *source;
        block.current[2 * slot + 1] = 0;
        setSlot(state.resources, group, bit);
    } else {
        if (keepSlots(state.resources, group, ~bit) && !block.current)
            block.current = self->allocateResources(stage, group);
    }
    u64 high = 0;
    u64 low = 0;
    if (index < 64)
        low = 1ull << index;
    else
        high = 1ull << (index - 64);
    if ((state.resourceBound[0] & low) || (state.resourceBound[1] & high))
        self->slotsSet |= stageBit;
    if (source) {
        state.resourceMask[0] |= low;
        state.resourceMask[1] |= high;
        state.changes |= 0x80000000;
    } else {
        state.resourceMask[0] &= ~low;
        state.resourceMask[1] &= ~high;
    }
}

void FUN_0132acd0(Member01313f00 *self, u32 stage, u32 index, const u32 *buffer) /* derived name */
{
    const Descriptor0132a670 *source = reinterpret_cast<const Descriptor0132a670 *>(buffer);
    const u32 stageBit = 1 << stage;
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    Stage0132a670 &state = self->stageTables[stage];
    self->shadersDirty |= stageBit;
    const u32 group = index >> 3;
    if (!state.constantBuffers[group].previous && (state.constantBuffers[group].bits & bit)) {
        state.constantBuffers[group].previousBits = state.constantBuffers[group].bits;
        state.constantBuffers[group].previous = state.constantBuffers[group].current;
        state.constantBuffers[group].current = 0;
        state.constantBuffers[group].bits = 0;
    }
    Group0132a670 &block = state.constantBuffers[group];
    if (source) {
        if (!block.current)
            block.current = self->allocateConstantBuffers(stage, group);
        block.current[slot] = *source;
        setSlot(state.constantBuffers, group, bit);
    } else {
        const u16 others = ~(1 << (15 - slot));
        if (keepSlots(state.constantBuffers, group, others) && !block.current)
            block.current = self->allocateConstantBuffers(stage, group);
    }
    u32 mask = 1 << index;
    if (state.constantBufferBound & mask)
        self->slotsSet |= stageBit;
    if (source) {
        state.constantBufferMask |= mask;
        state.changes |= 0x8000000;
    } else {
        state.constantBufferMask &= ~mask;
    }
}

void FUN_0132b050(Member01313f00 *self, u32 index, const u32 *view) /* derived name */
{
    const Descriptor0132a670 *source = reinterpret_cast<const Descriptor0132a670 *>(view);
    self->shadersDirty |= 1;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[0];
    Group0132a670 &block = state.unordered[group];
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (source) {
        if (!block.current)
            block.current = self->allocateUnordered(group);
        block.current[2 * slot] = source[0];
        block.current[2 * slot + 1] = source[1];
        setSlot(state.unordered, group, bit);
    } else {
        if (keepSlots(state.unordered, group, ~bit) && !block.current)
            block.current = self->allocateUnordered(group);
    }
    u16 mask = 1 << index;
    if (state.unorderedBound & mask)
        self->slotsSet |= 1;
    if (source) {
        state.unorderedMask |= mask;
        state.changes |= 0x40000000;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}

void FUN_0132b310(Member01313f00 *self, u32 index, const u32 *view) /* derived name */
{
    const Descriptor0132a670 *source = reinterpret_cast<const Descriptor0132a670 *>(view);
    self->shadersDirty |= 1;
    const u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[0];
    Group0132a670 &block = state.unordered[group];
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    retireGroup(block, bit);
    if (source) {
        if (!block.current)
            block.current = self->allocateUnordered(group);
        block.current[2 * slot] = *source;
        block.current[2 * slot + 1] = 0;
        setSlot(state.unordered, group, bit);
    } else {
        if (keepSlots(state.unordered, group, ~bit) && !block.current)
            block.current = self->allocateUnordered(group);
    }
    u16 mask = 1 << index;
    if (state.unorderedBound & mask)
        self->slotsSet |= 1;
    if (source) {
        state.unorderedMask |= mask;
        state.changes |= 0x40000000;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}

/* derived name: a sampler set in a stage's slot: its four words copied into
 * the group's block, the slot marked set, the stage marked when the slot is
 * bound; for a null one the slot cleared, as the setters above do. The base
 * holds it at no address: the link took it into FUN_0131cdb0 (0x131d070 to
 * 0x131d2b7), its one caller, whose sampler is never null: the test and the
 * other arm are gone there (the block's address, made at 0x131d130, is what
 * the test leaves). The vertex buffers' setter, in line in FUN_013143e0,
 * shows both arms (0x1318f81, 0x13190c0). The sampler is tested as the
 * descriptor it is copied as: the slot's mask is widened once for each use
 * (0x131d26a, 0x131d288), as where both arms stay (FUN_0132b050). The stage
 * is marked and the group made before the slot's bit, as in FUN_0132b050. */
void Member01313f00::setSampler(u32 stage, u32 index, const u32 *sampler)
{
    const Descriptor0132a670 *source = reinterpret_cast<const Descriptor0132a670 *>(sampler);
    const u32 stageBit = 1 << stage;
    shadersDirty |= stageBit;
    const u32 group = index >> 3;
    Stage0132a670 &state = stageTables[stage];
    const u32 slot = index & 7;
    const u16 bit = 1 << (15 - slot);
    if (!state.samplers[group].previous && (state.samplers[group].bits & bit)) {
        state.samplers[group].previousBits = state.samplers[group].bits;
        state.samplers[group].previous = state.samplers[group].current;
        state.samplers[group].current = 0;
        state.samplers[group].bits = 0;
    }
    Group0132a670 &block = state.samplers[group];
    if (source) {
        if (!block.current)
            block.current = allocateSamplers(stage, group);
        block.current[slot] = *source;
        setSlot(state.samplers, group, bit);
    } else {
        if (keepSlots(state.samplers, group, ~bit) && !block.current)
            block.current = allocateSamplers(stage, group);
    }
    u16 mask = 1 << index;
    if (state.samplerBound & mask)
        slotsSet |= stageBit;
    if (source) {
        state.samplerMask |= mask;
        state.changes |= 0x20000000;
    } else {
        state.samplerMask &= ~u64(mask);
    }
}

/* derived name: the stage's own words, up to 16, the highest first through a falling switch (the
 * count's jump table 0x155cd58), then their count whatever it is; the stage is marked changed */
void FUN_0132b5d0(Member01313f00 *self, u32 stage, const u32 *values, int count)
{
    Stage0132a670 &state = self->stageTables[stage];
    u32 *constants = state.constants;
    self->shadersDirty |= 1 << stage;
    switch (count) {
    case 16:
        constants[15] = values[15];
        // fall through
    case 15:
        constants[14] = values[14];
        // fall through
    case 14:
        constants[13] = values[13];
        // fall through
    case 13:
        constants[12] = values[12];
        // fall through
    case 12:
        constants[11] = values[11];
        // fall through
    case 11:
        constants[10] = values[10];
        // fall through
    case 10:
        constants[9] = values[9];
        // fall through
    case 9:
        constants[8] = values[8];
        // fall through
    case 8:
        constants[7] = values[7];
        // fall through
    case 7:
        constants[6] = values[6];
        // fall through
    case 6:
        constants[5] = values[5];
        // fall through
    case 5:
        constants[4] = values[4];
        // fall through
    case 4:
        constants[3] = values[3];
        // fall through
    case 3:
        constants[2] = values[2];
        // fall through
    case 2:
        constants[1] = values[1];
        // fall through
    case 1:
        constants[0] = values[0];
    }
    state.constantCount = count;
}
