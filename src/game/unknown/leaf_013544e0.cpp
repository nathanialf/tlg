/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013544e0.h"

void FUN_01354250(Object013544e0 *self); /* derived name */

/* the holder emptied (tlg_game_object013544e0.h) */
void FUN_013544e0(Object013544e0 *self) /* derived name */
{
    FUN_01354250(self);
    self->segments.removeAll();
    self->unknown28.removeAll();
    self->unknown58.removeAll();
    self->segments.lock.unlock();
    self->unknown28.lock.unlock();
    self->unknown58.lock.unlock();
    self->unknown40.set(0.0f, 0.0f, 0.0f, 0.0f);
    self->unknown50 = 0;
}
