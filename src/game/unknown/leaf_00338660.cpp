/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"

/* derived names: a script C function: reads its first argument as an object
 * through FUN_00c8c290, the condor when it is of the type D_57cc6c8 points
 * to, and its second, a path when it is of the type D_57dad78 points to;
 * with both, the path is attached to the condor and kept (FUN_00338370).
 * Returns 0 (no results). */
void FUN_00338370(Object016a8430 *condor, Object016ab1d8 *path); /* derived name */

int FUN_00338660(lua_State *state) /* derived name */
{
    Object016b9108 *first = 0;
    ArgumentReader00c8c290 firstReader(state);
    FUN_00c8c290(&firstReader, &first);
    Object016a8430 *condor = first ? Object016a8430::cast(first) : 0;
    Object016b9108 *second = 0;
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    Object016ab1d8 *path =
        second ? (second->isKindOf(D_57dad78) ? static_cast<Object016ab1d8 *>(second) : 0) : 0;
    if (condor && path)
        FUN_00338370(condor, path);
    return 0;
}
