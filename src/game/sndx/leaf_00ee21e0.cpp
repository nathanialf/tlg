/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: functions of the player's sequences (sndx_player_sequence.c,
 * named by the file's report FUN_00ee0540): the twins of leaf_00eeac70.cpp's
 * over the table at +0x70 of the player. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c308b[]; /* the report of a sequence index out of range */
extern const char D_15c38d6[]; /* the source file's path (sndx_player_sequence.c) */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00ee0540(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c38d6, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived names: a block of a sequence's chain, the next one at a
 * self-relative offset from its own link (0 ends the chain) */
struct Block00ee2250 { /* derived name */
    u8 id;             /* +0x0 */
    u8 unknown1;
    s16 next; /* +0x2 */
};

struct Sequence00ee21e0 { /* derived name */
    u8 flags;             /* +0x0: bit 0, the sequence has a chain of blocks */
    u8 unknown1[0x3];
    u8 unknown4; /* +0x4 */
    u8 unknown5;
    u16 unknown6; /* +0x6 */
    u8 unknown8[0x4];
    u32 unknownc;        /* +0xc */
    s32 unknown10;       /* +0x10: a self-relative offset (0 for none) */
    Block00ee2250 chain; /* +0x14 */
};

struct Player00ee21e0 { /* derived name */
    u8 unknown0[0x70];
    s32 *sequences;    /* +0x70: self-relative offsets, 0 for none */
    u32 sequenceCount; /* +0x78 */
};

struct Result00ee21e0 { /* derived name */
    u8 unknown0[0x30];
    u8 unknown30; /* +0x30 */
    u8 unknown31;
    u16 unknown32;         /* +0x32 */
    u32 unknown34;         /* +0x34 */
    const void *unknown38; /* +0x38 */
};

/* derived name: the sequence at an index of a player's table, null for a
 * null player, an index out of range or an empty entry (leaf_00eeac70.cpp's
 * findTransition) */
static inline const Sequence00ee21e0 *findSequence(const Player00ee21e0 *player, u32 index)
{
    if (player && index < player->sequenceCount) {
        s32 *slot = &player->sequences[index];
        if (*slot != 0)
            return reinterpret_cast<const Sequence00ee21e0 *>(*slot + reinterpret_cast<s64>(slot));
    }
    return 0;
}

/* derived name: the sequence at an index read into the result; -7 reported
 * at line 2815 for a missing sequence */
int FUN_00ee21e0(const Player00ee21e0 *player, u32 index, Result00ee21e0 *result) /* derived name */
{
    const Sequence00ee21e0 *sequence = findSequence(player, index);
    if (!sequence)
        return FUN_00ee0540(-7, 0, 2815, D_15c308b, index);
    result->unknown30 = sequence->unknown4;
    result->unknown32 = sequence->unknown6;
    result->unknown38 = sequence->unknown10
                            ? reinterpret_cast<const void *>(
                                  sequence->unknown10 + reinterpret_cast<s64>(&sequence->unknown10))
                            : 0;
    result->unknown34 = sequence->unknownc;
    return 0;
}

/* derived name: the block of a given id in the chain of the sequence at an
 * index, stored through the fourth argument (null when there is none); -1
 * without a place to store it, -7 reported at line 2839 for a missing
 * sequence */
int FUN_00ee2250(const Player00ee21e0 *player, u32 index, u32 id,
                 const Block00ee2250 **found) /* derived name */
{
    if (!found)
        return -1;
    *found = 0;
    const Sequence00ee21e0 *sequence = findSequence(player, index);
    if (!sequence)
        return FUN_00ee0540(-7, 0, 2839, D_15c308b, index);
    if (sequence->flags & 1) {
        const Block00ee2250 *block = &sequence->chain;
        while (block) {
            if (block->id == id) {
                *found = block;
                return 0;
            }
            block = block->next ? reinterpret_cast<const Block00ee2250 *>(
                                      block->next + reinterpret_cast<s64>(&block->next))
                                : 0;
        }
    }
    return 0;
}
