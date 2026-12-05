/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

/* derived names: every entry's six references emptied in turn */
void Object016ae1c0::FUN_00804850() /* derived name */
{
    for (unsigned i = 0; i < entries280.size(); ++i) {
        Entry016ae1c0 *entry = Entry016ae1c0::of(entries280.at(i).get());
        entry->unknown40.clear();
        entry->unknown48.clear();
        entry->unknown50.clear();
        entry->unknown58.clear();
        entry->unknown60.clear();
        entry->unknown68.clear();
    }
}
