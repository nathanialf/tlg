/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry008e3780.h"
#include "tlg_game_object016b0468.h"

/* derived names: slot 7 of Object016b0468 (vtable 0x16b0468, its address at
 * 0x16b04b0): an object not registered yet, while the record at +0x80 of the
 * object at 0x57c9390 exists, is appended to the record's entries with the
 * value 1 (the record's registerEntry), then marked registered (+0x38
 * cleared and +0x3c set in one 8-byte store, 0x8ee2d4) and +0x5c cleared:
 * the state the destructor (leaf_008edf10.cpp) undoes */
void Object016b0468::FUN_001af750()
{
    if (registered)
        return;
    Manager008e1020 *manager = D_57c9390->breakables80;
    if (!manager)
        return;
    manager->registerEntry(this);
    unknown38 = 0;
    registered = 1;
    unknown5c = 0;
}
