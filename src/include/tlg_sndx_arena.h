/* src/include/tlg_sndx_arena.h: the sndx runtime's memory as its setup
 * functions lay it out (game region; docs/TARGETS.md), and the setting of
 * its configuration they read their counts from. Every name here is
 * derived. leaf_00efa740.cpp keeps its own copy of the arena (matched before
 * this header). */
#ifndef TLG_SNDX_ARENA_H
#define TLG_SNDX_ARENA_H

#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the runtime's memory laid out in two passes: the first
 * with no memory only adds up the size, the second hands out blocks from
 * the cursor (each 8-byte aligned, zeroed) */
struct SndxArena { /* derived name */
    u64 memory;    /* +0x0: 0 while only measuring (FUN_00f05610 tests it) */
    u64 cursor;    /* +0x8: 0 while only measuring */
    u64 size;      /* +0x10 */
    u64 alignment; /* +0x18 */
};

/* derived name: `bytes` of the arena, zeroed: null while it only measures */
inline void *sndxArenaTake(SndxArena *arena, u64 bytes) /* derived name */
{
    u64 at = 0;
    if (arena) {
        const u64 size = (arena->size + 7) & ~static_cast<u64>(7);
        if (arena->cursor) {
            at = (arena->cursor + 7) & ~static_cast<u64>(7);
            arena->cursor = at + bytes;
            if (bytes)
                memset(reinterpret_cast<void *>(at), 0, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < 8)
            arena->alignment = 8;
    }
    return reinterpret_cast<void *>(at);
}

/* derived name: `bytes` of the arena at `align` as they are: null while it
 * only measures (sndxArenaTake without the zeroing) */
inline void *takeBytes(SndxArena *arena, u64 bytes, u64 align) /* derived name */
{
    u64 at = 0;
    if (arena) {
        const u64 size = (arena->size + align - 1) & ~(align - 1);
        if (arena->cursor) {
            at = (arena->cursor + align - 1) & ~(align - 1);
            arena->cursor = at + bytes;
        }
        arena->size = size + bytes;
        if (arena->alignment < align)
            arena->alignment = align;
    }
    return reinterpret_cast<void *>(at);
}

/* derived name: a setting of the runtime's configuration by name, the
 * default when it is not given (leaf_00ed3380.cpp) */
void FUN_00ed3190(void *config, const char *key, u32 fallback, u32 *value); /* derived name */

#endif
