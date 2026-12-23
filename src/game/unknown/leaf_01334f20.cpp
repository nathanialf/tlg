/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived names: passes the pointer at +0x58 of the object the pointer at
 * 0x57c9390 holds to FUN_00a092d0, a tail call; slot 5 of the vtable at
 * 0x16c6388 (its pointer at 0x16c63c0), one of the 109 vtables whose slot 0 is
 * the destructor of Object013a6a50 (FUN_013a6a50). The object itself is not
 * read. The callee's other parameters and its return type are not traced;
 * FUN_00a092d0 is taken to take the one pointer. */
class Object013a6a50;                       /* derived name */
void FUN_00a092d0(Object016b1bf0 *physics); /* derived name */

void FUN_01334f20(Object013a6a50 *) /* derived name */
{
    FUN_00a092d0(D_57c9390->physics());
}
