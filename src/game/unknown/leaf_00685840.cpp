/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac3a8.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name */

/* derived name: the complete destructor FUN_00685840: the references at
 * +0x2a0 and +0x290 taken out of the node's children under the world's write
 * lock, the node handed to FUN_00c57220; the members are released, last
 * first, and the base's destructor 0x83df00 runs as a tail call.
 * FUN_00685a20, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016ac3a8::~Object016ac3a8()
{
    removeLocked(ref2a0.get());
    removeLocked(ref290.get());
    FUN_00c57220(this);
}
