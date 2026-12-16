/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cdeb0.h"

/* derived name: FUN_013835a0, the base-object destructor (D2): the five
 * references emptied, the first first, then the members released, the last
 * first, and the root's destructor in line. FUN_01383c80, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016cdeb0::~Object016cdeb0()
{
    rootParam.clear();
    spineRootParam.clear();
    spineParam.clear();
    neckParam.clear();
    headParam.clear();
}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01383590(Object016cdeb0 *self) /* derived name */
{
    self->Object016cdeb0::~Object016cdeb0();
}
