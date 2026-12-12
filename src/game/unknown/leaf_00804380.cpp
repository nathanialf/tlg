/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a scene node of a tree: its children at +0x40 and the
 * index of its name at +0x210 */

/* derived names: the node, or the first under it depth first, whose name's
 * index is the one asked for, else null (the count read once) */
Object016b85e0 *FUN_00804380(Object016b85e0 *node, const int &key) /* derived name */
{
    if (node->name210.index == key)
        return node;
    const unsigned count = node->children.size();
    for (unsigned i = 0; i < count; ++i)
        if (Object016b85e0 *found = FUN_00804380(node->childAt(i), key))
            return found;
    return 0;
}

extern const Type00503fb0 *D_59453d0; /* derived name: the type looked for */

/* derived names: the node, or the first child depth first whose subtree
 * holds one, in which FUN_00c57870 finds a child of the type D_59453d0, else
 * null; the child is read again for the result */
Object016b85e0 *FUN_00804d70(Object016b85e0 *node) /* derived name */
{
    if (!node)
        return 0;
    if (FUN_00c57870(node, D_59453d0, 0))
        return node;
    for (unsigned i = 0; i < node->children.size(); ++i)
        if (FUN_00804d70(node->childAt(i)))
            return node->childAt(i);
    return 0;
}
