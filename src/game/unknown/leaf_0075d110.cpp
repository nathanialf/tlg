/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_581b510; /* derived name */

/* derived names: the first component of the node of the type D_581b510
 * points to whose name is `name`, each looked up under the node's reader
 * count (nextComponent); with `active` set only one with bit 0 of its
 * flags (+0x5c) clear and its int at +0x30 non-zero counts (FUN_01003640's
 * test); 0 for none or no node. Called from 15 sites in FUN_00733dc0,
 * FUN_0073be10, FUN_0073d970, FUN_00742080, FUN_0076f970, FUN_0078e160 and
 * FUN_00790260. */
Object01343880 *FUN_0075d110(Object016b85e0 *node, const Name &name, int active) /* derived name */
{
    if (!node)
        return 0;
    unsigned next = 0;
    for (Object01343880 *found = node->nextComponent(D_581b510, next); found;
         found = node->nextComponent(D_581b510, next)) {
        GameObjectExt *component = static_cast<GameObjectExt *>(found);
        if (active) {
            if (!(component->flags5c & 1) && component->unknown30 && component->name == name)
                return component;
        } else if (component->name == name) {
            return component;
        }
    }
    return 0;
}

/* derived name: whether the node has such a component. Called from 5 sites
 * in FUN_0073d970, FUN_00742080 and FUN_00790e50. */
int FUN_0075d570(Object016b85e0 *node, const Name &name, int active) /* derived name */
{
    return FUN_0075d110(node, name, active) != 0;
}
