/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9e98.h"

/* derived names: the projector's complete destructor (slot 0 of the vtable
 * at 0x16b9e98), its own body empty, so the base destructor 0xc55550 runs as
 * a tail call; slot 1 (0xd0b800) is the deleting one, calling 0xc55550
 * before operator delete. The destructor is the class's key function, so
 * this file emits the vtable. */
Object016b9e98::~Object016b9e98() {}
