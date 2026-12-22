/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cabc8.h"

/* Object016cabc8's complete destructor FUN_01350030 tears the table down
 * (the member emptied, then the blocks released first to last, the head
 * stored after each); FUN_013500e0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016cabc8::~Object016cabc8() {}
