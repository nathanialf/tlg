/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d23a8.h"

/* derived names: the complete destructor: the buffer reset, then destroyed (its
 * second reset), then the
 * base's destructor inlined (its vptr store, then the two names).
 * FUN_013b9a60, slot 1, is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016d23a8::~Object016d23a8()
{
    data.reset();
}
