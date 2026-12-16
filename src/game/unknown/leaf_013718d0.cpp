/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af0f8.h"

/* derived name: FUN_013718e0, the base-object destructor (D2): the body is
 * empty. FUN_01371ab0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016af0f8::~Object016af0f8() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_013718d0(Object016af0f8 *self) /* derived name */
{
    self->Object016af0f8::~Object016af0f8();
}
