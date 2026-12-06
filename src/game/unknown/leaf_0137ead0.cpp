/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include "tlg_game_object016b1308.h"

/* derived name: FUN_0137ed70, the base-object destructor (D2) of the class
 * whose vtable is at 0x16b1308 (tlg_game_object016b1308.h): the body is
 * empty; the six references from +0xa0 down, the two arrays (in line) and
 * the reference at +0x40 go, then the bases'. FUN_0137eae0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b1308::~Object016b1308() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0137ead0(Object016b1308 *self) /* derived name */
{
    self->Object016b1308::~Object016b1308();
}
