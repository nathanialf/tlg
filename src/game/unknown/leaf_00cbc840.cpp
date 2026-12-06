/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: one step of a walk over linked objects that keeps the
 * objects it has been to in an array: the object is appended to the visited
 * array, then the walk's body, FUN_00cb6720, is entered for it with the same
 * four arguments as a tail call. FUN_00cb6720 looks each neighbour up in the
 * array and calls this for the ones not found (0xcb6f10 to 0xcb6f34); the
 * dump at FUN_013adb90 starts the walk with an empty array of its own and
 * the flag 1 (0x13ae48a). Class unknown. */
struct Object00cbc840; /* derived name */

void FUN_00cb6720(Object00cbc840 *object, int mode, Array05943280<Object00cbc840 *> *visited,
                  int flag);

void FUN_00cbc840(Object00cbc840 *object, int mode, Array05943280<Object00cbc840 *> *visited,
                  int flag)
{
    visited->push(object);
    FUN_00cb6720(object, mode, visited, flag);
}
