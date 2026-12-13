/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

/* FUN_00eb2de0: slot 5 of Object00eb2af0 (its vtable's pointer, the
 * reference at 0xeb2ddc): under the record's lock (+0x70 of the record at
 * +0x28, read once before the lock), the first body's collision caches
 * rebuilt in the first world when the count at +0x30 is 0 (`cmp dword
 * [rax+0x30], 0`, then the id at +0x34 and the world at +0x38 of the
 * record to 0x5bf80) */
void Object00eb2af0::slot5()
{
    Record00eb2af0 *record = record28;
    record->lock.lock();
    if (unknown30 == 0)
        record->world->FUN_0005bf80(bodyIds[0].value);
    record->lock.unlock();
}
