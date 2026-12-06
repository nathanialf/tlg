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
// NONMATCHING: equal size (271), 62/76 in a mini with func_00503fb0.cpp: only the walks' registers (the base walks the type copy in rcx after the group's match, `mov rcx, rdx`; this build walks rsi)
Object016b85e0 *FUN_00d500c0(Component00503fb0 *component) /* derived name */
{
    D_5938c40->world->lockRead();
    Object016b85e0 *owner = 0;
    Object016b85e0 *node = component->node;
    while (node && !node->isKindOf(D_5948b00))
        node = node->parent;
    if (node) {
        if (!node->isKindOf(D_59453d8))
            node = node->parent;
        if (node && node->isKindOf(D_59453d8))
            owner = node;
    }
    D_5938c40->world->unlockRead();
    return owner;
}
