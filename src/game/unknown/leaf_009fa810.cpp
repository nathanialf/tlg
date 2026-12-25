/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1aa0.h"

/* derived name: no address in the base: the link puts it in line in FUN_00a156b0 (0xa1593a) and
 * FUN_00a15c80 (0xa15f11) */
Record009fa810::Record009fa810() : pair() {}

/* derived name: the record appended when both its pointers are set
 * (called from FUN_00a156b0 and FUN_00a15c80) */
void FUN_009fa810(Object016b1aa0 *self, const Record009fa810 &record)
{
    if (record.pair.first && record.pair.second)
        self->records40.pushOwned(record);
}
