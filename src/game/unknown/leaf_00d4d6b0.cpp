/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba730.h"

/* derived name: the complete destructor FUN_00d4d6b0: the index handed to
 * FUN_00b88940 with the record at +0x45f0 of D_5835fb0 when it is not
 * negative; the members are released, last first, then the base's
 * destructor 0xd237d0 (Object016ba190's) runs as a tail call. FUN_00d4db40, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ba730::~Object016ba730()
{
    if (index160 >= 0)
        FUN_00b88940(&D_5835fb0->record45f0, index160);
}
