/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1fd8.h"

/* derived name: the complete destructor (tlg_game_object016c1fd8.h): the
 * pool given up, then the reference released. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016c1fd8::~Object016c1fd8()
{
    pool.shutdown();
}
