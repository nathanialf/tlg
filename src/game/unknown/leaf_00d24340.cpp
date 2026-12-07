/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d24340.h"

/* derived names: calls slot 6 of the object at +0xa0, when there is one,
 * with the object itself; then sets the int at +0x1e4 of the object at +0x28
 * of each element of the array at +0x68 (where it is set); then, when the
 * object D_5835fb0 points to exists, hands the object to FUN_00bc4970 with
 * 0, as a tail call. Slot 7 of the vtable at 0x16b83f0 and of five more
 * (0x16ae948, 0x16ba1d8, 0x16ba778, 0x16d18f8, 0x16d2f18 hold it), slot 8
 * of each being FUN_00d243c0. Class and method unknown. */
struct Object05835fb0; /* derived name; leaf_00df2f80.cpp */
extern Object05835fb0 *D_5835fb0;

void FUN_00d24340(Object00d24340 *self) /* derived name */
{
    if (self->unknowna0)
        self->unknowna0->slot6(self);
    for (unsigned i = 0; i < self->unknown68.size(); ++i) {
        Part00d24340 *part = self->unknown68.at(i)->unknown28;
        if (part)
            part->unknown1e4 = 1;
    }
    if (D_5835fb0)
        FUN_00bc4970(self, 0);
}
