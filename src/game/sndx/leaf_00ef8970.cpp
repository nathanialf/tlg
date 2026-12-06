/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: functions of the player's waves (sndx_player_wave.c, named
 * by the file's report FUN_00ef8b80): the twins of leaf_00eeac70.cpp's over
 * the table at +0x60 of the player. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c3b7d[]; /* the report of a wave index out of range */
extern const char D_15c3b99[]; /* the source file's path (sndx_player_wave.c) */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00ef8b80(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c3b99, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived names: a block of a wave's chain, the next one at a self-relative
 * offset from its own link (0 ends the chain) */
struct Block00ef89f0 { /* derived name */
    u8 id;             /* +0x0 */
    u8 unknown1;
    s16 next; /* +0x2 */
};

struct Wave00ef8970 { /* derived name */
    u8 flags;         /* +0x0: bit 0, the wave has a chain of blocks; bit 1, +0x24 is a value */
    u8 unknown1[0x3];
    u8 unknown4; /* +0x4 */
    u8 unknown5; /* +0x5 */
    u8 unknown6[0x2];
    u32 unknown8; /* +0x8 */
    u8 unknownc[0x8];
    u8 unknown14[0x10];  /* +0x14 */
    s32 unknown24;       /* +0x24: a value, or a self-relative offset (0 for none) */
    Block00ef89f0 chain; /* +0x28 */
};

struct Player00ef8970 { /* derived name */
    u8 unknown0[0x60];
    s32 *waves;    /* +0x60: self-relative offsets, 0 for none */
    u32 waveCount; /* +0x68 */
};

struct Result00ef8970 { /* derived name */
    u8 unknown0[0x30];
    u8 unknown30; /* +0x30 */
    u8 unknown31; /* +0x31 */
    u8 unknown32[0x2];
    u32 unknown34;      /* +0x34 */
    u8 unknown38[0x10]; /* +0x38 */
    s32 unknown48;      /* +0x48 */
    u8 unknown4c[0x4];
    const void *unknown50; /* +0x50 */
};

/* derived name: the wave at an index of a player's table, null for a null
 * player, an index out of range or an empty entry (leaf_00eeac70.cpp's
 * findTransition) */
static inline const Wave00ef8970 *findWave(const Player00ef8970 *player, u32 index)
{
    if (player && index < player->waveCount) {
        s32 *slot = &player->waves[index];
        if (*slot != 0)
            return reinterpret_cast<const Wave00ef8970 *>(*slot + reinterpret_cast<s64>(slot));
    }
    return 0;
}

/* derived name: the wave at an index read into the result; -7 reported at
 * line 2579 for a missing wave */
int FUN_00ef8970(const Player00ef8970 *player, u32 index, Result00ef8970 *result) /* derived name */
{
    const Wave00ef8970 *wave = findWave(player, index);
    if (!wave)
        return FUN_00ef8b80(-7, 0, 2579, D_15c3b7d, index);
    result->unknown30 = wave->unknown4;
    result->unknown34 = wave->unknown8;
    result->unknown31 = wave->unknown5;
    memcpy(result->unknown38, wave->unknown14, sizeof(result->unknown38));
    if (wave->flags & 2)
        result->unknown48 = wave->unknown24;
    else
        result->unknown50 = wave->unknown24
                                ? reinterpret_cast<const void *>(
                                      wave->unknown24 + reinterpret_cast<s64>(&wave->unknown24))
                                : 0;
    return 0;
}

/* derived name: the block of a given id in the chain of the wave at an
 * index, stored through the fourth argument (null when there is none); -1
 * without a place to store it, -7 reported at line 2615 for a missing wave */
int FUN_00ef89f0(const Player00ef8970 *player, u32 index, u32 id,
                 const Block00ef89f0 **found) /* derived name */
{
    if (!found)
        return -1;
    *found = 0;
    const Wave00ef8970 *wave = findWave(player, index);
    if (!wave)
        return FUN_00ef8b80(-7, 0, 2615, D_15c3b7d, index);
    if (wave->flags & 1) {
        const Block00ef89f0 *block = &wave->chain;
        while (block) {
            if (block->id == id) {
                *found = block;
                return 0;
            }
            block = block->next ? reinterpret_cast<const Block00ef89f0 *>(
                                      block->next + reinterpret_cast<s64>(&block->next))
                                : 0;
        }
    }
    return 0;
}
