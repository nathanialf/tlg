/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013544e0.h"

/* derived name: the three arrays' locks taken, in their order (`lock
 * cmpxchg` on +0x24, +0x3c and +0x6c at 0x135427a, 0x1354330, 0x13543f6,
 * each with the creation lock's wait); FUN_013544e0 gives them back */
void FUN_01354250(Hits013685a0 *self) /* derived name */
{
    self->rays.lock.lock();
    self->objects.lock.lock();
    self->entries.lock.lock();
}

/* the holder emptied (tlg_game_object013544e0.h) */
void FUN_013544e0(Hits013685a0 *self) /* derived name */
{
    FUN_01354250(self);
    self->rays.removeAll();
    self->objects.removeAll();
    self->entries.removeAll();
    self->rays.lock.unlock();
    self->objects.lock.unlock();
    self->entries.lock.unlock();
    self->unknown40.set(0.0f, 0.0f, 0.0f, 0.0f);
    self->unknown50 = 0;
}
