/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0042dbe0.h"

/* derived names: a virtual method (its address at 0x16a8218 and 0x16a9a30 in
 * .data.rel.ro) that, when the pointer at +0x28 is set and the one at +0x108
 * is still null, has FUN_002054d0 fill the slot at +0x108 from it (third
 * argument 0) and then clears bit 1 of the byte at +0x100 of the object the
 * slot now holds. FUN_002054d0 takes the slot by address and exchanges the
 * pointer into it. Class and method unknown; the fields' types beyond their
 * widths are not traced. */
void FUN_0042dbe0(Object0042dbe0 *self) /* derived name */
{
    if (self->unknown28 && !self->pool108.get()) {
        self->pool108.make(reinterpret_cast<Object016b9108 *>(self->unknown28), 0);
        if (Object016a76f8 *pool = self->pool108.get())
            pool->flags &= ~2;
    }
}
