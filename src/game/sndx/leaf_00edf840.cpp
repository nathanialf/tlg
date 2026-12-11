/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_types.h"

extern const char D_15c3054[]; /* "maxMorphes" */

static const u32 kMaxMorphes = 0x400; /* derived name */

/* derived name: one morph player's record, 0x410 bytes (only its size is read here) */
struct Morph00edf840 { /* derived name */
    u8 unknown0[0x410];
};

/* derived names: an entry of the static record at 0x57ad740 (beside
 * FUN_00edf960 and FUN_00edf9e0, leaf_00edf9e0.cpp): the morph players'
 * records from the arena, their count from the configuration (16 by
 * default, at least 1, at most 1024), the table, the size of one record and
 * the count each given back where asked; returns 0 (FUN_00ee0c10's shape) */
/* The take from the arena is written out here, the zeroing under the count's
 * test: the row FUN_00edef20's form (leaf_00edef20.cpp, its twin over the
 * dynamic streams) */
int FUN_00edf840(SndxArena *arena, void *config, Morph00edf840 **table, u64 *stride,
                 u32 *capacity) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c3054, 16, &count);
    count = count != 0 ? (count <= kMaxMorphes ? count : kMaxMorphes) : 1;
    const u64 bytes = count * sizeof(Morph00edf840);
    Morph00edf840 *morphs = 0;
    if (arena) {
        const u64 size = (arena->size + 7) & ~static_cast<u64>(7);
        if (arena->cursor) {
            const u64 at = (arena->cursor + 7) & ~static_cast<u64>(7);
            morphs = reinterpret_cast<Morph00edf840 *>(at);
            arena->cursor = at + bytes;
            if (count)
                memset(morphs, 0, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < 8)
            arena->alignment = 8;
    }
    if (table)
        *table = morphs;
    if (stride)
        *stride = sizeof(Morph00edf840);
    if (capacity)
        *capacity = count;
    return 0;
}
