/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d48cd0.h"

/* derived name: the complete destructor, slot 0 of the vtable at 0x16ba570:
 * it stores the vtable, runs the destructors of its members in reverse
 * order, 0x134f620 on the array at +0x268 and on the one at +0x250, then
 * its base's destructor FUN_00c55550 (its row named for it, D15) as a tail
 * call. FUN_00d48d10, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object00d48cd0::~Object00d48cd0() {}
