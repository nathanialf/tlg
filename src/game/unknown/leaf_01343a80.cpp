/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* derived name: the three arrays' locks taken, in their order (`lock
 * cmpxchg` on +0x24, +0x3c and +0x5c at 0x13442fa, 0x13443b0, 0x1344476,
 * each with the creation lock's wait); FUN_01343a80 gives them back */
void FUN_013442d0(Object0021e410 *self) /* derived name */
{
    self->boxes.lock.lock();
    self->elements.lock.lock();
    self->triangles.lock.lock();
}

/* derived names: the object emptied: FUN_013442d0 first, then each array's
 * count cleared (the counted references of the second dropped, its block
 * kept), each array's lock given back, and the pointer at +0x40 cleared */
void FUN_01343a80(Object0021e410 *self) /* derived name */
{
    FUN_013442d0(self);
    self->boxes.removeAll();
    self->elements.removeAll();
    self->triangles.removeAll();
    self->boxes.lock.unlock();
    self->elements.lock.unlock();
    self->triangles.lock.unlock();
    self->unknown40 = 0;
}
