/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* derived names: calls slot 14 of the object at +0xb0 of the object the
 * pointer at 0x5938c40 holds, a tail call; slot 5 of the vtable at 0x16d0ec8
 * (its pointer at 0x16d0f00, stored by FUN_00c3caa0), one of the 109 vtables
 * whose slot 0 is the destructor of Object013a6a50 (FUN_013a6a50). The object
 * itself is not read. The argument's type and the
 * return type are not traced. */
class Object013a6a50; /* derived name */

void FUN_013a5540(Object013a6a50 *) /* derived name */
{
    D_5938c40->queue->slot14();
}
