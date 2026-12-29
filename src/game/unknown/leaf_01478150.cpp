/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1d50.h"

/* derived name: FUN_01478390, the base-object destructor (D2): the body is
 * empty; the members are destroyed last to first (the member at +0x260 and
 * the arrays' blocks released, the five names dropped). FUN_01478160, slot
 * 1, is the deleting one. The destructor is the class's key function, so
 * this file emits the vtable. */
Object016c1d50::~Object016c1d50() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01478150(Object016c1d50 *self) /* derived name */
{
    self->Object016c1d50::~Object016c1d50();
}
