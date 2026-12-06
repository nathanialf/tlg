/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object008f3130.h"

/* derived names: calls FUN_008f2d70 with the object and the position at
 * +0x120 of the record the pointer at +0x28 holds, null skipped, as a tail
 * call; slot 13 of the vtable at 0x16b0788 (its pointer at 0x16b0800). The
 * types are in tlg_game_object008f3130.h. Class and method unknown. */
void FUN_008f3130(Object008f3130 *self) /* derived name */
{
    if (self->unknown28) {
        FUN_008f2d70(self, self->unknown28->position120);
    }
}
