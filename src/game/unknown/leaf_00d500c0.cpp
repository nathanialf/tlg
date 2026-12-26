/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_5948b00; /* derived name: a group of nodes */

/* derived name: under the world's reader lock, the object of the type
 * D_59453d8 points to that owns the component: the first group up the
 * component's node and its parents (+0x38), the group itself when it is of
 * that type, else its parent; null when there is none */
// The first test compares the node's own type here and leaves its parents to the call the link brings
// in line (isA(): 0xd50119 goes past the copy at 0xd50138); the second has the whole walk in this unit
// (its hit meets the null test, 0xd50156 to 0xd50161, the own type's match does not, 0xd50145); the
// third is the link's whole.
Object016b85e0 *FUN_00d500c0(Object01343880 *component) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b85e0 *owner = 0;
    Object016b85e0 *node = component->node;
    while (node && !isA(node, D_5948b00))
        node = node->parent;
    if (node) {
        if (!node->isKindOfInLine(D_59453d8))
            node = node->parent;
        if (node && node->isKindOf(D_59453d8))
            owner = node;
    }
    D_5938c40->world->unlockRead();
    return owner;
}
