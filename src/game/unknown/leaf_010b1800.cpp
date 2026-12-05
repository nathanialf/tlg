/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1400.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x1f4 and empties the reference
 * at +0x210; then the members are released, last first, and the base's
 * destructor FUN_00c1b7f0 runs as a tail call. FUN_010b36f0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: the list's destructor (NamedValueList013883d0<10>) stays a call, unrolled out of line; the base inlines it as a rolled loop (`[r14+rbx+0x30c]; add rbx, -8; cmp rbx, -0x50`), D58's unroll question (cookbook 1262); 7835 of 7905 bytes, everything else in the base's order
Object016c1400::~Object016c1400()
{
    if (registry)
        registry->remove(this);
    if (active1f4 != 0)
        active1f4 = 0;
    held.clear();
}
