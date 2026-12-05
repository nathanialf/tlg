/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdc60.h"

/* derived name: the file system's destructor, its key function, so this unit
 * emits the vtable with it (the complete destructor 0xe5d180 is aliased to
 * the base-object one; the deleting one 0xe5d2b0 calls it): Fios shut down
 * (sceFiosTerminate), then the members torn down, the table of handles at
 * +0xb0 cleared and its blocks freed, the name at +0xa4 released. */
Object016bdc60::~Object016bdc60()
{
    sceFiosTerminate();
}
