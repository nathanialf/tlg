/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_savedobject.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_5826eb0;

/* derived names: "LoadProgress"'s load (FUN_001b2ef0): under the record's
 * lock, the object saved at kind 3, at 0x12000 (FUN_00a26540), read back; where
 * it is a game progress it becomes the record's, and the 0x20000 bytes of the
 * image at 0x52000 are copied to the buffer at +0x48. 1 when it was loaded */
int FUN_00a26970(Object016b1c18 *record)
{
    record->lock24.lock();
    int loaded = 0;
    Object016b9108 *object = readSavedObject(record, 3, 0x12000);
    if (object && object->isKindOf(D_5826eb0)) {
        record->GameProgress.set(static_cast<Object016ce240 *>(object));
        memcpy(record->unknown48, static_cast<const u8 *>(record->block40.get()) + 0x52000,
               0x20000);
        loaded = 1;
    }
    record->lock24.unlock();
    return loaded;
}
