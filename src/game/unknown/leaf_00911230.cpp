/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objects057c9390.h"

// NONMATCHING: 78/119 single unit, 447 bytes as the base's (round 1787E, 2 compiles): the elements
// typed Navmesh (tlg_game_objects057c9390.h), so contains() and push() are this list's own instances and
// both are taken in line (addUnique() over them stays a call: two call sites in the object, +0x63 and
// +0xce, so no last-call bonus; 268 bytes; what duplicates it not read). One divergence: the base drops the temporary
// reference (0x911323, 0x911359..0x9113cd) BEFORE the unlock (0x9113d2), this local lives to the end
// of the body, after it. Lead: the temporary inside the add's own full expression with its body in
// line at the unit stage (the addUnique(Ref(navmesh)) form, whose cost keeps it out of line here).

/* derived name: the navmesh added to the owner's list unless it is there
 * already, under the list's lock (a temporary counted reference held for the add;
 * the lock read again for the unlock, 0x9113d2) */
void FUN_00911230(Objects057c9390 *owner, Navmesh *navmesh) /* derived name */
{
    owner->lock118->lock();
    Ref00503fb0<Navmesh> held(navmesh);
    if (!owner->objectsb0.contains(held))
        owner->objectsb0.push(held);
    owner->lock118->unlock();
}
