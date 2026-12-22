/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_smallanimalnavipointmanager.h"

/* 0x5073e0: the base made, the members empty or set, then a value-
 * initialised Object016cae70 made and held at +0x110 */
SmallAnimalNaviPointManager::SmallAnimalNaviPointManager(const Name &name)
    : Object016c81c0(name, 0xffffffff, 0, 0), unknownf0(0), unknown180(0), smallAnimalDebugDisp(0)
{
    unknownc8 = 0;
    condorInterrestRange = 4.0f;
    unknownd0 = 0;
    unknown110.set(new Object016cae70());
}
