/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* derived names: brings the world up to date (FUN_00d8d490, a tail call; the
 * world at +0x108 of the object 0x5938c40 holds); slot 5 of the vtable at
 * 0x16d08e0 (its pointer at 0x16d0918), one of the 109 vtables whose slot 0 is
 * the destructor of Object013a6a50 (FUN_013a6a50). The object itself is not
 * read. */
class Object013a6a50; /* derived name */

void FUN_00d8d490(World05938c40 *world); /* derived name */

void FUN_013a37e0(Object013a6a50 *) /* derived name */
{
    FUN_00d8d490(D_5938c40->world.get());
}
