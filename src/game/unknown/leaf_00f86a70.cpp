/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016bfd90.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in, clears the int at +0x1e0 and empties the reference at +0x2a0;
 * then the members are released, last first, and the base's destructor
 * FUN_00c1b7f0 runs as a tail call. FUN_00f871b0, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
// NONMATCHING: the complete destructor: the register assignment differs from the start (`this` in rsi, the base's
// in r13; 1911 bytes for 1841). The deleting destructor is equal and claimed
Object016bfd90::~Object016bfd90()
{
    if (registry)
        registry->remove(this);
    if (active1e0 != 0) {
        for (int i = 0; i < 4; ++i)
            refs278[i].clear();
        if (object220)
            object220->release();
        object220 = 0;
        if (object228)
            object228->release();
        object228 = 0;
        active1e0 = 0;
    }
    held.clear();
}
