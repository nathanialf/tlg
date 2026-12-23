/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object002e3680.h"

/* derived name: the list's references released and its count cleared (the
 * block kept), each slot set back, then the last reference cleared */
void FUN_002e3680(Object002e3680 *object) /* derived name */
{
    object->list88.removeAll();
    for (int i = 0; i < 5; ++i) {
        Slot002e3680 &slot = object->slots[i];
        slot.unknown30 = -1.0f;
        slot.held98.clear();
        slot.unknown80 = 0;
        slot.unknown34 = -1;
        slot.unknownA0 = 0;
    }
    object->held410.clear();
    object->unknown418 = 0;
}
