/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1280.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x1ec and empties the reference
 * at +0x208; then the members are released, last first, and the base's
 * destructor FUN_00c1b7f0 runs as a tail call. FUN_0107b4f0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: 4129 bytes for the base's 4897 (round 698S): the two Track016d5668 at +0x1140
// and +0x12b0 are destroyed in one arraydestroy loop of stride 0x170 with Object016d5668's
// destructor inlined once and the loop kept; the base holds two straight-line inline copies
// (0x107a5c5: `mov [r14+0x12b0], r13`, r13 = 0x16d5678; 0x107a845: the same at +0x1140), as
// 11be310's Member016d65a8 pair. As two separate members the destructor stays two calls
// (3665 bytes). Everything else is the base's (the first difference is the register holding
// +0x208, r12 for r15, from the loop's extra live value)
Object016c1280::~Object016c1280()
{
    if (registry)
        registry->remove(this);
    if (active1ec != 0)
        active1ec = 0;
    held.clear();
}
