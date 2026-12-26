/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0136b4f0.h"
#include "tlg_game_object016b1b48.h"

/* derived name: the flags of the first active side: its own, or packed
 * from its target's attribute component, or by the shape's kind */
// NONMATCHING: left: packed() alone (0x136b648 to 0x136b67b): the first or keeps action's side
// and grip is read after it; the base keeps material's and reads grip before it (0x136b64b)
int FUN_0136b4f0(const Object0136b4f0 *self) /* derived name */
{
    if (!self->sides[0].active() && !self->sides[1].active())
        return 0;
    int index;
    if (self->sides[0].active())
        index = 0;
    else if (self->sides[1].active())
        index = 1;
    else
        return 0;
    const Side0136b4f0 &side = self->sides[index];
    if (side.unknown74 >= 0)
        return side.flags;
    Target0136b4f0 *target = side.target;
    Shape0136b4f0 *shape = target->shape;
    if (shape->stateb0 != 6) {
        const Object016b1b48 *attribute =
            static_cast<const Object016b1b48 *>(target->node->component(D_5826b50));
        if (attribute)
            return attribute->packed();
    }
    /* 0 before the kind is asked (0x136b693, ahead of 500's test) */
    int flags = 0;
    switch (shape->kind) {
    case 5:
        flags = 0x40;
        break;
    case 6:
        flags = 0x800;
        break;
    case 7:
        flags = 0x200;
        break;
    case 8:
        flags = 0x1000;
        break;
    case 500:
        flags = 0xc0;
        break;
    }
    return flags;
}
