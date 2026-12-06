/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the runtime's memory laid out in two passes: the first
 * with no memory only adds up the size, the second hands out blocks from
 * the cursor (each 8-byte aligned, zeroed) */
struct Arena00ee6220 { /* derived name */
    u8 unknown0[0x8];
    u64 cursor;    /* +0x8: 0 while only measuring */
    u64 size;      /* +0x10 */
    u64 alignment; /* +0x18 */
};

/* derived name: a setting of the runtime's configuration by name, the
 * default when it is not given */
void FUN_00ed3190(void *config, const char *name, u32 fallback, u32 *value); /* derived name */

extern const char D_15c3915[]; /* "maxSubmixers" */

static const u32 kMaxSubmixers = 0x400; /* derived name */
static const u64 kSubmixerSize = 0x548; /* derived name */

/* derived name: the table of submixers: their count from the
 * configuration (none by default, then 1; at most 1024) and their block
 * from the arena; the block, the size of one and the count are given back
 * through the pointers that are not null; returns 0 */
// NONMATCHING: the prologue's order: the base copies the fifth argument first and forms the
// setting's name in r8 before the other copies (`mov r14, r8; lea r8, [name]`), the build last
int FUN_00ee6220(Arena00ee6220 *arena, void *config, void **submixers, u64 *submixerSize,
                 u32 *submixerCount) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c3915, 0, &count);
    count = count != 0 ? (count <= kMaxSubmixers ? count : kMaxSubmixers) : 1;
    const u64 bytes = count * kSubmixerSize;
    void *block = 0;
    if (arena) {
        const u64 size = (arena->size + 7) & ~static_cast<u64>(7);
        if (arena->cursor) {
            const u64 at = (arena->cursor + 7) & ~static_cast<u64>(7);
            block = reinterpret_cast<void *>(at);
            arena->cursor = at + bytes;
            if (count)
                memset(block, 0, bytes);
        }
        arena->size = size + bytes;
        if (arena->alignment < 8)
            arena->alignment = 8;
    }
    if (submixers)
        *submixers = block;
    if (submixerSize)
        *submixerSize = kSubmixerSize;
    if (submixerCount)
        *submixerCount = count;
    return 0;
}
