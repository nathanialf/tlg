/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"
#include "tlg_game_object016ae1c0.h"

/* derived names: every object of the array at +0xb8 (the list's, under its
 * lock at +0xcc) given to FUN_007f9b40, every slot of the array at +0xd8
 * let go (the array and its count read again at each one), the table at
 * +0x130 emptied, the entries at +0x550 cleared with their block given back
 * and the word at +0x2e8c zero */
void FUN_007f1290(Object016ae088 *self)
{
    self->lista0.block18.lock.lock();
    for (void *object : self->lista0.block18)
        static_cast<Object016ae1c0 *>(object)->FUN_007f9b40();
    self->lista0.block18.lock.unlock();
    for (unsigned i = 0; i < self->DemoUseChara.size(); ++i)
        Slot016ae1c0::of(self->DemoUseChara.at(i).get())->FUN_007f4cd0(self);
    FUN_0134fb80(&self->table130.member);
    self->entries550.clear();
    self->isBoyAnimePlaying = 0;
}
