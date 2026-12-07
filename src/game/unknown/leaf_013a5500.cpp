/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* derived names: passes the pointer at +0xb0 of the object the pointer at
 * 0x5938c40 holds to FUN_00ce1560, a tail call; slot 5 of the vtable at
 * 0x16d0e38 (its pointer at 0x16d0e70), one of the 109 vtables whose slot 0 is
 * the destructor of Object013a6a50 (FUN_013a6a50). The object itself is not
 * read. The callee's other parameters and its return type are not traced;
 * FUN_00ce1560 is taken to take the one pointer. */
class Object013a6a50; /* derived name */

void FUN_00ce1560(CommandQueue05938c40 *queue); /* derived name */

void FUN_013a5500(Object013a6a50 *) /* derived name */
{
    FUN_00ce1560(D_5938c40->queue);
}
