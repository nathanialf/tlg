/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1e98.h"

/* derived name: the pointer to the one object (the script functions read
 * it, leaf_00a44f20.cpp and its neighbours) */
extern Object016b1e98 *D_5827b50;

/* derived name: the complete destructor: the two arrays at +0x5be8 and
 * +0x5c00 emptied to no capacity, the reference at +0x5f28 emptied (the
 * exchange with 0), the mutex destroyed and the pointer at 0x5827b50
 * cleared; then the members released, last first, and Object016c81c0's
 * complete destructor (the tail jump to 0xd687e0). FUN_00a44a90 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b1e98::~Object016b1e98()
{
    values5be8.clear();
    values5c00.clear();
    held5f28.clear();
    mutex.destroy();
    D_5827b50 = 0;
}
