/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_slots00370c20.h"
#include "tlg_game_string01331840.h"

/* derived name: takes the first of the 64 numbers not in use, marks it and
 * appends the name "<base>_<number>" with it; the appended slot's name, or 0
 * when every number is taken */
// NONMATCHING: 97/149, 540 bytes for 542 (round 1525B, one compile): the search, the mark, the text and the
// append are the base's; left: (1) the slot's word at +0x10 is stored 0 at rbp-0x1040 before the format call and
// read back after it (`mov rsi, [rbp-0x1040]`), 8 bytes right below the text (-0x1038): a local of 0x1010 bytes
// whose text's address escapes, its first word the cleared one, not yet typed (here the constant 0 is stored);
// (2) the name's release at an address formed again (`shl rcx, 5` in the release's block), the open class of
// leaf_00a12740.cpp's FUN_00a12560; (3) the returned slot's address as `shl r12, 3; add r12, [r14]` after the
// copy, and the guard's pointer kept in rsi on the path with no free number
Name *FUN_00370c20(Slots00370c20 *slots)
{
    for (u64 number = 0; number < 64; ++number) {
        const u64 bit = u64(1) << number;
        if (!(slots->used & bit)) {
            slots->used |= bit;
            Slot00370c20 slot;
            String01331840 text;
            FUN_01331840(&text, "%s_%d", slots->base.string(), number);
            slot.name = Name(text);
            slot.number = number;
            const unsigned index = slots->slots.size();
            slots->slots.pushOwned(slot);
            return &slots->slots.at(index).name;
        }
    }
    return 0;
}
