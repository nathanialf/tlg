/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00228980.h"

/* derived names: passes the pointer at +0x38 of the object the pointer at
 * 0x57c9390 holds to FUN_002283a0, a tail call; slot 5 of the vtable at
 * 0x16c6ec8 (its pointer at 0x16c6f00), one of the 109 vtables whose slot 0 is
 * the destructor of Object013a6a50 (FUN_013a6a50). The object itself is not
 * read. FUN_002283a0 (leaf_002283a0.cpp) takes the one pointer. */
class Object013a6a50; /* derived name */

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Record00228980 *unknown38;
};

extern Object057c9390 *D_57c9390;

void FUN_002283a0(Record00228980 *record); /* derived name */

void FUN_01342d40(Object013a6a50 *) /* derived name */
{
    FUN_002283a0(D_57c9390->unknown38);
}
