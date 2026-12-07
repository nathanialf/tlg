/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object002359b0.h"
#include "tlg_game_object00ace100.h"
#include "tlg_game_object016a7978.h"

extern const Type00503fb0 *D_57d49c0; /* derived name: SimpleAi2Ext's type (leaf_00236cb0.cpp) */

/* derived names: the owner's state reset: the Light under the node at
 * +0xf0 and the Light under that switched off, the component at +0x108
 * marked, FUN_00230b40 run, the SimpleAi2Ext object the name at +0x28
 * names handed to FUN_00230ed0 (null when there is none) when there is a
 * name, then the three names emptied and the fields and references after
 * them cleared */
void FUN_002307d0(Object016a7978 *self) /* derived name */
{
    if (self->heldf0.get()) {
        if (Object016b85e0 *light = FUN_00c57870(self->heldf0.get(), D_593a6c0, 0)) {
            static_cast<Object00ace100 *>(light)->switchOn(0);
            if (Object016b85e0 *inner = FUN_00c57870(light, D_593a6c0, 0))
                static_cast<Object00ace100 *>(inner)->switchOn(0);
        }
        self->unknownf8 = 0;
    }
    if (GameObjectExt *component = self->held108.get())
        component->flags5c |= 1;
    self->unknown110 = 0;
    FUN_00230b40(self);
    if (self->name28.index)
        FUN_00230ed0(self, findNamed<Object002359b0>(self->name28, D_57d49c0));
    self->name24 = Name();
    self->name28 = Name();
    self->name2c = Name();
    self->unknown30 = 0;
    self->unknown34 = -1;
    self->unknown38 = 0;
    self->unknown3c = 0;
    self->unknown520 = 0;
    self->held530.clear();
    self->unknown554 = 0;
    self->unknown70 = -1;
    self->heldd8.clear();
    self->unknownc0 = 0;
    self->unknown74 = -1;
    self->unknowne0 = 0;
}
