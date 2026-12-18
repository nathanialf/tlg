/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013544e0.h"

/* derived name: the three arrays' locks taken, in their order (`lock
 * cmpxchg` on +0x24, +0x3c and +0x6c at 0x135427a, 0x1354330, 0x13543f6,
 * each with the creation lock's wait); FUN_013544e0 gives them back */
void FUN_01354250(Object013544e0 *self) /* derived name */
{
    self->segments.lock.lock();
    self->unknown28.lock.lock();
    self->unknown58.lock.lock();
}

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
