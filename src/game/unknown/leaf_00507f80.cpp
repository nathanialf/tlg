/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_smallanimalnavipointmanager.h"

/* derived name: a navigation point taken out of the points under the array's
 * lock: looked for by a reference to it (raised at 0x50806e, dropped before
 * the index is tested, 0x508132), the last point put in its place
 * (removeUnordered, in line: its one caller over this class) */
void SmallAnimalNaviPointManager::FUN_00507f80(Object016aac80 *point)
{
    SmallAnimalNaviPoint.lock.lock();
    const int index = SmallAnimalNaviPoint.indexOf(Ref00503fb0<Object016b9108>(point));
    if (index >= 0)
        SmallAnimalNaviPoint.removeUnordered(index);
    SmallAnimalNaviPoint.lock.unlock();
}
