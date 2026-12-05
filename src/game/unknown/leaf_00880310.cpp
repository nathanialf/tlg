/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af2d8.h"

/* derived name: the complete destructor: the members released, last first
 * (the arrays of entries and of polymorphic elements emptied in line), then
 * Object016c81c0's complete destructor (the tail jump to 0xd687e0).
 * FUN_00880bc0 is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
// NONMATCHING: 1498 bytes against 2213: the two groups' entries (+0xc8,
// +0xa8) are emptied by two calls to the arrays' destructor, which the base
// holds in line twice; the rest is the base's (with the arrays of distinct
// element types it is equal, but the constructor resets both through
// FUN_01372960, one instantiation, so the type is one)
Object016af2d8::~Object016af2d8() {}
