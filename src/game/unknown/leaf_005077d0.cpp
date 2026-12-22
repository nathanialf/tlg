/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_smallanimalnavipointmanager.h"

/* derived names: the pool given up, then each navigation point's reference
 * emptied by compare-and-swap under the array's lock. A member of its own:
 * the base's destructor, which holds it in line, forms the pool's and the
 * points' addresses again for the members it releases (0x507aaf, 0x507db8);
 * a body of the destructor's own shares them. */
void SmallAnimalNaviPointManager::shutdown()
{
    pool188.shutdown();
    SmallAnimalNaviPoint.lock.lock();
    for (unsigned i = 0; i < SmallAnimalNaviPoint.size(); ++i)
        SmallAnimalNaviPoint[i].clear();
    SmallAnimalNaviPoint.lock.unlock();
}

/* derived names: the complete destructor of SmallAnimalNaviPointManager
 * (tlg_game_smallanimalnavipointmanager.h): the manager shut down, then the
 * members released, last first, and the base's destructor. FUN_00507df0,
 * slot 1, is the deleting one (it calls
 * this one). The destructor is the class's key function, so this file emits
 * the vtable. */
// NONMATCHING: 802 bytes for 1568, the member above a call (756 bytes, out of line). Its code is the
// base's 0x5077fc to 0x507aab register for register but for the index (`movsxd` of an at(int) in the
// base), and the rest of the destructor is the base's after it (round 2156C, two compiles). The base's
// link inlined an externally defined member with one use; this link keeps such a member external
// (cookbook 13701). Defined in the class it is inlined at the unit stage and shares the addresses again
// (1610 bytes).
SmallAnimalNaviPointManager::~SmallAnimalNaviPointManager()
{
    shutdown();
}
