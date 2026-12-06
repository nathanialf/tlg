/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d01a8.h"

/* derived name: FUN_0139dbd0, the base-object destructor (D2): the body is
 * empty; the members go, the last first. FUN_0139ddc0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016d01a8::~Object016d01a8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_0139ddb0(Object016d01a8 *self) /* derived name */
{
    self->Object016d01a8::~Object016d01a8();
}
