/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived names: the offset applied to a node (the script C function
 * FUN_008d6df0, "ApplyOffsetLua", and the regions' FUN_0082f340 with each
 * object's offset name): a node of the type D_5939080 points to whose bit
 * 0x100 of the flags at +0x24 is clear takes the transform of the node the
 * name gives (of that type, usable by this thread): both are brought up to
 * date, then a node with no parent is set to its own transform carried
 * through the named node's, one with a parent to its own transform, the
 * flags 0x102 set first (FUN_00c587f0). Returns 1 for a node with no
 * parent that was not skipped (the regions then give it the region's
 * object as its parent), else 0. */
int FUN_0082abe0(Object016b85e0 *node, const Name &name) /* derived name */
{
    if (!node || !node->isKindOf(D_5939080))
        return 0;
    if (!node->parent && !(node->unknown24 & 0x100)) {
        if (Object016b85e0 *offset = findNamed<Object016b85e0>(name, D_5939080)) {
            updateTransform(node);
            updateTransform(offset);
            Matrix01343890 transform = localTransform(node) * localTransform(offset);
            node->unknown24 |= 0x102;
            FUN_00c587f0(node, &transform, 0);
        }
        return 1;
    }
    if (!(node->unknown24 & 0x100)) {
        if (Object016b85e0 *offset = findNamed<Object016b85e0>(name, D_5939080)) {
            updateTransform(node);
            updateTransform(offset);
            Matrix01343890 transform = localTransform(node);
            node->unknown24 |= 0x102;
            FUN_00c587f0(node, &transform, 0);
        }
    }
    return 0;
}
