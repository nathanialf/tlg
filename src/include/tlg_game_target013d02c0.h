/* src/include/tlg_game_target013d02c0.h: the target whose nearest open
 * segment end FUN_007a4c40 finds (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_TARGET013D02C0_H
#define TLG_GAME_TARGET013D02C0_H

#include "tlg_game_array.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a segment of the target's list, 0x90 bytes: its two ends
 * and, for each end, whether it may be taken (+0x58, +0x5c); the rest is
 * not traced */
struct Segment007a4c40 { /* derived name */
    Float4 ends[2];      /* +0x0 */
    u8 unknown20[0x38];
    int open[2]; /* +0x58 */
    u8 unknown60[0x30];
};

/* derived names: the target: its segments at +0x18, their count at +0x20 (an array)
 * and the farthest an end may be at +0x38; the rest is not traced */
struct Target013d02c0 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<Segment007a4c40> segments; /* +0x18 */
    u8 unknown30[0x8];
    float range; /* +0x38 */
};

/* derived name: the nearest open end (leaf_007a4c40.cpp) */
int FUN_007a4c40(Target013d02c0 *target, const Float4 *point, const int *skipped,
                 unsigned skippedCount, int *index, int *end);

/* derived name: the nearest end whose flag is not set (leaf_007a4fa0.cpp) */
int FUN_007a4fa0(Target013d02c0 *target, float x, float y, float z, const int *skipped,
                 unsigned skippedCount, int *index, int *end);

/* derived name: whether a list of indices holds one, the value by reference as Array05943280's
 * contains() takes it (0x7a4ff2 to 0x7a500c, FUN_007a4fa0; 0x7a4ca2 to 0x7a4cbc, FUN_007a4c40) */
static inline bool contains(const int *values, unsigned count, const unsigned &value)
{
    for (unsigned i = 0; i < count; ++i)
        if (values[i] == value)
            return true;
    return false;
}

#endif
