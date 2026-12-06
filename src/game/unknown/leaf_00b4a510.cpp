/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b62b0.h"

/* derived name: slot 9 (its pointer at 0x16b6308): each component of the
 * type at 0x5833be8 handed to the world (FUN_01370460), the components
 * scanned under the reader count, then slot 47 with 0: the destructor's
 * body without the teardown */
// NONMATCHING: 87/89 in a probe with func_00503fb0.cpp, one residual: the base calls slot 47 and returns
// (`call [rax+0x178]; ...; ret`), here a tail jump: the destructor's class (leaf_00b4a0f0.cpp; cookbook 2126):
// in the base the scan's `next` escaped into an out-of-line nextComponent when stage 1 marked tail calls
void Object016b62b0::slot9()
{
    unsigned next = 0;
    for (Component00503fb0 *component = nextComponent(D_5833be8, next); component;
         component = nextComponent(D_5833be8, next))
        FUN_01370460(D_5938c40->world, component);
    slot47(0);
}
