/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aad50.h"

/* derived names: the complete destructor of Object016aad50
 * (tlg_game_object016aad50.h): the pool given up, each navigation point's
 * reference emptied by compare-and-swap under the array's lock (0x5079f0),
 * then the members released, last first, and the base's destructor. FUN_00507df0, slot 1, is the deleting one (it calls
 * this one). The destructor is the class's key function, so this file emits
 * the vtable. */
// NONMATCHING: 148/398 aligned in a mini, 1662 bytes for 1568 (round 2154C, one compile). Here one
// address of the pool's reference serves shutdown()'s compare-and-swap and the member's own
// destructor (formed at the top, kept and spilled); the base forms it inside the test (0x50780c)
// and reads [this + 0x188] afresh in the destructor (0x507aaf): the body reaches the reference by
// another path than the member's destructor.
Object016aad50::~Object016aad50()
{
    pool188.shutdown();
    SmallAnimalNaviPoint.lock.lock();
    for (unsigned i = 0; i < SmallAnimalNaviPoint.size(); ++i)
        SmallAnimalNaviPoint.at(i).clear();
    SmallAnimalNaviPoint.lock.unlock();
}
