/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c70d0.h"

/* derived names: Object016c70d0 emptied: the exchanged reference at +0x10
 * emptied and FUN_013459e0 called first, then each array's count cleared
 * (the counted references of the first dropped, its block kept) and each
 * array's state put back to 0, the array at +0x30 before the one at +0x18
 * each time. */
void FUN_013459e0(Object016c70d0 *self); /* derived name */

void FUN_01345750(Object016c70d0 *self) /* derived name */
{
    self->held10.clear();
    FUN_013459e0(self);
    self->values30.removeAll();
    self->references18.removeAll();
    self->values48.removeAll();
    self->values30.lock.unlock();
    self->references18.lock.unlock();
    self->values48.lock.unlock();
}
