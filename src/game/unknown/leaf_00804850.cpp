/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: an entry held by pointer: six counted references another
 * thread may replace from +0x40; the rest is not traced */
struct Entry00804850 { /* derived name */
    u8 unknown0[0x40];
    AtomicRef0045c470<Object016b9108> unknown40; /* +0x40 */
    AtomicRef0045c470<Object016b9108> unknown48; /* +0x48 */
    AtomicRef0045c470<Object016b9108> unknown50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> unknown58; /* +0x58 */
    AtomicRef0045c470<Object016b9108> unknown60; /* +0x60 */
    AtomicRef0045c470<Object016b9108> unknown68; /* +0x68 */
};

/* derived names: the entries at +0x280 (FUN_007f9b40, FUN_007fa080 and
 * FUN_007ff680 call this); the class is not traced */
struct Owner00804850 { /* derived name */
    u8 unknown0[0x280];
    Array05943280<Entry00804850 *> entries; /* +0x280 */
};

/* derived names: every entry's six references emptied in turn */
void FUN_00804850(Owner00804850 *self) /* derived name */
{
    for (unsigned i = 0; i < self->entries.size(); ++i) {
        Entry00804850 *entry = self->entries.at(i);
        entry->unknown40.clear();
        entry->unknown48.clear();
        entry->unknown50.clear();
        entry->unknown58.clear();
        entry->unknown60.clear();
        entry->unknown68.clear();
    }
}
