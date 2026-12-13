/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac218.h"

/* derived name: the complete destructor FUN_00684c00: the shared reference
 * emptied by compare-and-swap; the members are released, last first, and
 * the base's destructor 0x83df00 runs as a tail call. FUN_00684e80, slot 1,
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016ac218::~Object016ac218()
{
    shared5e0.clear();
}
