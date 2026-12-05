/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bd480.h"

/* derived name: the complete destructor: the records' shared objects
 * dropped column by column (the second row's only while +0x444 is set), the
 * buffers at +0x4f0 and +0x4e0 deleted, then the members released, last
 * first, then the base's destructor FUN_00bc3780 runs as a tail call.
 * FUN_00df9d60, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016bd480::~Object016bd480()
{
    for (int i = 0; i < 3; ++i) {
        records20[0][i].shared.reset();
        if (unknown444)
            records20[1][i].shared.reset();
    }
    delete[] buffer4f0;
    delete[] buffer4e0;
}
