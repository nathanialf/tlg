/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1c18.h"
#include "tlg_libc.h"

/* derived names: "SaveConfig"'s save: the game config at kind 0, 0x10 bytes */
int FUN_00a26000(Object016b1c18 *record)
{
    record->lock24.lock();
    const int result = FUN_00a26280(record, record->GameConfig.get(), 0, 0x10);
    record->lock24.unlock();
    return result;
}

/* derived names: "SavePerpetual"'s save: the 0x80000 bytes at +0x50 copied
 * into the block at +0x72000 first, then the perpetual data at kind 1,
 * 0x2000 bytes */
int FUN_00a26130(Object016b1c18 *record)
{
    record->lock24.lock();
    memcpy(static_cast<u8 *>(record->block40.get()) + 0x72000, record->unknown50, 0x80000);
    const int result = FUN_00a26280(record, record->PerpetualData.get(), 1, 0x2000);
    record->lock24.unlock();
    return result;
}

/* derived names: "SaveProgress"'s save: +0x58 set, then the game progress
 * at kind 3, 0x12000 bytes */
int FUN_00a26540(Object016b1c18 *record)
{
    record->lock24.lock();
    record->unknown58 = 1;
    const int result = FUN_00a26280(record, record->GameProgress.get(), 3, 0x12000);
    record->lock24.unlock();
    return result;
}
