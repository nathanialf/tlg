/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1fa8.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16d1fa8 (tlg_game_object016d1fa8.h, stored by its constructor
 * FUN_00cf9e30): it stores the vtable, the vertex list releases its heap
 * block at +0xc8 (FUN_00ebf3f0, tlg_game_block.h), then it tail-calls its
 * base's destructor (0xcf7fb0). FUN_013b36d0, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016d1fa8::~Object016d1fa8() {}
