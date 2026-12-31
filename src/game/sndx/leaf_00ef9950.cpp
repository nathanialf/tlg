/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_sndx_waveform.h"
#include "tlg_types.h"

/* derived names: a callback FUN_00ef4670 passes (lea at 0xef47be, in r8):
 * calls FUN_00ef8c60 on its first argument with 2 and 1, as a tail call. The
 * types and the return type are not traced. Class and method unknown. */
void FUN_00ef9950(WaveformPlayer00ef6640 *self) /* derived name */
{
    FUN_00ef8c60(self, 2, 1);
}

extern const char D_15c3d17[]; /* "maxWaves" */

static const u32 kMaxWaves = 0x400; /* derived name */

/* derived names: an entry of the setup table: the waves' records and 16
 * slots for each from the arena, their count from the configuration (256
 * by default, at least 1, at most 1024), each record set up; the table, the
 * size of one record and the count each given back where asked; returns 0
 * (FUN_00ee0c10's shape) */
// NONMATCHING: 531 bytes against 539 (2 compiles): the takes, the loop's stores and the outputs are the
// base's; the base sends a null arena straight to the outputs (count in eax from the clamp) and loads
// the count once before the records' test, the value the loop's guard and the count's output share
// (`mov eax, [rbp-0x34]; test rbx, rbx; ... test eax, eax`); the build joins the null arena before
// that test (`xor eax, eax; mov esi, 0`), compares the count in memory and loads it again at the end
int FUN_00ef4670(SndxArena *arena, void *config, WaveformPlayer00ef6640 **table, u64 *stride,
                 u32 *capacity) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c3d17, 256, &count);
    count = count != 0 ? (count <= kMaxWaves ? count : kMaxWaves) : 1;
    WaveformPlayer00ef6640 *waves = static_cast<WaveformPlayer00ef6640 *>(
        sndxArenaTake(arena, count * sizeof(WaveformPlayer00ef6640)));
    u64 *slots = static_cast<u64 *>(sndxArenaTake(arena, count * sizeof(u64[16])));
    if (waves) {
        for (u32 i = 0; i < count; ++i) {
            WaveformPlayer00ef6640 *wave = &waves[i];
            wave->link.next = &wave->link;
            wave->link.prev = &wave->link;
            wave->link.owner = &wave->link;
            wave->unknown550 = 0;
            wave->callback = FUN_00ef9950;
            wave->argument = wave;
            wave->part.unknown130 = &wave->player;
            wave->unknown618.words = &slots[i * 16];
        }
    }
    if (table)
        *table = waves;
    if (stride)
        *stride = sizeof(WaveformPlayer00ef6640);
    if (capacity)
        *capacity = count;
    return 0;
}
