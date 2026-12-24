/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_slots00370c20.h"
#include "tlg_game_string01331840.h"

/* derived name: takes the first of the 64 numbers not in use, marks it and
 * appends the name "<base>_<number>" with it; the appended slot's name, or 0
 * when every number is taken */
// NONMATCHING: 546 bytes of 542, 138 of 145 instructions aligned (a mini of 448 units, round 2428E). The append
// returns the slot (0x370de3 to 0x370dee). Left: the slot's word at +0x10 is stored 0 in the frame ahead of the
// text's call (0x370c90) and read from there for the copy (0x370dd7); here the constant is stored. The word below the
// text is a local of its own at the other sites read (0xf3bd3a, 0xf8c82b, 0x12add88), so it is the slot's;
// FUN_00370820 stores 1 into it (0x370be5)
Name *FUN_00370c20(Slots00370c20 *slots)
{
    for (u64 number = 0; number < 64; ++number) {
        const u64 bit = u64(1) << number;
        if (!(slots->used & bit)) {
            slots->used |= bit;
            Slot00370c20 slot;
            String01331840 text("%s_%d", slots->base.string(), number);
            slot.name = Name(text);
            slot.number = number;
            return &slots->slots.pushOwned(slot).name;
        }
    }
    return 0;
}
