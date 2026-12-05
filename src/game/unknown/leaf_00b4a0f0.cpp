/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b62b0.h"

/* derived name: the complete destructor: each component of the type at
 * 0x5833be8 handed to the world (FUN_01370460), the components scanned
 * under the reader count and the call made with it dropped; then slot 47
 * with 0, the members released, last first, and Object016aed28's
 * destructor. FUN_00b4a370, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
// NONMATCHING: 151/160 in the module (0.944), one residual: the base calls Object016aed28's destructor and returns
// (`call 0x83df00; ...; ret`), here a tail jump: in the base a local's address (the scan's `next`) escaped when
// the unit marked tail calls, so the scan was out of line in the unit and inlined only by the link (NOTES:
// TailRecursionElimination, two-stage build); the D0 FUN_00b4a370 is equal.
Object016b62b0::~Object016b62b0()
{
    unsigned next = 0;
    for (Component00503fb0 *component = nextComponent(D_5833be8, next); component;
         component = nextComponent(D_5833be8, next))
        FUN_01370460(D_5938c40->world, component);
    slot47(0);
}
