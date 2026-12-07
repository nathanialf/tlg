/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_memory.h"
#include "tlg_sndx_arena.h"

/* derived names: a variable of the runtime, 24 bytes: the next free one,
 * the rest not traced */
struct Variable05aa21e0 {   /* derived name */
    Variable05aa21e0 *next; /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: the function whose pointer is at 0x57ad9f8: when the pointer at 0x5aa21e0 holds a block (0x70 bytes; stored by FUN_00f0a130), zeroes the block and clears the pointer; returns 0. */
struct Block05aa21e0 {           /* derived name */
    Variable05aa21e0 *free;      /* +0x0 */
    Variable05aa21e0 *variables; /* +0x8: all of them */
    u32 capacity;                /* +0x10 */
    u8 unknown14[0x4];
    s32 lock; /* +0x18 */
    u8 unknown1c[0x10];
    s32 unknown2c; /* +0x2c: -1 at the start */
    u8 unknown30[0x40];
};

extern Block05aa21e0 *D_5aa21e0;

extern const char D_15c46f0[]; /* "maxVariables" */

static const u32 kMaxVariables = 0xffff; /* derived name */

/* derived names: an entry of the setup table: the block at 0x5aa21e0 and
 * its variables from the arena, their count from the configuration (256 by
 * default, at least 1, at most 65535), every variable put on the free list,
 * the lock free; returns 0 (FUN_00f0cf70's form, leaf_00f0d0f0.cpp) */
// NONMATCHING: 410 bytes for 402, 78/114 (3 compiles): FUN_00f0cf70's class. To the loop all is
// the base's; the base reads the free head inside the count's guard and takes the last
// variable's address before the loop in one `lea rcx, [r14+rcx*8-0x18]` (24 * count - 24), the
// build reads the head before the guard and makes the address after the loop from count - 1.
// A pointer walk (`variable < variables + count`) keeps a compare in the loop (409 bytes).
int FUN_00f0a130(SndxArena *arena, void *config) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c46f0, 256, &count);
    count = count != 0 ? (count <= kMaxVariables ? count : kMaxVariables) : 1;
    Block05aa21e0 *block =
        static_cast<Block05aa21e0 *>(sndxArenaTake(arena, sizeof(Block05aa21e0)));
    Variable05aa21e0 *variables =
        static_cast<Variable05aa21e0 *>(sndxArenaTake(arena, count * sizeof(Variable05aa21e0)));
    if (block) {
        Variable05aa21e0 *free = block->free;
        for (u32 i = 0; i < count; ++i) {
            variables[i].next = free;
            free = &variables[i];
        }
        block->free = free;
        block->variables = variables;
        block->capacity = count;
        block->unknown2c = -1;
        block->lock = 0;
        D_5aa21e0 = block;
    }
    return 0;
}

int FUN_00f0a2d0() /* derived name */
{
    if (D_5aa21e0 != 0) {
        clearMemory(D_5aa21e0, sizeof(Block05aa21e0));
        D_5aa21e0 = 0;
    }
    return 0;
}
