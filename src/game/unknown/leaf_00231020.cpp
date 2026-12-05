/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7978.h"

void FUN_002307d0(Object016a7978 *self); /* derived name */
void FUN_00c57220(Object016b9108 *node); /* derived name */

/* derived names: after FUN_002307d0, each entry that holds a node hands it
 * to FUN_00c57220 and empties its reference by compare-and-swap (the array
 * read again after the call), then every entry is destroyed and the count
 * cleared. */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 365 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00231020(Object016a7978 *self) /* derived name */
{
    FUN_002307d0(self);
    for (unsigned i = 0; i < self->entries.size(); ++i) {
        if (self->entries.at(i).node.get()) {
            FUN_00c57220(self->entries.at(i).node.get());
            self->entries.at(i).node.clear();
        }
    }
    self->entries.removeAll();
}
