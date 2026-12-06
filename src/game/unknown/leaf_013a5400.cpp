/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b9a08.h"

/* derived names: passes the pointer at +0xf78 of the object the pointer at
 * 0x5938c40 holds, the snoopers' holder, to FUN_00cf2540 (its
 * serviceRequests(), object016b9a08.cpp), a tail call; slot 5 of the vtable at
 * 0x16d0cd0 (its pointer at 0x16d0d08), one of the 109 vtables whose slot 0 is
 * the destructor of Object013a6a50 (FUN_013a6a50). The object itself is not
 * read. */
class Object013a6a50; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xf78];
    Object016b9a08 *unknownf78;
};

extern Object05938c40 *D_5938c40;

void FUN_013a5400(Object013a6a50 *) /* derived name */
{
    D_5938c40->unknownf78->serviceRequests();
}
