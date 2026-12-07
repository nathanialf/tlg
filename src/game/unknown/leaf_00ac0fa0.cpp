/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mode00ac1020.h"

/* derived names: slot 2 of the soldier AI mode whose vtable is at 0x16b35a0
 * (tlg_game_mode00ac1020.h; the function's pointer at 0x16b35c0): when
 * FUN_004593b0 counts more than 2 for the soldier, returns the record's
 * pointer at +0x20, else what FUN_00abf840 returns for the record. */
void *FUN_00abf840(Handle00acd950 *record); /* derived name */

void *FUN_00ac0fa0(Mode00ac1020 *self) /* derived name */
{
    if (FUN_004593b0(self->unknown8->owner) > 2) {
        return self->unknown8->unknown20;
    }
    return FUN_00abf840(self->unknown8);
}
