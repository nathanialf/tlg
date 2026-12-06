/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016aa4d0.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived names: the game's record (the pointer at 0x57c9390) as slot 8
 * sees it: a list at its +0xc8 whose array of objects at +0xf8 holds this
 * one */
struct List004d1480 { /* derived name */
    u8 unknown0[0xf8];
    Array05943280<Object016aa4d0 *> objects; /* +0xf8 */
};

struct Game004d1480 { /* derived name */
    u8 unknown0[0xc8];
    List004d1480 *list; /* +0xc8 */
};

extern Game004d1480 *D_57c9390;

/* derived name: slot 8 (its pointer at 0x16aa520): each of the two nodes,
 * when set, handed to FUN_00c57220, then both emptied by compare-and-swap;
 * the object taken out of the game's list (found by its pointer, the rest
 * moved down), and the base's slot 8 (FUN_005016d0, a tail call) */
void Object016aa4d0::slot8()
{
    if (held478.get())
        FUN_00c57220(held478.get());
    if (held480.get())
        FUN_00c57220(held480.get());
    held478.clear();
    held480.clear();
    Array05943280<Object016aa4d0 *> &objects = D_57c9390->list->objects;
    objects.removeAt(objects.indexOf(this));
    Object016aaa40::slot8();
}
