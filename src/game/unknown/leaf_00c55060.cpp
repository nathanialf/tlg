/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016b85e0.h"

int FUN_01351240(Array05943280<Ref00503fb0<Object016b9108>> *children,
                 int index); /* derived name */

/* derived names: the node's components and children brought in line with it
 * when bit 3 of its flags is set (0xc55082), the bit cleared at the end
 * (0xc552ef). Under the node's lock taken as the writer (0xc5508d..0xc5514c),
 * the components from the last down (0xc5514e): an empty slot or a component
 * that names another node is taken out of order (FUN_004af2b0, 0xc551a5 and
 * 0xc551b5), one that names no node is given this one (slot 6, 0xc551cb); each
 * held by a reference while it is looked at (the raise at 0xc5518c, the drop
 * at 0xc551ce). Then, the lock given back (0xc55250), the children from the
 * last down: an empty slot, or a child another node holds that has other
 * references than this one's, is taken out (FUN_01351240, 0xc552a5), any other
 * child not already this node's gets this node as its parent (0xc552ac); then
 * every child is told its place (+0x218, 0xc552da). Called by FUN_00c54ff0
 * and FUN_00c56590 (0xc565d0), FUN_00c579f0 (0xc57a16). */
// NONMATCHING: 690 bytes = base, every block's instructions the base's (147/188 by position) in a mini with leaf_004af2b0,
// func_00c14bc0, leaf_0139e0d0 and tlg_types.h's memory-clobber barrier (round 1952S). Left, the children
// loop's layout: at `cmp [rax+8], 1` (0xc5529a) the base falls through to the removal and jumps to the
// parent's store (`je 0xc552ac`), here the store falls through (`jne` to the removal). Block placement
// (debug llc, -debug-only=block-placement, scratch s1952/r152/c5.mbp.txt): a 16/16 tie at that block,
// the first successor wins, and the branch is `icmp eq references, 1` with the store first (InstCombine's
// ne -> eq canonical form): the base's order needs the removal as the first successor
void FUN_00c55060(Object016b85e0 *node)
{
    if (!(node->flags & 8))
        return;
    node->readers.lockWrite();
    for (int i = node->components.size() - 1; i >= 0; --i) {
        Object01343880 *component = node->components.at(i);
        Ref00503fb0<Object01343880> held(component); /* derived name */
        if (!component)
            node->components.removeUnordered(i);
        else if (!component->node)
            component->FUN_01343880(node);
        else if (component->node != node)
            node->components.removeUnordered(i);
    }
    node->readers.unlockWrite();
    for (int i = node->children.size() - 1; i >= 0; --i) {
        Object016b85e0 *child = node->children.at(i);
        if (child) {
            if (child->parent == node)
                continue;
            if (!child->parent || child->references == 1) {
                child->parent = node;
                continue;
            }
        }
        FUN_01351240(&node->children, i);
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        node->children.at(i)->index = i;
    node->flags &= ~8;
}
