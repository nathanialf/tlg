/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"

/* derived name: FUN_01395730, the base-object destructor of Object016b57c0
 * (tlg_game_multibase.h): the body is empty; the three vptrs stored, the
 * references at +0x78 and +0x70 released, then the bases' (Object016cc450's
 * reference at +0x38, the root's names). FUN_01395710, slot 1, is the
 * deleting one. */
Object016b57c0::~Object016b57c0() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01395700(Object016b57c0 *self) /* derived name */
{
    self->Object016b57c0::~Object016b57c0();
}
