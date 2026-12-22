/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"
#include "tlg_game_object016ae1c0.h"

/* derived names: FUN_007f14a0: under the same lock the command 3 given to
 * the demo of the name, or to every demo for none ("Reset" of the script
 * command FUN_007ecec0, with and without a name) */
// NONMATCHING: the base's instructions but for two registers exchanged: the lock's address r13 and
// the event queue r14 in the base (0x7f14dc, 0x7f1534), r14 and r13 here
void FUN_007f14a0(Object016ae088 *self, const Name *name)
{
    self->lista0.block18.lock.lock();
    for (Object016b9108 *const *demo = self->lista0.block18.begin(), *const *last =
                                                                         self->lista0.block18.end();
         demo != last; ++demo) {
        if (!name || *name == (*demo)->name)
            static_cast<Object016ae1c0 *>(*demo)->unknown274 = 3;
    }
    self->lista0.block18.lock.unlock();
}
