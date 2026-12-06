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
// NONMATCHING: registers only (86 instructions, 280 bytes for 282): the base keeps the stack guard's
// address in rbx to the end and spills the table's pointer (rbp-0x40) and the stride's after the count;
// this build spills the stride's and loads the guard's address again (FUN_00ee0c10, the same source with
// the floats cleared after, is equal).
int FUN_00edf840(SndxArena *arena, void *config, Morph00edf840 **table, u64 *stride,
                 u32 *capacity) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c3054, 16, &count);
    count = count != 0 ? (count <= kMaxMorphes ? count : kMaxMorphes) : 1;
    Morph00edf840 *morphs =
        static_cast<Morph00edf840 *>(sndxArenaTake(arena, count * sizeof(Morph00edf840)));
    if (table)
        *table = morphs;
    if (stride)
        *stride = sizeof(Morph00edf840);
    if (capacity)
        *capacity = count;
    return 0;
}
