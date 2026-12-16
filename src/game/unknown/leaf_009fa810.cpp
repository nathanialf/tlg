/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record009fa810.h"

/* derived name: the record appended when both its pointers are set
 * (called from FUN_00a156b0 and FUN_00a15c80) */
void FUN_009fa810(Holder009fa810 *self, const Record009fa810 &record)
{
    if (record.pair.first && record.pair.second)
        self->records.pushOwned(record);
}
