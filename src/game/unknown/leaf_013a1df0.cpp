/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d05f8.h"

/* derived name: FUN_013a1e00, the base-object destructor (D2) of
 * Object016d05f8: the two names let go and the two references emptied by
 * an exchange, then the members go, the last first: the block, the
 * references and the names again. FUN_013a2160, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016d05f8::~Object016d05f8()
{
    name8.release();
    namec.release();
    held10.clear();
    held18.clear();
}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_013a1df0(Object016d05f8 *self) /* derived name */
{
    self->Object016d05f8::~Object016d05f8();
}
