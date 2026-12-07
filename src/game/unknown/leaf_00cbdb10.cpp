/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cbdb30.h"

/* derived names: when bit 4 (0x10) of the flags at +0x20 of its argument is
 * set, clears it and calls FUN_00cbd9b0 with the argument as a tail call; the
 * object is unused; slot 14 of the vtable at 0x16b9108 (its pointer at
 * 0x16b9188). Class and method unknown. */
struct Object00cbdb10; /* derived name */

void FUN_00cbdb10(Object00cbdb10 *, Object00cbdb30 *target) /* derived name */
{
    int flags = target->flags;
    if (flags & 0x10) {
        target->flags = flags & ~0x10;
        FUN_00cbd9b0(target);
    }
}
