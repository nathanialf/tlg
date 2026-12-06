/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004b63a0.h"

/* slot 9 of the vtable at 0x16aa290 (the class's header) */

void FUN_004b63a0(Object004b63a0 *self, int check) /* derived name */
{
    self->unknown60 = self->unknown40;
    self->slot11(&self->unknown40, &self->unknown50);
    self->unknown3c = !check || !FUN_004b63e0(self);
}
