/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b4ce0.h"

/* derived names: the guide's list sorted, then its entries placed
 * (FUN_00875ee0 calls it twice, when the byte at +0xa1 of its object is
 * set): the entry at +0x18, when there is one, moved to the layout's
 * origin, and the list's entries from the layout's start, the first below
 * that entry, each the layout's spacing and its own height below the last;
 * an entry of state 7 stays, and so, with an entry at +0x18, does one not
 * of the list at +0x68 (+0xc4 clear). The byte at +0x9 cleared last. */
// NONMATCHING: 447 bytes for 433, the base's structure (two loops, one per
// arm of the entry at +0x18, over the list's range): the base sums the step
// first, (spacing + height) + y, where y outranks both loads (Reassociate:
// y read from memory after them, `vmovss xmm1, [rbp-0x44]` before the
// loads); the build ranks y's phi lowest, (y + spacing) + height. The start
// is stored once in the first arm (no early store of +0x30) and copied as
// two ints in the second (`mov eax, [rax+0x30]; vmovd xmm0, eax`). Round 1494C
void Object016b4ce0::arrange()
{
    FUN_00b16f00(array80.begin(), array80.end());
    if (held18.get()) {
        Place016b4ce0 origin = layout()->origin24;
        FUN_00b1a810(Entry016b4ce0::of(held18.get()), origin);
        Place016b4ce0 place = {layout()->left2C, layout()->top30};
        float y = Entry016b4ce0::of(held18.get())->height1F4 - layout()->rise3C + place.y;
        place.y = y;
        for (Ref00503fb0<Object016b9108> &reference : array80) {
            Entry016b4ce0 *entry = Entry016b4ce0::of(reference.get());
            if (entry->listC4 != 0 && entry->state10 != 7) {
                FUN_00b1a810(entry, place);
                y += layout()->spacing5C + entry->height1F4;
                place.y = y;
            }
        }
    } else {
        Place016b4ce0 place = {layout()->left2C, layout()->top30};
        float y = place.y;
        for (Ref00503fb0<Object016b9108> &reference : array80) {
            Entry016b4ce0 *entry = Entry016b4ce0::of(reference.get());
            if (entry->state10 != 7) {
                FUN_00b1a810(entry, place);
                y += layout()->spacing5C + entry->height1F4;
                place.y = y;
            }
        }
    }
    unknown9 = 0;
}
