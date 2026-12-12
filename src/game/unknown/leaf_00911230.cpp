/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objects057c9390.h"

// NONMATCHING: 78/119 single unit, 447 bytes as the base's (round 1787E, 2 compiles). Round 1791E (a mini
// with func_00c14bc0.cpp, the raise's unit: 463 bytes, 56/121): the copy's raise is then in line
// as the base's (0x911359), so the single unit's call there is the unit stage's only. The one
// divergence, read at instruction 25 (0x911294, `je 0x911323`): the base's search, on a hit, jumps
// to the temporary reference's release (0x911323: `test r15, r15; je; lea rbx, [r15+8]; jmp
// 0x91136a`), and after the append the slot's raise falls into that same release (0x91136a to
// 0x9113cd), all BEFORE the unlock, which is a tail jump (0x9113d2..0x9113ea); here the local
// lives to the end of the body, so the unlock is a call and the release follows it. Lead: a form
// whose counted reference ends before the unlock statement with no block scope made for it (the
// lock taken and given back by an object whose destructor runs after the reference's, or the
// reference a temporary of the add's full expression with the add in line).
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
