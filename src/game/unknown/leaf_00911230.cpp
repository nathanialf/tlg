/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00911230: the append under the lock, written with contains() and push() it was 4/112 in the module and its out-of-line push() over Object016b9108 references took FUN_00b16e40's body (that row became a jump), so it stays on addUnique(); the residual is not worked. */
#include "tlg_game_objects057c9390.h"

/* derived name: the object added to the owner's list unless it is there
 * already, under the list's lock (a temporary counted reference held for the add;
 * the lock read again for the unlock, 0x9113d2) */
void FUN_00911230(Objects057c9390 *owner, Object016b9108 *object) /* derived name */
{
    owner->lock118->lock();
    owner->objectsb0.addUnique(Ref00503fb0<Object016b9108>(object));
    owner->lock118->unlock();
}
