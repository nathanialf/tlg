/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0b08.h"

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first (the four references, the array of records, the two
 * shared references), then the base's destructor FUN_00ca38f0 runs as a
 * tail call. FUN_00903c70, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016b0b08::~Object016b0b08() {}
