/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"
#include "tlg_game_object016ae1c0.h"

/* derived names: FUN_007f1290: under the lock of the demos' array each demo
 * put back in its first state, then each character's node let go, the table
 * at +0x130 and the list at +0x550 emptied and no boy's animation playing
 * ("Release" of the script command FUN_007ecec0, and FUN_008d8e50) */
void FUN_007f1290(Object016ae088 *self)
{
    self->lista0.block18.lock.lock();
    for (Object016b9108 *const *demo = self->lista0.block18.begin(), *const *last =
                                                                         self->lista0.block18.end();
         demo != last; ++demo)
        static_cast<Object016ae1c0 *>(*demo)->FUN_007f9b40();
    self->lista0.block18.lock.unlock();
    for (unsigned i = 0; i < self->DemoUseChara.size(); ++i)
        Slot016ae1c0::of(self->DemoUseChara.at(i).get())->FUN_007f4cd0(self);
    self->table130.clear();
    self->entries550.clear();
    self->isBoyAnimePlaying = 0;
}
