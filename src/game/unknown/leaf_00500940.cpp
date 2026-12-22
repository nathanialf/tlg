/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aaa40.h"
#include "tlg_game_smallanimalnavipointmanager.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016ab1d8.h"

extern Type00503fb0 *D_57dad78; /* derived name: the path's type (Object016ab1d8's) */

/* derived name: the constructor (FUN_00500940, called by the creator
 * FUN_005007b0 and by the constructors of the classes over it): the base's
 * constructor, the fields (the three arrays each read the thread's heap for
 * their owner's index), a path made into +0x128, slot 9 (reset()) called,
 * the two debug pools made when the manager's mode is 1 (each with bit 1 of
 * its +0x100 cleared), then the request array emptied */
Object016aaa40::Object016aaa40(const Name &name)
    : Object016a9990(name), unknown110(0), unknown130(0), unknown180(0), naviSensorRangeR(30.0f),
      cullingPlayerDistance(-1.0f)
{
    path.set(FUN_00cbc5a0(D_5945a38, D_57dad78, Name(), 0));
    reset();
    if (D_57c9390->managerc8->smallAnimalDebugDisp == 1) {
        FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool190), 0, 0);
        pool190.get()->flags &= ~2;
        FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool198), 0, 0);
        pool198.get()->flags &= ~2;
    }
    RequestControlCommands.clear(0);
}
