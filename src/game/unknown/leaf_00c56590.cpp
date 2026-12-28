/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00c59f20.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c55060(Object016b85e0 *node); /* derived name */

/* derived names: a node and everything under it made live, once (bit 0 of
 * +0x24): its components and children brought in line with it first
 * (FUN_00c55060), its own slot 8 run, then slot 7 of every component not
 * live yet (+0x30) under the node's reader lock, then its children. The
 * children are walked over a copy of their array, which holds a reference
 * to each: a child may leave the node while it runs. Called by
 * FUN_00c55dd0 and Object00d8b1e0's slot (0xd8b1e0). */
void FUN_00c56590(Object016b85e0 *node) /* derived name */
{
    if (node->unknown24 & 1)
        return;
    node->unknown24 = (node->unknown24 & ~0x80) | 0x80001;
    FUN_00c55060(node);
    node->slot8();
    node->lockRead();
    const Ref00503fb0<Object016b9108> *held = node->components.begin();
    const Ref00503fb0<Object016b9108> *last = held + node->components.size();
    for (; held != last; ++held) {
        Object01343880 *component = static_cast<Object01343880 *>(held->get());
        if (!component->unknown30) {
            component->unknown30 = 1;
            component->FUN_001af750();
        }
    }
    node->unlockRead();
    const Array01343a80<Entry00c59f20> children(node->children);
    const Entry00c59f20 *child = children.begin();
    const Entry00c59f20 *end = child + children.size();
    for (; child != end; ++child)
        FUN_00c56590(static_cast<Object016b85e0 *>(child->object.get()));
}

/* derived names: the opposite, the children first (over a copy of their
 * array again), then slot 8 of every live component, then the node's slot 9;
 * the node is marked changed (bit 0 of the root's flags). Called by
 * FUN_00c55dd0 and FUN_00c57120. */
void FUN_00c56780(Object016b85e0 *node) /* derived name */
{
    if (!(node->unknown24 & 1))
        return;
    const Array01343a80<Entry00c59f20> children(node->children);
    const Entry00c59f20 *child = children.begin();
    const Entry00c59f20 *end = child + children.size();
    for (; child != end; ++child)
        FUN_00c56780(static_cast<Object016b85e0 *>(child->object.get()));
    node->lockRead();
    const Ref00503fb0<Object016b9108> *held = node->components.begin();
    const Ref00503fb0<Object016b9108> *last = held + node->components.size();
    for (; held != last; ++held) {
        Object01343880 *component = static_cast<Object01343880 *>(held->get());
        if (component->unknown30) {
            component->unknown30 = 0;
            component->slot8();
        }
    }
    node->unlockRead();
    node->slot9();
    node->unknown24 &= ~1;
    node->flags |= 1;
}
