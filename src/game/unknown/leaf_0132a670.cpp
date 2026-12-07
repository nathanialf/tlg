/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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

// NONMATCHING: the slot shift is `xor ecx, 15` where the base has `mov ecx, 15; sub ecx, slot` (InstCombineAddSub.cpp:1578 folds 15 - (x & 7) when the 7 is known), and the register assignment that follows
void FUN_0132a670(Member01313f00 *self, u32 stage, u32 index,
                  const Resource0132a670 *texture) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->shadersDirty |= stageBit;
    u16 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[stage];
    Group0132a670<Resource0132a670> &block = state.resources[group];
    block.retire(bit);
    if (texture) {
        if (!block.current)
            block.current = self->allocateResources(stage, group);
        block.current[slot].first = texture->first;
        block.current[slot].second = texture->second;
        block.set(bit);
    } else {
        if (block.keep(~bit) && !block.current)
            block.current = self->allocateResources(stage, group);
    }
    u64 low = index < 64 ? 1ull << index : 0;
    u64 high = index < 64 ? 0 : 1ull << (index - 64);
    if ((state.resourceBound[0] & low) || (state.resourceBound[1] & high))
        self->slotsSet |= stageBit;
    if (texture) {
        state.resourceMask[0] |= low;
        state.resourceMask[1] |= high;
        state.changes |= 0x80;
    } else {
        state.resourceMask[0] &= ~low;
        state.resourceMask[1] &= ~high;
    }
}

// NONMATCHING: as FUN_0132a670 (`xor ecx, 15` for the base's `sub`), the assignment after it
void FUN_0132a9a0(Member01313f00 *self, u32 stage, u32 index,
                  const Descriptor0132a670 *buffer) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->shadersDirty |= stageBit;
    u16 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[stage];
    Group0132a670<Resource0132a670> &block = state.resources[group];
    block.retire(bit);
    if (buffer) {
        if (!block.current)
            block.current = self->allocateResources(stage, group);
        block.current[slot].first = *buffer;
        block.current[slot].second = 0;
        block.set(bit);
    } else {
        if (block.keep(~bit) && !block.current)
            block.current = self->allocateResources(stage, group);
    }
    u64 low = index < 64 ? 1ull << index : 0;
    u64 high = index < 64 ? 0 : 1ull << (index - 64);
    if ((state.resourceBound[0] & low) || (state.resourceBound[1] & high))
        self->slotsSet |= stageBit;
    if (buffer) {
        state.resourceMask[0] |= low;
        state.resourceMask[1] |= high;
        state.changes |= 0x80;
    } else {
        state.resourceMask[0] &= ~low;
        state.resourceMask[1] &= ~high;
    }
}

// NONMATCHING: as FUN_0132a670 (`xor ecx, 15` for the base's `sub`), the assignment after it
void FUN_0132acd0(Member01313f00 *self, u32 stage, u32 index,
                  const Buffer0132acd0 *buffer) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->shadersDirty |= stageBit;
    u32 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[stage];
    Group0132a670<Descriptor0132a670> &block = state.constantBuffers[group];
    block.retire(bit);
    if (buffer) {
        if (!block.current)
            block.current = self->allocateConstantBuffers(stage, group);
        block.current[slot] = *reinterpret_cast<const Descriptor0132a670 *>(buffer->regs);
        block.set(bit);
    } else {
        if (block.keep(~bit) && !block.current)
            block.current = self->allocateConstantBuffers(stage, group);
    }
    u32 mask = 1 << index;
    if (state.constantBufferBound & mask)
        self->slotsSet |= stageBit;
    if (buffer) {
        state.constantBufferMask |= mask;
        state.changes |= 8;
    } else {
        state.constantBufferMask &= ~mask;
    }
}

// NONMATCHING: the group's registers from the entry on (the base forms the shift with `sub` as its siblings) and the tail's `movzx eax, ax` before the mask's or
void FUN_0132b050(Member01313f00 *self, u32 index,
                  const Descriptor0132a670 *view) /* derived name */
{
    self->shadersDirty |= 1;
    u32 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[0];
    Group0132a670<Descriptor0132a670> &block = state.unordered[group];
    block.retire(bit);
    if (view) {
        if (!block.current)
            block.current = self->allocateUnordered(group);
        block.current[2 * slot] = view[0];
        block.current[2 * slot + 1] = view[1];
        block.set(bit);
    } else {
        if (block.keep(~bit) && !block.current)
            block.current = self->allocateUnordered(group);
    }
    u16 mask = 1 << index;
    if (state.unorderedBound & mask)
        self->slotsSet |= 1;
    if (view) {
        state.unorderedMask |= mask;
        state.changes |= 0x40;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}

// NONMATCHING: as FUN_0132b050
void FUN_0132b310(Member01313f00 *self, u32 index,
                  const Descriptor0132a670 *view) /* derived name */
{
    self->shadersDirty |= 1;
    u32 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stageTables[0];
    Group0132a670<Descriptor0132a670> &block = state.unordered[group];
    block.retire(bit);
    if (view) {
        if (!block.current)
            block.current = self->allocateUnordered(group);
        block.current[2 * slot] = *view;
        block.current[2 * slot + 1] = 0;
        block.set(bit);
    } else {
        if (block.keep(~bit) && !block.current)
            block.current = self->allocateUnordered(group);
    }
    u16 mask = 1 << index;
    if (state.unorderedBound & mask)
        self->slotsSet |= 1;
    if (view) {
        state.unorderedMask |= mask;
        state.changes |= 0x40;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}
