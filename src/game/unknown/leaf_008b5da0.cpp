/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry008e3780.h"
#include "tlg_game_object016aff88.h"
#include "tlg_game_target004ad600.h"

/* derived names: slot 7 of Object016aff88 (vtable 0x16aff88, its address at
 * 0x16affd0): an object not registered yet, while the record at +0x80 of the
 * object at 0x57c9390 exists, is entered in the record's breakables once (the
 * record's registerBreakable) and marked registered, which slot 8
 * (FUN_008b6370) undoes */
void Object016aff88::FUN_001af750()
{
    if (unknown64)
        return;
    Manager008e1020 *manager = D_57c9390->unknown80;
    if (!manager)
        return;
    manager->registerBreakable(this);
    unknown64 = 1;
}
