/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_category_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sndx_arena.h"
#include "tlg_sndx_instance.h"
#include "tlg_types.h"

extern const char D_15c27a8[];
extern const char D_15c27b5[];
extern const char D_15c27c2[];
extern const char D_15c4e5d[];
extern const char D_15c27d5[];

extern u32 D_179ef94; /* derived name: the crossfaders of an instance */

/* derived names: how a handle is laid out, and the indices given out so far */
struct Handles00ed4be0 { /* derived name */
    u32 indexBits;
    u32 firstIndex; /* +0x4: the next runtime part's first index */
};

static const u32 kMaxInstances = 0x400;  /* derived name */
static const u32 kMaxXfaders = 8;        /* derived name */
static const u32 kMaxBuffers = 0x400;    /* derived name */
static const u32 kMinBufferSize = 0x10;  /* derived name */
static const u32 kMaxBufferSize = 0x400; /* derived name */
static const u32 kCategories = 32;       /* derived name */
static const u32 kInstanceWords = 16;    /* derived name */

/* derived names: the instances' initialize (its shutdown is FUN_00ed5260):
 * from the configuration the counts of instances, of crossfaders an instance
 * and of buffers with their size; from the arena the block, the instances
 * (all on the free list), their crossfaders and the buffers. With no arena,
 * or one that only measures, nothing is filled; returns 0 */
// NONMATCHING: 1646 bytes of 1657, 414 instructions of 412, 393 of them in line with the base's (round 2828E).
// The base loads the block again behind the volume (0xed4d7e) and behind the readers (0xed4f52), goes from the
// first taking straight behind the last without an arena (0xed4cf8), reads the count ahead of the crossfaders'
// (0xed4ec2), adds the first index ahead of its store (0xed4f8b), sets only the new link's next (0xed5021) and
// reads the buffers' count before their size (0xed509b)
int FUN_00ed4be0(SndxArena *arena, void *config, Handles00ed4be0 *handles) /* derived name */
{
    u32 count;
    u32 xfaderCount;
    u32 bufferCount;
    u32 bufferSize;
    FUN_00ed3190(config, D_15c27a8, 256, &count);
    FUN_00ed3190(config, D_15c27b5, count, &count);
    count = count != 0 ? (count <= kMaxInstances ? count : kMaxInstances) : 1;
    FUN_00ed3190(config, D_15c27c2, 2, &xfaderCount);
    xfaderCount = xfaderCount != 0 ? (xfaderCount <= kMaxXfaders ? xfaderCount : kMaxXfaders) : 1;
    FUN_00ed3190(config, D_15c4e5d, 16, &bufferCount);
    bufferCount = bufferCount != 0 ? (bufferCount <= kMaxBuffers ? bufferCount : kMaxBuffers) : 1;
    FUN_00ed3190(config, D_15c27d5, 256, &bufferSize);
    bufferSize = bufferSize < kMinBufferSize
                     ? kMinBufferSize
                     : (bufferSize <= kMaxBufferSize ? bufferSize : kMaxBufferSize);

    void *state = sndxArenaTake(arena, sizeof(Block05a8e008));
    if (state) {
        D_5a8e008 = static_cast<Block05a8e008 *>(state);
        D_5a8e008->volume = 0x4000;
        Block05a8e008 *block = D_5a8e008;
        block->unknown46c = 1;
        block->unknown158 = 0xffffffff;
        for (u32 i = 0; i < kCategories; ++i) {
            block->categoryVolumes[i] = 0x4000;
            block->categoryLevels[i] = 0x4000;
            block->unknown160[i] = 0;
            block->unknown1a0[i] = static_cast<u16>(count - 1);
            block->unknown1e0 = 0;
            block->lock1e4 = 0;
            block->unknown1e8 = 0;
            SndxFade05a8e008 *fade = &block->categoryFades[i];
            fade->unknown0 = 1.0f;
            fade->unknown4 = 1.0f;
            fade->current = 1.0f;
            fade->unknownc = 0.0f;
            fade->unknown10 = 0;
        }
    }

    SndxInstance05a8e008 *instances = static_cast<SndxInstance05a8e008 *>(
        sndxArenaTake(arena, count * sizeof(SndxInstance05a8e008)));
    u64 *words = static_cast<u64 *>(sndxArenaTake(arena, count * (kInstanceWords * sizeof(u64))));
    Xfader00f0d330 *xfaders = static_cast<Xfader00f0d330 *>(
        sndxArenaTake(arena, static_cast<u64>(xfaderCount) * count * sizeof(Xfader00f0d330)));
    if (instances) {
        D_5a8e008->readers = 0;
        Block05a8e008 *block = D_5a8e008;
        linkInit(&block->used);
        block->used.instance = 0;
        linkInit(&block->free);
        block->free.instance = 0;
        block->firstIndex = handles->firstIndex;
        block->lastIndex = count + block->firstIndex;
        block->indexMask = (1u << handles->indexBits) - 1;
        block->handleShift = handles->indexBits + 1;
        for (u32 i = 0; i < count; ++i) {
            SndxInstance05a8e008 *instance = &instances[i];
            instance->handle = 0xffffffff;
            instance->unknown4 = 0;
            instance->index = i;
            instance->users = static_cast<s32>(0x80000000);
            instance->lock10c = 0;
            linkInit(&instance->nodes);
            instance->nodes.first = 0;
            linkInit(&instance->link);
            instance->link.instance = instance;
            block = D_5a8e008; /* loaded again for each instance (0xed502b) */
            linkInsert(&block->free, &instance->link);
            instance->unknown498 = &words[i * kInstanceWords];
            instance->xfaders = &xfaders[i * xfaderCount];
        }
        block->instances = instances;
        block->instanceCount = count;
        D_179ef94 = xfaderCount;
    }

    void *memory = 0;
    Buffers00ed4be0 *buffers = 0;
    const u64 bytes = bufferCount * bufferSize; /* multiplied in 32 bits (0xed50a7) */
    if (arena) {
        const u64 size = (arena->size + 7) & ~static_cast<u64>(7);
        if (arena->cursor) {
            const u64 at = (arena->cursor + 7) & ~static_cast<u64>(7);
            arena->cursor = at + bytes;
            memory = reinterpret_cast<void *>(at);
            clearMemory(memory, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < 8)
            arena->alignment = 8;
        const u32 slots = bufferCount;
        u32 *taken = static_cast<u32 *>(sndxArenaTake(arena, ((slots + 31) & ~31u) * sizeof(u32)));
        buffers = static_cast<Buffers00ed4be0 *>(takeBytes(arena, sizeof(Buffers00ed4be0), 8));
        if (buffers) {
            buffers->taken = taken;
            buffers->count = slots;
            buffers->unknownc = 0;
        }
    }
    if (D_5a8e008) {
        Block05a8e008 *block = D_5a8e008;
        block->bufferMemory = static_cast<u8 *>(memory);
        block->buffers = buffers;
        block->bufferSize = bufferSize;
        block->bufferCount = bufferCount;
    }
    handles->firstIndex += count;
    return 0;
}
