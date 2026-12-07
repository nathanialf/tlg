/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0136f730.h"

/* derived names: slot 9 of the vtable at 0x16cbf30 (its pointer at
 * 0x16cbf88): each of the four pairs of its argument whose kept original
 * is set is handed to FUN_008113a0 with the node at +0x28 (the copy put back
 * to the original), then both references are emptied, the copy first. The object itself is not
 * used. */
void FUN_0136f5a0(void *, Object0136f730 *object) /* derived name */
{
    for (int i = 0; i < 4; i++) {
        if (object->kept78[i].get()) {
            FUN_008113a0(object->node28, object->copy58[i].get(), object->kept78[i].get());
            object->copy58[i].clear();
            object->kept78[i].clear();
        }
    }
}
