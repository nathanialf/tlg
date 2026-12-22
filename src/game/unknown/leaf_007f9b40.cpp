/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

extern Name D_5819a00; /* derived name: the name at +0x268 at first (func_00805360.cpp) */

/* derived name: the first state again, as FUN_007ff680 puts it back, with
 * what the entries and the slots hold let go: each entry's first five
 * references, its values and its slots, each slot's node. */
void Object016ae1c0::FUN_007f9b40() /* derived name */
{
    references330.clear();
    references348.clear();
    names360.clear(0);
    names378.clear(0);
    for (unsigned i = 0; i < entries280.size(); ++i) {
        Entry016ae1c0 *entry = Entry016ae1c0::of(entries280.at(i).get());
        entry->unknown40.clear();
        entry->unknown48.clear();
        entry->unknown50.clear();
        entry->unknown58.clear();
        entry->unknown60.clear();
        entry->values78.clear();
        entry->slots90.clear();
    }
    for (unsigned i = 0; i < slots298.size(); ++i)
        Slot016ae1c0::of(slots298.at(i).get())->FUN_007f4cd0(table260);
    FUN_00804850();
    FUN_00804c70();
    names378.clear(0);
    names390.clear(0);
    unknown408 = 1;
    step320 = 0;
    unknown328 = 0;
    name26c = Name();
    name268 = D_5819a00;
    flags3c4 = 0;
    flags3c8 = 0;
}
