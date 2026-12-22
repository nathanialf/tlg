/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_view01336680.h"

/* derived names: the record made to hold one entry: its reference set to
 * the object, its records emptied and one record appended with the two
 * floats and the int in its key (the record's box made empty by its
 * constructor), then the record handed to FUN_00c20c00 with the current
 * view's holder at +0x31e30 (picked as FUN_01336680 picks it). Called by
 * FUN_009fa9f0 (0x9fcca0). */
void FUN_00a00010(Object016c70d0 *record, Object016b9108 *object, float unknown0, float unknown4,
                  int unknown8)
{
    Record00217500 entry;
    entry.unknown30.unknown0 = unknown0;
    entry.unknown30.unknown4 = unknown4;
    entry.unknown30.unknown8 = unknown8;
    record->held10.set(object);
    record->records30.removeAll();
    record->records30.push(entry);
    FUN_00c20c00(&D_57c9390->currentView()->holder31e30, record);
}
