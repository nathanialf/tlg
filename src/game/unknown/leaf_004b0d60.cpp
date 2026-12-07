/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0046bf30.h"

/* FUN_004b0d60: nothing when the three are found and the first part is
 * there, with both parts usable (bit 0 of +0x24) and the component's +0x30
 * set, or when they are found and the first part is not; otherwise the
 * search under the node's grandparent (the node when usable) is run again
 * and its three results exchanged in, the flag set (from FUN_0046bf30) */
void FUN_004b0d60(Object0046bf30 *object)
{
    if (object->found64) {
        Object016b85e0 *part = object->part68.get();
        if (!part)
            return;
        if ((part->unknown24 & 1) && (object->part70.get()->unknown24 & 1) &&
            object->component78.get()->unknown30 != 0)
            return;
    }
    Object016b9108 *second = 0;
    Object016b9108 *first = 0;
    Component00503fb0 *component = 0;
    Object016b85e0 *node = 0;
    if (object->node28 && (object->node28->unknown24 & 1))
        node = object->node28->parent->parent;
    FUN_004b02b0(node, &second, &first, &component);
    object->part68.set(second);
    object->part70.set(first);
    object->component78.set(component);
    object->found64 = true;
}
