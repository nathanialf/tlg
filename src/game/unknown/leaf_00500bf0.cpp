/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016aaa40.h"

/* derived name: the complete destructor: the object taken out of what the
 * object at 0x57c9390 holds at +0xc8, the two pools given up (the one at
 * +0x198 first), the path at +0x128, when there is one, stopped and
 * emptied, slot 28 called through the vtable, then the members released,
 * last first, and Object016a9990's destructor (`jmp 0x42ca10`).
 * FUN_00501420 is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016aaa40::~Object016aaa40()
{
    if (SmallAnimalNaviPointManager *manager = D_57c9390->smallAnimals())
        manager->FUN_00507e10(this);
    pool198.shutdown();
    pool190.shutdown();
    if (path.get()) {
        FUN_00516350(path.get());
        path.clear();
    }
    FUN_00502f90();
}
