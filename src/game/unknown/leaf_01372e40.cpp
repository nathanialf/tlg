/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01372e50.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name; leaf_00c57120.cpp */

/* derived name: FUN_01372e50, the base-object destructor (D2) of
 * Object016cc378: the nodes at +0x10 and +0x20 (root and panel) handed to FUN_00c57220 where
 * they are set, then the four references released, the last first.
 * FUN_01373220, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016cc378::~Object016cc378()
{
    if (root.get())
        FUN_00c57220(root.get());
    if (panel.get())
        FUN_00c57220(panel.get());
}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01372e40(Object016cc378 *self) /* derived name */
{
    self->Object016cc378::~Object016cc378();
}
