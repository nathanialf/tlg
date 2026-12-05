/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be610.h"

/* derived name: the complete destructor: the table emptied, the four
 * referenced objects dropped (each one set), the last first, the buffer
 * deleted, then the table's own destructor (its blocks freed). FUN_00ea4f60,
 * slot 1, is the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016be610::~Object016be610()
{
    entries8.clear();
    for (int i = 3; i >= 0; --i)
        if (references1028[i])
            references1028[i]->removeReference();
    delete[] buffer1048;
}
