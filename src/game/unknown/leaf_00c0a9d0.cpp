/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c0ab80.h"

/* derived names: a handler whose address FUN_00be6da0 takes (lea at
 * 0xbe7515): fits the array at +0x38 of its argument to the count of the
 * owner's target (FUN_00c0a830) when there is a target; returns 0. The
 * argument's type is not traced. */
struct Record00c0a9d0 { /* derived name */
    u8 unknown0[0x38];
    Array05943280<u32> unknown38; /* +0x38 */
};

int FUN_00c0a9d0(Object00c0ab80 *self, Record00c0a9d0 *record) /* derived name */
{
    if (self->unknownf0)
        FUN_00c0a830(self->unknownf0, &record->unknown38);
    return 0;
}
