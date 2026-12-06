/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d75d0.h"

/* derived name: FUN_01483140, the base-object destructor (D2) of Object016d7690:
 * the body is empty; the reference at +0x20 is released, then the base's
 * destructor (FUN_01483270, below), inlined here, releases
 * the one at +0x10. FUN_01483120, slot 1, is the deleting one. The destructor
 * is the class's key function, so this file emits the vtable. */
Object016d7690::~Object016d7690() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01483110(Object016d7690 *self) /* derived name */
{
    self->Object016d7690::~Object016d7690();
}

/* derived name: FUN_01483270, the destructor of the base, Object016d75d0: the body
 * is empty; the reference at +0x10 is released. FUN_01483300, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits that vtable too. In this unit because Object016d7690's destructor
 * holds its body at the unit's stage: with the base's destructor in another
 * unit the deleting destructor above takes Object016d7690's destructor in
 * line (172 bytes for the base's 28), where the base calls it. */
Object016d75d0::~Object016d75d0() {}
