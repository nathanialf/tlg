/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_slots00370c20.h"
#include "tlg_game_string01331840.h"

/* derived name: takes the first of the 64 numbers not in use, marks it and
 * appends the name "<base>_<number>" with it; the appended slot's name, or 0
 * when every number is taken. The text is a temporary of the name's statement:
 * the slot is cleared ahead of its call (0x370c90, 0x370ca9), and the returned
 * address is whole ahead of the name's release (0x370dee, 0x370dff) */
Name *FUN_00370c20(Slots00370c20 *slots)
{
    for (u64 number = 0; number < 64; ++number) {
        const u64 bit = u64(1) << number;
        if (!(slots->used & bit)) {
            slots->used |= bit;
            Slot00370c20 slot;
            static_cast<Name &>(slot) = Name(String01331840("%s_%d", slots->base.string(), number));
            slot.number = number;
            return &slots->slots.pushOwned(slot);
        }
    }
    return 0;
}
