/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_arena.h"
#include "tlg_types.h"

extern const char D_15c38ad[]; /* "maxSequences" */

static const u32 kMaxSequences = 0x400; /* derived name */

/* derived name: one sequence's record, 0x5f8 bytes (only its size is read here) */
struct Sequence00ee0c10 { /* derived name */
    u8 unknown0[0x5f8];
};

/* derived name: 32 floats of the sequences (FUN_00ee22d0 stores one by index,
 * FUN_00ee0620 hands the array to a call), cleared at setup */
extern float D_5a8e020[32];

/* derived names: an entry of the setup table at 0x57ad7b8: the sequences'
 * records from the arena, their count from the configuration (256 by
 * default, at least 1, at most 1024), the table, the size of one record and
 * the count each given back where asked; the floats at 0x5a8e020 cleared;
 * returns 0 */
int FUN_00ee0c10(SndxArena *arena, void *config, Sequence00ee0c10 **table, u64 *stride,
                 u32 *capacity) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c38ad, 256, &count);
    count = count != 0 ? (count <= kMaxSequences ? count : kMaxSequences) : 1;
    Sequence00ee0c10 *sequences =
        static_cast<Sequence00ee0c10 *>(sndxArenaTake(arena, count * sizeof(Sequence00ee0c10)));
    if (table)
        *table = sequences;
    if (stride)
        *stride = sizeof(Sequence00ee0c10);
    if (capacity)
        *capacity = count;
    memset(D_5a8e020, 0, sizeof(D_5a8e020));
    return 0;
}
