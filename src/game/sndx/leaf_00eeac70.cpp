/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: two functions of the sound middleware's player transitions,
 * whose source file is named by the string D_15c3941
 * ("...\\sndx\\sndx_player_trans.c").
 *
 * FUN_00eeadf0 reports an error: when bit 0 of the log mask D_179efa0 is set,
 * or the count D_5a8e0b0 is not zero, it hands the format and its arguments
 * to the logger FUN_00ef9960 with the file's name and the caller's line, and
 * it returns the error code it was given, so a caller returns its result. Its
 * second parameter is not read (the callers leave rsi unset: the argument is
 * dropped at every call site in the module).
 *
 * FUN_00eeac70 reads the transition at an index of a player's table of
 * self-relative offsets (+0x80, the count at +0x88) and stores its field at
 * +0x1c into +0x30 of the third argument, returning 0; a null player, an
 * index out of range or an empty entry is reported at line 3767 and returns
 * -7. */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (52 reads in the sound
 * code, each a fresh compare, never merged into the mask's test), so it is a
 * switch set from outside the program's own flow. */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c3922[]; /* "Invalid transition index (%d)\n" */
extern const char D_15c3941[]; /* the source file's path */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`) and stores it to the stack argument before the
// file name's `lea`; the build computes the overflow area into rcx first.
int FUN_00eeadf0(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c3941, line, format, args);
        va_end(args);
    }
    return code;
}

/* derived names: a block of a transition's chain, the next one at a
 * self-relative offset from its own link (0 ends the chain) */
struct Block00eeacc0 { /* derived name */
    u8 id;             /* +0x0 */
    u8 unknown1;
    s16 next; /* +0x2 */
};

struct Transition00eeac70 { /* derived name */
    u8 flags;               /* +0x0: bit 0, the transition has a chain of blocks */
    u8 unknown1[0x1b];
    u32 unknown1c; /* +0x1c: also the count of words before the chain */
    u8 unknown20[4];
    u32 words[1]; /* +0x24 */
};

struct Player00eeac70 { /* derived name */
    u8 unknown0[0x80];
    s32 *transitions;    /* +0x80: self-relative offsets, 0 for none */
    u32 transitionCount; /* +0x88 */
};

struct Result00eeac70 { /* derived name */
    u8 unknown0[0x30];
    s32 unknown30; /* +0x30 */
};

/* derived name: the transition at an index of a player's table, null for a
 * null player, an index out of range or an empty entry (the offset added to
 * the slot's address as an integer, as leaf_00edffb0.cpp's findMorph) */
static inline const Transition00eeac70 *findTransition(const Player00eeac70 *player, u32 index)
{
    if (player && index < player->transitionCount) {
        s32 *slot = &player->transitions[index];
        if (*slot != 0)
            return reinterpret_cast<const Transition00eeac70 *>(*slot +
                                                                reinterpret_cast<s64>(slot));
    }
    return 0;
}

int FUN_00eeac70(const Player00eeac70 *player, u32 index, Result00eeac70 *result) /* derived name */
{
    const Transition00eeac70 *transition = findTransition(player, index);
    if (transition) {
        result->unknown30 = transition->unknown1c;
        return 0;
    }
    return FUN_00eeadf0(-7, 0, 3767, D_15c3922, index);
}

/* derived name: the block of a given id in the chain of the transition at an
 * index, stored through the fourth argument (null when there is none);
 * -1 without a place to store it, -7 reported at line 3788 for a missing
 * transition */
int FUN_00eeacc0(const Player00eeac70 *player, u32 index, u32 id,
                 const Block00eeacc0 **found) /* derived name */
{
    if (!found)
        return -1;
    *found = 0;
    const Transition00eeac70 *transition = findTransition(player, index);
    if (!transition)
        return FUN_00eeadf0(-7, 0, 3788, D_15c3922, index);
    if (transition->flags & 1) {
        const Block00eeacc0 *block =
            reinterpret_cast<const Block00eeacc0 *>(&transition->words[transition->unknown1c]);
        while (block) {
            if (block->id == id) {
                *found = block;
                return 0;
            }
            block = block->next ? reinterpret_cast<const Block00eeacc0 *>(
                                      block->next + reinterpret_cast<s64>(&block->next))
                                : 0;
        }
    }
    return 0;
}
