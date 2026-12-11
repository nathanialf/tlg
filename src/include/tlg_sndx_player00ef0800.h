/* src/include/tlg_sndx_player00ef0800.h: a player's four groups of slots
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_SNDX_PLAYER00EF0800_H
#define TLG_SNDX_PLAYER00EF0800_H

#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_types.h"

/* derived names: a player's four groups (FUN_00eeaed0 passes a group of 0 to
 * 3), each a list of inclusive ranges of slots given as two ends in either
 * order; a slot's four group bits are a nibble of the table at +0x988, eight
 * to a word. FUN_00ef0800 sets or clears one group's bit in every slot its
 * ranges cover, walking them with an iterator of a range and a step. */
struct Range00ef0800 { /* derived name */
    s16 first;
    s16 last;
};

/* derived names: the states FUN_00eeaed0 steps a group through */
enum GroupState00ef0800 {                     /* derived name */
                          GROUP_IDLE = -3497, /* its bits clear */
                          GROUP_RELEASE =
                              -3491,           /* on by its condition, and for `release` after it */
                          GROUP_TIMED = -3486, /* on for the time its text gives */
                          GROUP_WAIT = -3480   /* waits for its condition */
};

/* derived names: a group, 72 bytes. Its text (a place in the player's
 * object, 0 for none) is evaluated each step: a condition the group is on
 * by, or, when `timed`, the time it stays on for. */
struct Group00ef0800 {       /* derived name */
    bool active;             /* +0x0: cleared when a timed group ends */
    bool on;                 /* +0x1: what the condition gave */
    bool set;                /* +0x2: its bits are set in its slots */
    bool timed;              /* +0x3 */
    s32 state;               /* +0x4: a GroupState00ef0800, or -1 */
    u32 rangeCount;          /* +0x8 */
    Range00ef0800 ranges[9]; /* +0xc */
    s64 text;                /* +0x30 */
    f32 release;             /* +0x38: how long it stays on after its condition */
    f32 offTime;             /* +0x3c: how long its condition has been off */
    f32 time;                /* +0x40: how long a timed group has been on */
    u8 unknown44[0x48 - 0x44];
};

/* derived names: one of the frames a text is evaluated in, 16 bytes (not
 * traced) */
struct Frame00eeaed0 { /* derived name */
    u8 unknown0[0x10];
};

/* derived names: what a text is evaluated for (the owner FUN_00f0f1a0 and
 * its kin take), the frame in use at +0x28 */
struct Evaluator00eeaed0 { /* derived name */
    u8 unknown0[0x28];
    Frame00eeaed0 *frame; /* +0x28 */
};

/* derived names (leaf_00f0f040.cpp): the number, or the flag, a text
 * evaluates to; neither writes its result when the evaluation fails */
void FUN_00f0f1a0(void *owner, const char *text, f32 *out, void **unknown3, f32 fallback);
void FUN_00f0f700(void *owner, const char *text, bool fallback, bool *out, void **unknown4);

struct Player00ef0800 { /* derived name */
    u8 unknown0[0xa0];
    Object00efb0a0 *object; /* +0xa0 */
    u8 unknownA8[0x410 - 0xa8];
    Evaluator00eeaed0 evaluator; /* +0x410 */
    u8 unknown440[0x478 - 0x440];
    Frame00eeaed0 frames[4]; /* +0x478 */
    u8 unknown4b8[0x4];
    u8 frame; /* +0x4bc: the frame in use */
    u8 unknown4bd[0x740 - 0x4bd];
    Group00ef0800 groups[4]; /* +0x740 */
    u8 unknown860[0x988 - 0x860];
    u32 slotGroups[1]; /* +0x988, a nibble per slot */

    /* derived names: what a text evaluates to in the frame in use. Six
     * sites of the base have this sequence (the result set to the fallback
     * that is also passed, the frame stored at +0x438, the call): 0xeeaf58
     * and 0xeeb07c in FUN_00eeaed0; in FUN_00ee83f0 0xee8bb6 (`mov byte
     * [rbp-0x150], 1`, `mov edx, 1`, FUN_00f0f700) and 0xee8e29 (the same);
     * in FUN_00eeb270 0xeeba34 (`mov byte [rbp-0x70], 0`, `xor edx, edx`,
     * FUN_00f0f700) and 0xeebd1e (`mov dword [rbp-0x70], 0`, `vxorps xmm0`,
     * FUN_00f0f1a0). Three of those four add the evaluator's second result
     * to their place in the text after the call (0xee8bd2, 0xeeba43,
     * 0xeebd58): it is the length read, which FUN_00eeaed0 does not use. */
    bool flag(const char *text, bool fallback)
    {
        bool value = fallback;
        void *unknown;
        evaluator.frame = &frames[frame];
        FUN_00f0f700(&evaluator, text, fallback, &value, &unknown);
        return value;
    }

    f32 number(const char *text, f32 fallback)
    {
        f32 value = fallback;
        void *unknown;
        evaluator.frame = &frames[frame];
        FUN_00f0f1a0(&evaluator, text, &value, &unknown, fallback);
        return value;
    }
};

void FUN_00ef0800(Player00ef0800 *player, u32 group, bool set); /* derived name */

#endif
