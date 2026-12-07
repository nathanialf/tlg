/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_target004ad600.h"

/* derived names: gives up an object's counted reference at +0x38 when it
 * holds one: the link under the name at 0x57d74b4 and the name at +0x40
 * taken out of the links at +0xd0 of the object at 0x5938c40
 * (FUN_00c63970), then the name released and the reference emptied by
 * compare-and-swap. */
extern Name D_57d74b4;

void FUN_004ab640(Object016a9fe8 *self) /* derived name */
{
    if (self->reference.get()) {
        FUN_00c63970(D_5938c40->links, D_57d74b4, self->name, self->reference);
        self->name.release();
        self->reference.clear();
    }
}
