/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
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

struct Group00ef0800 { /* derived name */
    u8 unknown0[0x8];
    u32 rangeCount;           /* +0x8 */
    Range00ef0800 ranges[11]; /* +0xc */
    u8 unknown38[0x48 - 0x38];
};

struct Player00ef0800 { /* derived name */
    u8 unknown0[0x740];
    Group00ef0800 groups[4]; /* +0x740 */
    u8 unknown860[0x988 - 0x860];
    u32 slotGroups[1]; /* +0x988, a nibble per slot */
};

/* derived name: the next slot of a group's ranges, false past the last; the
 * cursor holds the range in its low half and the step into it in its high half */
static bool FUN_00ef0800_next(const Group00ef0800 *group, u32 *cursor, int *slot) /* derived name */
{
    const u32 index = *cursor & 0xffff;
    const u32 step = *cursor >> 16;
    if (index >= group->rangeCount)
        return false;
    const Range00ef0800 &range = group->ranges[index];
    int low = range.first;
    int high = range.last;
    if (high < low) {
        low = range.last;
        high = range.first;
    }
    *slot = low + step;
    if (*slot < high)
        *cursor = index | (step + 1) << 16;
    else
        *cursor = index + 1;
    return true;
}

/* derived name: one group's bit in every slot of its ranges set or cleared */
// NONMATCHING: 234 bytes for 233, the loop's structure equal and the group's bit now the base's 64-bit `shl r10, cl` (a 64-bit one shifted, kept to 32 bits); left: the base selects the set value (`cmovne r9d`) at entry before the first range test and saves rbx/rbp only, this build selects it after the cursor setup and saves r14 too (the set value as a local computed first is the lead)
void FUN_00ef0800(Player00ef0800 *player, u32 group, bool set) /* derived name */
{
    const u32 bit = u64(1) << group;
    const Group00ef0800 *ranges = &player->groups[group];
    u32 cursor = 0;
    int slot;
    if (!FUN_00ef0800_next(ranges, &cursor, &slot))
        return;
    do {
        const u32 index = slot;
        u32 &word = player->slotGroups[index >> 3];
        const u32 shift = (index & 7) * 4;
        u32 groups = (word >> shift) & 0xf;
        groups = (groups & ~bit) | (set ? bit : 0);
        word = (word & ~(0xfu << shift)) | ((groups & 0xf) << shift);
    } while (FUN_00ef0800_next(ranges, &cursor, &slot));
}
