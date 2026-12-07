/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_types.h"

/* derived names: a callback FUN_00ef4670 passes (lea at 0xef47be, in r8):
 * calls FUN_00ef8c60 on its first argument with 2 and 1, as a tail call. The
 * types and the return type are not traced. Class and method unknown. */
struct Object00ef9950; /* derived name */

void FUN_00ef8c60(Object00ef9950 *self, int, int); /* derived name */

void FUN_00ef9950(Object00ef9950 *self) /* derived name */
{
    FUN_00ef8c60(self, 2, 1);
}

extern const char D_15c3d17[]; /* "maxWaves" */

static const u32 kMaxWaves = 0x400; /* derived name */

/* derived names: a list head that points at itself when empty */
struct List00ef4670 { /* derived name */
    List00ef4670 *next;
    List00ef4670 *prev;
    List00ef4670 *unknown10;
};

/* derived names: one wave's record, 0x668 bytes: itself at +0x520, an
 * empty list at +0x538, the callback FUN_00ef9950 and its argument (the
 * record) at +0x558, and its 16 slots of the second block at +0x618 */
struct Wave00ef4670 { /* derived name */
    u8 unknown0[0x520];
    Wave00ef4670 *self; /* +0x520 */
    u8 unknown528[0x10];
    List00ef4670 list; /* +0x538 */
    u32 unknown550;    /* +0x550 */
    u8 unknown554[0x4];
    void (*callback)(Object00ef9950 *self); /* +0x558 */
    Wave00ef4670 *argument;                 /* +0x560 */
    u8 unknown568[0xb0];
    u64 *slots; /* +0x618 */
    u8 unknown620[0x48];
};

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
int FUN_00ef4670(SndxArena *arena, void *config, Wave00ef4670 **table, u64 *stride,
                 u32 *capacity) /* derived name */
{
    u32 count;
    FUN_00ed3190(config, D_15c3d17, 256, &count);
    count = count != 0 ? (count <= kMaxWaves ? count : kMaxWaves) : 1;
    Wave00ef4670 *waves =
        static_cast<Wave00ef4670 *>(sndxArenaTake(arena, count * sizeof(Wave00ef4670)));
    u64 *slots = static_cast<u64 *>(sndxArenaTake(arena, count * sizeof(u64[16])));
    if (waves) {
        for (u32 i = 0; i < count; ++i) {
            Wave00ef4670 *wave = &waves[i];
            wave->list.next = &wave->list;
            wave->list.prev = &wave->list;
            wave->list.unknown10 = &wave->list;
            wave->unknown550 = 0;
            wave->callback = FUN_00ef9950;
            wave->argument = wave;
            wave->self = wave;
            wave->slots = &slots[i * 16];
        }
    }
    if (table)
        *table = waves;
    if (stride)
        *stride = sizeof(Wave00ef4670);
    if (capacity)
        *capacity = count;
    return 0;
}
