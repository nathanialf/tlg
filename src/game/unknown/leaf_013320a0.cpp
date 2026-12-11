/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner006e1870.h"
#include "tlg_types.h"

/* derived names: passes the owner at +0x20 of the game's record (the pointer
 * at 0x57c9390) to its tick FUN_007b23f0, a tail call; slot 5 of the vtable
 * at 0x16c5e78 (its pointer at 0x16c5eb0), one of the 109 vtables whose slot
 * 0 is the destructor of Object013a6a50 (FUN_013a6a50). The object itself is
 * not read. */
class Object013a6a50; /* derived name */

void FUN_013320a0(Object013a6a50 *) /* derived name */
{
    FUN_007b23f0(D_57c9390->unknown20);
}
