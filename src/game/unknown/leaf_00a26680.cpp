/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1c18.h"

/* derived names: "SaveOldData"'s save (FUN_001b2f20): the object it is given
 * at kind 1, at 0x42000, where FUN_00a267c0 reads it back, under the record's
 * lock */
int FUN_00a26680(Object016b1c18 *record, Object016b9108 *data)
{
    record->lock24.lock();
    const int result = FUN_00a26280(record, data, 1, 0x42000);
    record->lock24.unlock();
    return result;
}
