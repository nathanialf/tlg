/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_mode00ac1020.h"

/* derived names: slot 5 of the soldier AI mode whose vtable is at 0x16b35a0
 * (tlg_game_mode00ac1020.h): the owner's shown position refreshed
 * (FUN_00430580), then `ready` and `marked` cleared, the owner's time noted
 * in `start` and minus infinity in `markedAt`. Class and method unknown. */
void FUN_00ac0fe0(Mode00ac1020 *self) /* derived name */
{
    FUN_00430580(self->unknown8->owner);
    self->ready = false;
    self->start = self->unknown8->owner->time520;
    self->marked = false;
    self->markedAt = -HUGE_VALF;
}
