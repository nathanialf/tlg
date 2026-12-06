/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00bedb00.h"

/* derived names: the job function FUN_013a4b10 gives its tasks (lea at
 * 0x13a4b86): calls slot 10 of the object at +0x10 with the float at +0x18,
 * as a tail call, when that object's int at +0x30 is set and bit 2 of its
 * flags at +0x4c is clear. */
void FUN_00bedad0(Record00bedad0 *record) /* derived name */
{
    Target00bedad0 *target = record->unknown10;
    if (target->unknown30 != 0 && !(target->unknown4c & 4)) {
        target->slot10(record->unknown18);
    }
}
