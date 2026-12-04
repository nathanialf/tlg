/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_commandbuffer.h"
#include "tlg_types.h"

/* derived names throughout: the setters of the shader resources the constant
 * engine keeps, per stage (the record of FUN_0132c450 and FUN_0132b5d0, its
 * stages 0x450 bytes apart). A table is kept in groups of eight slots; each
 * group's words live in a block of the constant engine's command buffer
 * (CommandBuffer01496a80::allocateConstants) tagged with the group's place in
 * the engine's memory, from the stage's 0x590 words. A group written again
 * after its words were handed out (its bit set and no previous block) is
 * retired to `previous` with its bits and starts a new block (FUN_0132b6d0
 * copies the retired slots forward); a group whose slot is cleared while
 * retired slots remain gets a new block too. The masks say which slots are
 * set; a slot set or cleared that the bound mask holds marks the stage. */

/* 16 bytes of a resource descriptor, copied as one 128-bit value (`mov rax,
 * [src]; mov rdx, [src+8]`, the high half stored first) */
typedef unsigned __int128 Descriptor0132a670; /* derived name */

/* a texture's 32 bytes, or a buffer's 16 and 16 zero bytes */
struct Resource0132a670 { /* derived name */
    Descriptor0132a670 first;
    Descriptor0132a670 second;
};

template <class T> struct Group0132a670 { /* derived name */
    u16 bits;                             /* +0x0: the slots set, bit 15 the group's first */
    u16 previousBits;                     /* +0x2 */
    u8 pad4[4];
    T *current;  /* +0x8 */
    T *previous; /* +0x10 */

    void set(u16 bit)
    {
        bits |= bit;
    }

    /* keeps the slots of the mask; whether retired slots remain */
    bool keep(u16 mask)
    {
        bits &= mask;
        previousBits &= mask;
        return previousBits != 0;
    }

    void retire(u16 bit)
    {
        if (!previous && (bits & bit)) {
            previousBits = bits;
            previous = current;
            current = 0;
            bits = 0;
        }
    }
};

struct Stage0132a670 { /* derived name */
    u8 pad0[0x8];
    Group0132a670<Resource0132a670> resources[16]; /* +0x8 */
    u8 pad188[0x30];
    Group0132a670<Descriptor0132a670> samplers[3]; /* +0x1b8 */
    u8 pad200[0x60];
    Group0132a670<Descriptor0132a670> unordered[2]; /* +0x260 */
    u8 pad290[0xf8];
    u64 resourceMask[2];  /* +0x388 */
    u64 resourceBound[2]; /* +0x398 */
    u8 pad3a8[0x10];
    u64 samplerMask;    /* +0x3b8 */
    u64 samplerBound;   /* +0x3c0 */
    u64 unorderedMask;  /* +0x3c8 */
    u64 unorderedBound; /* +0x3d0 */
    u8 pad3d8[0x77];
    u8 changes; /* +0x44f */
};

/* a stage's words in the constant engine's memory */
static const u32 kStageWords0132a670 = 0x590; /* derived name */

struct Object0132a670 {               /* derived name */
    void *commands;                   /* +0x0 */
    CommandBuffer01496a80 *constants; /* +0x8 */
    u8 pad10[0x10];
    Stage0132a670 stages[8]; /* +0x20 */
    u8 pad22a0[0xe565 - 0x22a0];
    u8 boundChanged; /* +0xe565: a bit per stage */
    u8 changed;      /* +0xe566: a bit per stage */

    /* a group of eight resource slots: 64 words */
    Resource0132a670 *allocateResources(u32 stage, u32 group)
    {
        return reinterpret_cast<Resource0132a670 *>(
            constants->allocateConstants((stage * kStageWords0132a670 + group * 64) * 4, 64));
    }

    /* a group of eight sampler slots, four in the third: 32 or 16 words */
    Descriptor0132a670 *allocateSamplers(u32 stage, u32 group)
    {
        u32 words = group == 2 ? 16 : 32;
        return reinterpret_cast<Descriptor0132a670 *>(constants->allocateConstants(
            (stage * kStageWords0132a670 + 0x540 + group * 32) * 4, words));
    }

    /* a group of eight unordered slots of the first stage, two descriptors each */
    Descriptor0132a670 *allocateUnordered(u32 group)
    {
        return reinterpret_cast<Descriptor0132a670 *>(
            constants->allocateConstants((0x400 + group * 64) * 4, 64));
    }
};

// NONMATCHING: the slot shift is `xor ecx, 15` where the base has `mov ecx, 15; sub ecx, slot` (InstCombineAddSub.cpp:1578 folds 15 - (x & 7) when the 7 is known), and the register assignment that follows
void FUN_0132a670(Object0132a670 *self, u32 stage, u32 index,
                  const Resource0132a670 *texture) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->changed |= stageBit;
    u16 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stages[stage];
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
        self->boundChanged |= stageBit;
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
void FUN_0132a9a0(Object0132a670 *self, u32 stage, u32 index,
                  const Descriptor0132a670 *buffer) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->changed |= stageBit;
    u16 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stages[stage];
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
        self->boundChanged |= stageBit;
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
void FUN_0132acd0(Object0132a670 *self, u32 stage, u32 index,
                  const Descriptor0132a670 *sampler) /* derived name */
{
    u8 stageBit = 1 << stage;
    self->changed |= stageBit;
    u32 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stages[stage];
    Group0132a670<Descriptor0132a670> &block = state.samplers[group];
    block.retire(bit);
    if (sampler) {
        if (!block.current)
            block.current = self->allocateSamplers(stage, group);
        block.current[slot] = *sampler;
        block.set(bit);
    } else {
        if (block.keep(~bit) && !block.current)
            block.current = self->allocateSamplers(stage, group);
    }
    u32 mask = 1 << index;
    if (state.samplerBound & mask)
        self->boundChanged |= stageBit;
    if (sampler) {
        state.samplerMask |= mask;
        state.changes |= 8;
    } else {
        state.samplerMask &= ~mask;
    }
}

// NONMATCHING: the group's registers from the entry on (the base forms the shift with `sub` as its siblings) and the tail's `movzx eax, ax` before the mask's or
void FUN_0132b050(Object0132a670 *self, u32 index,
                  const Descriptor0132a670 *view) /* derived name */
{
    self->changed |= 1;
    u32 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stages[0];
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
        self->boundChanged |= 1;
    if (view) {
        state.unorderedMask |= mask;
        state.changes |= 0x40;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}

// NONMATCHING: as FUN_0132b050
void FUN_0132b310(Object0132a670 *self, u32 index,
                  const Descriptor0132a670 *view) /* derived name */
{
    self->changed |= 1;
    u32 slot = index & 7;
    u16 bit = 1 << (15 - slot);
    u32 group = index >> 3;
    Stage0132a670 &state = self->stages[0];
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
        self->boundChanged |= 1;
    if (view) {
        state.unorderedMask |= mask;
        state.changes |= 0x40;
    } else {
        state.unorderedMask &= ~u64(mask);
    }
}
