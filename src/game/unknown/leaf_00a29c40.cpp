/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1c88.h"

extern Object016b1c88 *D_5827308;

/* derived name: the complete destructor: the body clears the instance
 * pointer (`mov qword [0x5827308], 0`, between the base vptr's `lea` and its
 * store: the class's own vptr store is dead); no member has a destructor;
 * then the base's destructor is inlined (its vptr store, then the two
 * names). FUN_00a29cd0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016b1c88::~Object016b1c88()
{
    D_5827308 = 0;
}
