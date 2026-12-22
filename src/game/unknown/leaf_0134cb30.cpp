/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7560.h"

// NONMATCHING: FUN_0134cb30, 657 bytes as the base's, `this` in r14 where the base has it in r15 and the
// references' pointer in r15 where it has r14, all else equal (in a module with leaf_00cb65f0.cpp and
// leaf_00ebf3f0.cpp through both stages, and with all in one unit; the two references at +0x190 as an
// array give the same); single-unit 452 bytes, the base's destructor and the block release calls.
/* derived name: FUN_0134cb30, the base-object destructor (D2): the body is
 * empty; the members are released last to first, then the base's
 * destructor in line. FUN_0134cdd0, slot 1, is the deleting one. The complete one,
 * FUN_0134cb20, is leaf_0134cb20.cpp's stand-in. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016c7560::~Object016c7560() {}
