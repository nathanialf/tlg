/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_transform00c587f0.h"

int FUN_01351240(Array05943280<Ref00503fb0<Object016b9108>> *children,
                 int index);                       /* derived name */
void FUN_00c56590(Object016b85e0 *node);           /* derived name */
void FUN_00c56780(Object016b85e0 *node);           /* derived name */
int FUN_00c56950(Object016b85e0 *node);            /* derived name */
int FUN_00c569b0(Object016b85e0 *node, int value); /* derived name */

/* derived names: a node given another parent (null: none), under the
 * world's write lock and a reference to the node: it is taken out of the
 * old parent's children (the one moved into its place told its index), put
 * in the new one's, both parents marked (bit 1 of +0x20), and FUN_00c56590
 * run over it under a parent whose bit 0 of +0x24 is set, FUN_00c56780
 * otherwise (neither traced). With bit 0 of `flags` its position, rotation
 * and scale are made again from its own transform at +0x70 carried through
 * the parent's at +0xb0, the parent brought up to date first. */
void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags) /* derived name */
{
    if (node == parent)
        return;
    node->unknown24 &= ~0x80;
    Object016b85e0 *old = node->parent;
    if (old == parent)
        return;
    WorldWriteLock05938c40 lock;
    Ref00503fb0<Object016b85e0> held(node);
    if (old) {
        old->flags |= 2;
        const int index = node->index;
        if (FUN_01351240(&old->children, index))
            old->children.at(index)->index = index;
    }
    if (parent) {
        node->parent = parent;
        node->index = parent->children.add(Ref00503fb0<Object016b9108>(node));
        parent->flags |= 2;
    } else {
        node->parent = 0;
        node->index = -1;
    }
    if (node->parent && (node->parent->unknown24 & 1))
        FUN_00c56590(node);
    else
        FUN_00c56780(node);
    /* read once for both tests, which are one branch (0xc55f7c, 0xc55f8b) */
    Object016b85e0 *above = node->parent; /* derived name */
    if ((flags & 1) && above) {
        updateTransform(above);
        setTransform(node, node->localMatrix * node->parent->worldMatrix);
    }
    FUN_00c56950(node);
    if (!old)
        FUN_00c569b0(node, 0);
    node->flags |= 1;
}
